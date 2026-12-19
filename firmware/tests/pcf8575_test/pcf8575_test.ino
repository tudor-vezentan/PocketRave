#include <Wire.h>

const unsigned long DEBOUNCE_MS = 20;
byte address = 0;
uint16_t candidate = 0xFFFF;
uint16_t stable = 0xFFFF;
unsigned long changedAt[16] = {};
unsigned long scanCount = 0;
unsigned long reportStarted = 0;
unsigned long readErrors = 0;

void printState() {
    Serial.print(F("Active:"));
    if (stable == 0xFFFF) Serial.print(F(" none"));
    for (byte bit = 0; bit < 16; bit++) {
        if (!bitRead(stable, bit)) {
            Serial.print(F(" P"));
            Serial.print(bit / 8);
            Serial.print(bit % 8);
        }
    }
    Serial.println();
}

void setup() {
    Serial.begin(115200);
    Wire.begin();
    Wire.setClock(100000);
#ifdef WIRE_HAS_TIMEOUT
    Wire.setWireTimeout(25000, true);
#endif
    Serial.println(F("PocketRave PCF8575 test"));
    byte devices = 0;
    for (byte probe = 8; probe < 120; probe++) {
        Wire.beginTransmission(probe);
        if (Wire.endTransmission() == 0) {
            Serial.print(F("I2C device at 0x"));
            Serial.println(probe, HEX);
            devices++;
            if (probe >= 0x20 && probe <= 0x27) address = probe;
        }
    }
    if (address == 0 || devices != 1) {
        Serial.println(F("Connect only one PCF8575 and reset."));
        address = 0;
        return;
    }

    // Both bytes must be high before the quasi-bidirectional pins can be inputs.
    Wire.beginTransmission(address);
    Wire.write(0xFF);
    Wire.write(0xFF);
    if (Wire.endTransmission() != 0) {
        Serial.println(F("Input initialization failed. Reset after checking wiring."));
        address = 0;
        return;
    }
    reportStarted = millis();
    Serial.println(F("Ready. Ground an input to activate it. Send s for scan statistics."));
    printState();
}

void loop() {
    if (!address) return;

    if (Wire.requestFrom(address, (byte)2) == 2) {
        byte low = Wire.read();
        byte high = Wire.read();
        uint16_t raw = (uint16_t(high) << 8) | low;
        unsigned long now = millis();
        uint16_t previous = stable;
        for (byte bit = 0; bit < 16; bit++) {
            bool level = bitRead(raw, bit);
            if (level != bitRead(candidate, bit)) {
                bitWrite(candidate, bit, level);
                changedAt[bit] = now;
            }
            if (now - changedAt[bit] >= DEBOUNCE_MS) {
                bitWrite(stable, bit, level);
            }
        }
        if (stable != previous) printState();
        scanCount++;
    } else {
        // Do not accept a transition across an uninterrupted read failure.
        candidate = stable;
        readErrors++;
        if (readErrors == 1) Serial.println(F("I2C read error"));
    }

    if (Serial.available() && Serial.read() == 's') {
        unsigned long now = millis();
        unsigned long elapsed = now - reportStarted;
        Serial.print(F("Scans/s: "));
        Serial.print(elapsed ? scanCount * 1000.0 / elapsed : 0, 0);
        Serial.print(F(" | Read errors: "));
        Serial.println(readErrors);
        reportStarted = now;
        scanCount = 0;
        readErrors = 0;
    }
}
