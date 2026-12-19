# Dual OLED bench test

Both displays were detected separately at 0x3C. The new 1.3-inch display uses the visually validated SH1106 driver and the old 0.96-inch SSD1315 uses the SSD1306-compatible driver. Use separate I2C buses for this isolated test so that their identical addresses do not conflict. U8x8 text mode writes directly to the display and requires no framebuffer; see [U8x8 documentation](https://github.com/olikraus/u8g2/wiki/u8x8setupcpp).

Disconnect USB and previous modules. Keep the new OLED on the Uno hardware I2C bus, and connect the old OLED to independent software I2C pins.

| Terminal | New OLED (1.3 inch) | Old OLED (0.96 inch) |
|---|---|---|
| GND | Uno GND | Uno GND |
| VCC/VDD | Uno 5 V | Uno 5 V |
| SCK | A5 | D6 |
| SDA | A4 | D7 |

Do not join the clock or data lines of the two buses. The power and ground are shared. Use Serial Monitor at 115200 baud. The new display should show DECK 1 and a counter advancing every second; the old display should show DECK 2 and a counter advancing every 1.5 seconds. Send `s` to report the most recent ten-character counter write time for each display. Verify different labels and counters on both screens at the same time. The software bus is write-only at the library level; visual confirmation is required.

The compiled Uno sketch uses 812 bytes of static SRAM (39%), leaving 1236 bytes for stack and local variables. These are temporary pin assignments. A dedicated I2C multiplexer or an ESP32 with independently configured I2C controllers can be evaluated when selecting the final architecture.

## Physical results

- The owner's video showed distinct DECK 1 and DECK 2 text and independent advancing counters (e.g. 42 and 28 at the start, then 45 and 30). Both displays operated simultaneously at address 0x3C via separate buses.
- Serial measurements for a ten-character counter write were 9284–9288 µs on hardware I2C and 94884–94904 µs on software I2C (approximately 9.3 ms and 94.9 ms, respectively).
- The Arduino IDE confirmed 11016 bytes of flash and 812 bytes of static SRAM. The software-bus write is much longer than the hardware-bus write; this configuration proves simultaneous functionality, but blocking display updates and remaining SRAM need evaluation alongside time-sensitive controls in the combined test.
- Some video frames showed partially missing horizontal text bands on both displays; this is consistent with camera/display scan interaction. Visual stability to the naked eye remains to be confirmed if the owner observed flicker.

The dual-display functional bench test passed. Prefer bounded partial updates and evaluate faster hardware I2C access in the final architecture.
