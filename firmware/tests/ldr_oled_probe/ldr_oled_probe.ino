#include <Wire.h>

const int LDR_PIN = A0;
const unsigned long SAMPLE_INTERVAL_MS = 50;
const unsigned long REPORT_INTERVAL_MS = 250;
const float SMOOTHING = 0.1;

unsigned long lastSample = 0;
unsigned long lastReport = 0;
int rawLight = 0;
float filteredLight = 0;

void scanI2C() {
    int devices = 0;
    Serial.println("Scanning I2C bus...");

    for (byte address = 8; address < 120; address++) {
        Wire.beginTransmission(address);
        if (Wire.endTransmission() == 0) {
            Serial.print("I2C device at 0x");
            if (address < 16) {
                Serial.print("0");
            }
            Serial.println(address, HEX);
            devices++;
        }
    }

    if (devices == 0) {
        Serial.println("No I2C devices found");
    }
}

void setup() {
    Serial.begin(115200);
    Wire.begin();
    Wire.setWireTimeout(25000, true);
    scanI2C();

    rawLight = analogRead(LDR_PIN);
    filteredLight = rawLight;
    Serial.println("LDR test on A0");
}

void loop() {
    unsigned long now = millis();

    if (now - lastSample >= SAMPLE_INTERVAL_MS) {
        lastSample = now;
        rawLight = analogRead(LDR_PIN);
        filteredLight += SMOOTHING * (rawLight - filteredLight);
    }

    if (now - lastReport >= REPORT_INTERVAL_MS) {
        lastReport = now;
        Serial.print("LDR raw: ");
        Serial.print(rawLight);
        Serial.print(" | filtered: ");
        Serial.println(filteredLight, 1);
    }
}
