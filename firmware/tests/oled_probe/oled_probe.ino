#include <Wire.h>
#include <U8g2lib.h>

// One 128-byte page per driver, instead of a 1024-byte full screen buffer.
U8G2_SH1106_128X64_NONAME_1_HW_I2C sh1106(U8G2_R0, U8X8_PIN_NONE);
U8G2_SSD1306_128X64_NONAME_1_HW_I2C ssd1306(U8G2_R0, U8X8_PIN_NONE);

byte address = 0;

void showPattern(U8G2 &display, const char *driver) {
    display.setI2CAddress(address << 1);
    display.begin();
    display.setContrast(100);
    unsigned long started = micros();
    display.firstPage();
    do {
        display.drawFrame(0, 0, 128, 64);
        display.setFont(u8g2_font_6x10_tf);
        display.drawStr(8, 13, "PocketRave OLED");
        display.drawStr(8, 26, driver);
        display.drawStr(8, 39, "128 x 64");
        display.drawBox(3, 54, 7, 7);
        display.drawBox(118, 54, 7, 7);
        display.drawHLine(12, 57, 104);
        display.drawVLine(64, 46, 15);
    } while (display.nextPage());
    unsigned long elapsedMs = (micros() - started) / 1000;
    Serial.print(F("Driver: "));
    Serial.print(driver);
    Serial.print(F(" | Page buffer: "));
    Serial.print(8 * display.getBufferTileHeight() * display.getBufferTileWidth());
    Serial.print(F(" bytes | Frame: "));
    Serial.print(elapsedMs);
    Serial.println(F(" ms"));
}

void setup() {
    Serial.begin(115200);
    Wire.begin();
    Wire.setWireTimeout(25000, true);
    Serial.println(F("PocketRave OLED probe | connect one OLED only"));

    byte oledCount = 0;
    for (byte probe = 8; probe < 120; probe++) {
        Wire.beginTransmission(probe);
        if (Wire.endTransmission() == 0) {
            Serial.print(F("I2C device at 0x"));
            Serial.println(probe, HEX);
            if (probe == 0x3C || probe == 0x3D) {
                address = probe;
                oledCount++;
            }
        }
    }
    if (oledCount != 1) {
        Serial.println(F("Expected one OLED at 0x3C or 0x3D. Check wiring and reset."));
        address = 0;
        return;
    }

    showPattern(sh1106, "SH1106");
    Serial.println(F("Send h for SH1106, s for SSD1306. Check all four borders."));
}

void loop() {
    if (!address || !Serial.available()) return;
    char command = Serial.read();
    if (command == 'h') showPattern(sh1106, "SH1106");
    if (command == 's') showPattern(ssd1306, "SSD1306");
}
