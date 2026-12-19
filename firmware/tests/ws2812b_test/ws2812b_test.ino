#include <Adafruit_NeoPixel.h>

const byte DATA_PIN = 6;
const byte PIXEL_COUNT = 25;  // Owner-confirmed continuous strip; use a separate regulated 5 V supply.
const byte LEVEL = 16;
const unsigned long STEP_MS = 400;

Adafruit_NeoPixel pixels(PIXEL_COUNT, DATA_PIN, NEO_GRB + NEO_KHZ800);
byte pixelIndex = 0;
byte colorIndex = 0;
unsigned long lastStep = 0;
bool chasing = true;

uint32_t colorAt(byte index) {
    if (index == 0) return pixels.Color(LEVEL, 0, 0);
    if (index == 1) return pixels.Color(0, LEVEL, 0);
    return pixels.Color(0, 0, LEVEL);
}

void showStep() {
    pixels.clear();
    pixels.setPixelColor(pixelIndex, colorAt(colorIndex));
    pixels.show();
    Serial.print(F("Pixel "));
    Serial.print(pixelIndex + 1);
    Serial.print(F(" / "));
    Serial.println(PIXEL_COUNT);
}

void setup() {
    Serial.begin(115200);
    pixels.begin();
    pixels.clear();
    pixels.show();
    Serial.println(F("PocketRave WS2812B strip test"));
    Serial.println(F("One dim pixel at a time. r/g/b: all dim red/green/blue; c: chase; x: off."));
    showStep();
    lastStep = millis();
}

void loop() {
    if (Serial.available()) {
        char command = Serial.read();
        if (command == 'r' || command == 'g' || command == 'b') {
            chasing = false;
            byte color = command == 'r' ? 0 : (command == 'g' ? 1 : 2);
            for (byte i = 0; i < PIXEL_COUNT; i++) pixels.setPixelColor(i, colorAt(color));
            pixels.show();
            Serial.println(F("All pixels at low brightness."));
        } else if (command == 'x') {
            chasing = false;
            pixels.clear();
            pixels.show();
            Serial.println(F("Pixels off."));
        } else if (command == 'c') {
            chasing = true;
            pixelIndex = colorIndex = 0;
            showStep();
            lastStep = millis();
        }
    }

    unsigned long now = millis();
    if (chasing && now - lastStep >= STEP_MS) {
        lastStep = now;
        pixelIndex++;
        if (pixelIndex >= PIXEL_COUNT) {
            pixelIndex = 0;
            colorIndex = (colorIndex + 1) % 3;
        }
        showStep();
    }
}
