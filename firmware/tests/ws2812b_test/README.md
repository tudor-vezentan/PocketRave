# WS2812B strip bench test

The photographed strip has exposed +5V, Din, DO and GND copper pads. The arrows indicate the direction of data flow from Din to DO. Each LED can be addressed independently; +5V and GND are common along the strip. See [Worldsemi documentation](https://www.world-semi.com/ws2812-family/) and [Adafruit wiring practices](https://learn.adafruit.com/adafruit-neopixel-uberguide/best-practices).

The owner clarified that the inventory contains one continuous 25-pixel strip. Keep it intact for the initial test. Secure the three separate contacts with a compatible solderless three-pin strip connector or other properly insulated fixed contacts; do not hold loose conductors against the live pads. Disconnect USB and previous modules while wiring. The physical test is deferred until connections can be secured.

| Strip input pad | Uno connection |
|---|---|
| +5V | Separate regulated 5 V supply, sized for the complete strip (2 A or greater for the conservative full-white bound) |
| Din | D6 through a 300–500 Ω series resistor (two 220 Ω resistors in series are suitable) |
| GND | Supply GND and Uno GND |
| DO | Unconnected |

Follow the recommended supply decoupling practices, using a 500–1000 µF capacitor rated at least 6.3 V across the strip supply if available. For the complete strip, use a suitable separate regulated 5 V supply and common ground with the Uno, without connecting the external +5 V to the Uno's USB-powered +5 V rail. Use up to 60 mA per RGB pixel as a conservative full-white sizing estimate until the strip revision and actual current consumption have been established. The 25-pixel strip could therefore require up to 1.5 A; actual current depends on the revision and brightness. An ESP32 may require a 3.3-to-5 V data level shifter, depending on the pixel revision.

Install **Adafruit NeoPixel** via Arduino IDE Library Manager ([library installation](https://learn.adafruit.com/adafruit-neopixel-uberguide/arduino-library-installation)). The sketch starts with one dim pixel moving along the strip and cycling red, green and blue. Serial Monitor at 115200 baud reports the current pixel index. Commands `r`, `g`, `b` illuminate the strip in one dim color, `c` resumes the chase, and `x` turns all pixels off. The maximum color value is 16/255 in this initial test.

The sketch compiles for Uno with Adafruit NeoPixel 1.16.0 (4580 bytes flash, 226 bytes static SRAM, plus the 3-byte-per-pixel dynamically allocated color buffer).

Confirm the input direction, pixel order and colors. Test LDR-controlled brightness after the basic strip and power arrangement are validated. Physical results pending; the owner requested proceeding with preliminary layout design while this test is deferred.
