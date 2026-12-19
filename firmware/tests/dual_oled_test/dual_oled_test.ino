#include <Wire.h>
#include <U8x8lib.h>

const byte OLED_ADDRESS = 0x3C;
const byte OLD_SCL_PIN = 6;
const byte OLD_SDA_PIN = 7;

U8X8_SH1106_128X64_NONAME_HW_I2C newOled(U8X8_PIN_NONE);
U8X8_SSD1306_128X64_NONAME_SW_I2C oldOled(OLD_SCL_PIN, OLD_SDA_PIN, U8X8_PIN_NONE);

unsigned long lastNew = 0;
unsigned long lastOld = 0;
unsigned long newCount = 0;
unsigned long oldCount = 0;
unsigned long newWriteUs = 0;
unsigned long oldWriteUs = 0;
bool newReady = false;

void setupDisplay(U8X8 &display, const char *deck, const char *controller, const char *bus) {
    display.setI2CAddress(OLED_ADDRESS << 1);
    display.begin();
    display.setContrast(100);
    display.setFont(u8x8_font_chroma48medium8_r);
    display.clearDisplay();
    display.drawString(0, 0, "PocketRave");
    display.drawString(0, 2, deck);
    display.drawString(0, 3, controller);
    display.drawString(0, 4, bus);
    display.drawString(0, 6, "Count:");
}

unsigned long updateCounter(U8X8 &display, unsigned long count) {
    char value[11];
    snprintf(value, sizeof(value), "%10lu", count);
    unsigned long started = micros();
    display.drawString(6, 6, value);
    return micros() - started;
}

void setup() {
    Serial.begin(115200);
    Wire.begin();
    Wire.setWireTimeout(25000, true);
    Wire.beginTransmission(OLED_ADDRESS);
    newReady = Wire.endTransmission() == 0;

    if (newReady) {
        setupDisplay(newOled, "DECK 1 - 1.3in", "SH1106", "HW I2C 0x3C");
        newWriteUs = updateCounter(newOled, newCount);
        Serial.println(F("New OLED: hardware I2C 0x3C responded"));
    } else {
        Serial.println(F("New OLED missing on A4/A5"));
    }

    setupDisplay(oldOled, "DECK 2 - 0.96in", "SSD1315", "SW I2C 0x3C");
    oldWriteUs = updateCounter(oldOled, oldCount);
    Serial.println(F("Old OLED: software I2C D6/D7; verify visually"));
    Serial.println(F("Independent counters update every 1 s and 1.5 s. Send s for timing."));
    lastNew = lastOld = millis();
}

void loop() {
    unsigned long now = millis();
    if (newReady && now - lastNew >= 1000) {
        lastNew = now;
        newWriteUs = updateCounter(newOled, ++newCount);
    }
    if (now - lastOld >= 1500) {
        lastOld = now;
        oldWriteUs = updateCounter(oldOled, ++oldCount);
    }
    if (Serial.available() && Serial.read() == 's') {
        Serial.print(F("New counter write: "));
        Serial.print(newWriteUs);
        Serial.print(F(" us | Old counter write: "));
        Serial.print(oldWriteUs);
        Serial.println(F(" us"));
    }
}
