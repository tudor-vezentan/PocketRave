const byte SLIDER_COUNT = 3;
const byte PINS[] = {A0, A1, A2, A3, A4, A5};
const byte CHANNEL_COUNT = sizeof(PINS) / sizeof(PINS[0]);
const unsigned long SAMPLE_MS = 10;
const unsigned long REPORT_MS = 250;
const int CHANGE_THRESHOLD = 3;

struct Reading {
    int value;
    int minimum;
    int maximum;
    int reported;
};

Reading readings[CHANNEL_COUNT];
unsigned long lastSample = 0;
unsigned long lastReport = 0;

void sampleSliders() {
    for (byte i = 0; i < CHANNEL_COUNT; i++) {
        // Discard the first conversion after switching the ADC input.
        analogRead(PINS[i]);
        int value = analogRead(PINS[i]);
        readings[i].value = value;
        readings[i].minimum = min(readings[i].minimum, value);
        readings[i].maximum = max(readings[i].maximum, value);
    }
}

void resetCalibration() {
    for (byte i = 0; i < CHANNEL_COUNT; i++) {
        readings[i].minimum = readings[i].value;
        readings[i].maximum = readings[i].value;
    }
}

void printChannel(byte channel, bool details) {
    Reading &r = readings[channel];
    Serial.print(r.value);
    if (details) {
        Serial.print(F(" range="));
        Serial.print(r.minimum);
        Serial.print(F(".."));
        Serial.print(r.maximum);
        Serial.print(F(" span="));
        Serial.print(r.maximum - r.minimum);
    }
    r.reported = r.value;
}

void reportSliders(bool details) {
    for (byte slider = 0; slider < SLIDER_COUNT; slider++) {
        byte a = slider * 2;
        byte b = a + 1;
        bool changed = abs(readings[a].value - readings[a].reported) >= CHANGE_THRESHOLD ||
                       abs(readings[b].value - readings[b].reported) >= CHANGE_THRESHOLD;
        if (!details && !changed) continue;
        Serial.print(F("S"));
        Serial.print(slider + 1);
        Serial.print(F(" A="));
        printChannel(a, details);
        Serial.print(F(" | B="));
        printChannel(b, details);
        Serial.println();
    }
}

void setup() {
    Serial.begin(115200);
    for (byte i = 0; i < CHANNEL_COUNT; i++) {
        pinMode(PINS[i], INPUT);
        analogRead(PINS[i]);
        int value = analogRead(PINS[i]);
        readings[i] = {value, value, value, value};
    }
    Serial.println(F("PocketRave HW-233 slider test | A and B tracks"));
    Serial.println(F("Send r to reset ranges; s to show all values and spans."));
    reportSliders(true);
}

void loop() {
    unsigned long now = millis();
    if (now - lastSample >= SAMPLE_MS) {
        lastSample = now;
        sampleSliders();
    }
    if (Serial.available()) {
        char command = Serial.read();
        if (command == 'r') {
            resetCalibration();
            Serial.println(F("Ranges reset."));
        } else if (command == 's') {
            reportSliders(true);
        }
    }
    if (now - lastReport >= REPORT_MS) {
        lastReport = now;
        reportSliders(false);
    }
}
