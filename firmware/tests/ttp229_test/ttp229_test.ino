const byte CLOCK_PIN = 4;
const byte DATA_PIN = 2;
const unsigned long POLL_INTERVAL_US = 10000;

byte keyCount = 8;
uint16_t activeKeys = 0;
uint16_t previousReading = 0;
unsigned long lastPoll = 0;
unsigned long readCount = 0;
unsigned long totalReadUs = 0;

uint16_t readKeys() {
    uint16_t keys = 0;
    // The default serial polarity is active-low; clock idles high.
    for (byte key = 0; key < keyCount; key++) {
        digitalWrite(CLOCK_PIN, LOW);
        delayMicroseconds(5);
        if (digitalRead(DATA_PIN) == LOW) bitSet(keys, key);
        digitalWrite(CLOCK_PIN, HIGH);
        delayMicroseconds(5);
    }
    return keys;
}

void printKeys() {
    Serial.print(millis());
    Serial.print(F(" ms | Active:"));
    if (!activeKeys) Serial.print(F(" none"));
    for (byte key = 0; key < keyCount; key++) {
        if (bitRead(activeKeys, key)) {
            Serial.print(' ');
            Serial.print(key + 1);
        }
    }
    Serial.println();
}

void setup() {
    Serial.begin(115200);
    digitalWrite(CLOCK_PIN, HIGH);
    pinMode(CLOCK_PIN, OUTPUT);
    pinMode(DATA_PIN, INPUT);
    delay(1000);  // Allow the sensor to calibrate untouched at power-up.
    Serial.println(F("PocketRave TTP229 test | 8 keys"));
    Serial.println(F("Send 6 for 16 keys, 8 for 8 keys, s for read timing."));
    printKeys();
}

void loop() {
    if (Serial.available()) {
        char command = Serial.read();
        if (command == '6' || command == '8') {
            keyCount = command == '6' ? 16 : 8;
            activeKeys = 0;
            previousReading = 0;
            readCount = 0;
            totalReadUs = 0;
            Serial.print(F("Reader mode: "));
            Serial.println(keyCount);
        } else if (command == 's') {
            Serial.print(F("Poll interval: 10 ms | Mean frame read: "));
            Serial.print(readCount ? totalReadUs / readCount : 0);
            Serial.println(F(" us"));
            readCount = 0;
            totalReadUs = 0;
        }
    }

    unsigned long now = micros();
    if (now - lastPoll < POLL_INTERVAL_US) return;
    lastPoll = now;
    uint16_t reading = readKeys();
    totalReadUs += micros() - now;
    readCount++;

    // Require two matching frames to reject isolated serial transients.
    if (reading == previousReading && reading != activeKeys) {
        activeKeys = reading;
        printKeys();
    }
    previousReading = reading;
}
