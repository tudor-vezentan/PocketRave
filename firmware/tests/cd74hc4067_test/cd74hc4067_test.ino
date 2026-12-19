const byte SELECT_PINS[] = {9, 10, 11, 12}; // S0 to S3
const byte SIGNAL_PIN = A0;
const byte CHANNELS[] = {0, 1, 2};
const byte CHANNEL_COUNT = sizeof(CHANNELS) / sizeof(CHANNELS[0]);
const unsigned long REPORT_INTERVAL_MS = 500;

struct ChannelStats {
    int raw;
    int minimum;
    int maximum;
    int windowMinimum;
    int windowMaximum;
};

ChannelStats stats[CHANNEL_COUNT];
unsigned long lastReport = 0;
unsigned long scanCount = 0;
unsigned long totalScanTimeUs = 0;

int readChannel(byte channel) {
    for (byte bit = 0; bit < 4; bit++) {
        digitalWrite(SELECT_PINS[bit], bitRead(channel, bit));
    }

    // Let the analog signal settle and discard the first ADC conversion.
    delayMicroseconds(5);
    analogRead(SIGNAL_PIN);
    return analogRead(SIGNAL_PIN);
}

void resetCalibration() {
    for (byte i = 0; i < CHANNEL_COUNT; i++) {
        stats[i].minimum = stats[i].raw;
        stats[i].maximum = stats[i].raw;
    }
}

void reportStats(unsigned long elapsedMs) {
    for (byte i = 0; i < CHANNEL_COUNT; i++) {
        ChannelStats &reading = stats[i];
        Serial.print("C");
        Serial.print(CHANNELS[i]);
        Serial.print(" raw=");
        Serial.print(reading.raw);
        Serial.print(" range=");
        Serial.print(reading.minimum);
        Serial.print("..");
        Serial.print(reading.maximum);
        Serial.print(" span=");
        Serial.print(reading.windowMaximum - reading.windowMinimum);
        Serial.print(" | ");

        reading.windowMinimum = reading.raw;
        reading.windowMaximum = reading.raw;
    }

    Serial.print("scans/s=");
    Serial.print(scanCount * 1000UL / elapsedMs);
    Serial.print(" avg_scan_us=");
    Serial.println(scanCount ? totalScanTimeUs / scanCount : 0);
    scanCount = 0;
    totalScanTimeUs = 0;
}

void setup() {
    Serial.begin(115200);
    for (byte bit = 0; bit < 4; bit++) {
        pinMode(SELECT_PINS[bit], OUTPUT);
        digitalWrite(SELECT_PINS[bit], LOW);
    }
    pinMode(SIGNAL_PIN, INPUT);

    for (byte i = 0; i < CHANNEL_COUNT; i++) {
        int value = readChannel(CHANNELS[i]);
        stats[i] = {value, value, value, value, value};
    }

    lastReport = millis();
    Serial.println("PocketRave CD74HC4067 test: C0, C1, C2");
    Serial.println("raw=ADC; range=observed endpoints; span=variation per report");
    Serial.println("Send r to reset the observed calibration endpoints.");
}

void loop() {
    unsigned long scanStarted = micros();

    for (byte i = 0; i < CHANNEL_COUNT; i++) {
        ChannelStats &reading = stats[i];
        reading.raw = readChannel(CHANNELS[i]);
        reading.minimum = min(reading.minimum, reading.raw);
        reading.maximum = max(reading.maximum, reading.raw);
        reading.windowMinimum = min(reading.windowMinimum, reading.raw);
        reading.windowMaximum = max(reading.windowMaximum, reading.raw);
    }

    totalScanTimeUs += micros() - scanStarted;
    scanCount++;

    if (Serial.available() && Serial.read() == 'r') {
        resetCalibration();
        Serial.println("Calibration endpoints reset.");
    }

    unsigned long now = millis();
    if (now - lastReport >= REPORT_INTERVAL_MS) {
        reportStats(now - lastReport);
        lastReport = now;
    }
}
