#include <Wire.h>
#include <U8x8lib.h>

// GME12864-51 uses an SSD1315 with an SSD1306-compatible command set.
U8X8_SSD1306_128X64_NONAME_HW_I2C oled(U8X8_PIN_NONE);

const int LDR_PIN = A0;
const byte RGB_PINS[] = {9, 10, 11}; // Red, green, blue
const bool RGB_COMMON_ANODE = false; // Change to true for a common-anode LED.
const unsigned long COLOR_INTERVAL_MS = 4000;
const unsigned long SAMPLE_INTERVAL_MS = 50;
const unsigned long DISPLAY_INTERVAL_MS = 250;
const float SMOOTHING = 0.1;

// Provisional calibration based on the observed covered and room-light readings.
// Measure a brighter environment before finalizing the upper limit.
const int DARK_READING = 260;
const int BRIGHT_READING = 850;
const int MIN_CONTRAST = 24;
const int MAX_CONTRAST = 255;

unsigned long lastSample = 0;
unsigned long lastDisplay = 0;
float filteredLight = 0;
int rawLight = 0;
int lastContrast = -1;
bool oledReady = false;

void setRgbColor(byte color, int brightness) {
    for (byte channel = 0; channel < 3; channel++) {
        int level = (channel == color) ? brightness : 0;
        if (RGB_COMMON_ANODE) {
            level = 255 - level;
        }
        analogWrite(RGB_PINS[channel], level);
    }
}

bool respondsAt(byte address) {
    Wire.beginTransmission(address);
    return Wire.endTransmission() == 0;
}

void setup() {
    Serial.begin(115200);
    for (byte channel = 0; channel < 3; channel++) {
        digitalWrite(RGB_PINS[channel], RGB_COMMON_ANODE ? HIGH : LOW);
        pinMode(RGB_PINS[channel], OUTPUT);
    }
    Wire.begin();
    Wire.setWireTimeout(25000, true);

    byte oledAddress = 0;
    if (respondsAt(0x3C)) {
        oledAddress = 0x3C;
    } else if (respondsAt(0x3D)) {
        oledAddress = 0x3D;
    }

    if (oledAddress) {
        oled.setI2CAddress(oledAddress << 1);
        oled.begin();
        oled.setFont(u8x8_font_chroma48medium8_r);
        oled.clearDisplay();
        oled.drawString(0, 0, "PocketRave");
        oled.drawString(0, 2, "Ambient light");
        oledReady = true;
        Serial.print("OLED I2C address: 0x");
        Serial.println(oledAddress, HEX);
    } else {
        Serial.println("OLED not found at 0x3C or 0x3D");
    }

    rawLight = analogRead(LDR_PIN);
    filteredLight = rawLight;
}

void loop() {
    unsigned long now = millis();

    if (now - lastSample >= SAMPLE_INTERVAL_MS) {
        lastSample = now;
        rawLight = analogRead(LDR_PIN);
        filteredLight += SMOOTHING * (rawLight - filteredLight);
    }

    if (now - lastDisplay >= DISPLAY_INTERVAL_MS) {
        lastDisplay = now;

        int light = constrain((int)(filteredLight + 0.5), DARK_READING, BRIGHT_READING);
        int contrast = map(light, DARK_READING, BRIGHT_READING, MIN_CONTRAST, MAX_CONTRAST);
        int percent = map(light, DARK_READING, BRIGHT_READING, 0, 100);
        byte color = (now / COLOR_INTERVAL_MS) % 3;
        const char* colorNames[] = {"RED", "GREEN", "BLUE"};
        setRgbColor(color, contrast);

        if (oledReady) {
            if (lastContrast < 0 || abs(contrast - lastContrast) >= 3) {
                oled.setContrast(contrast);
                lastContrast = contrast;
            }

            char line[17];
            snprintf(line, sizeof(line), "LDR: %4d       ", rawLight);
            oled.drawString(0, 4, line);
            snprintf(line, sizeof(line), "Light: %3d%%    ", percent);
            oled.drawString(0, 5, line);
            snprintf(line, sizeof(line), "Contrast: %3d  ", lastContrast);
            oled.drawString(0, 6, line);
            snprintf(line, sizeof(line), "RGB: %-5s      ", colorNames[color]);
            oled.drawString(0, 7, line);
        }

        Serial.print("LDR raw: ");
        Serial.print(rawLight);
        Serial.print(" | filtered: ");
        Serial.print(filteredLight, 1);
        Serial.print(" | contrast: ");
        Serial.print(contrast);
        Serial.print(" | RGB: ");
        Serial.println(colorNames[color]);
    }
}
