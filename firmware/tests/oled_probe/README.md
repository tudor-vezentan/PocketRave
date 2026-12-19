# 1.3-inch OLED probe

The photographed module is marked `1.30 IIC Ver: 3.1` with front pin labels GND, VCC, SCK and SDA. A [similar 1.30 IIC module datasheet](https://leeselectronic.com/img/cms/CMS/OLED_DISPLAY.pdf) describes the SH1106 controller, 128×64 resolution and 3.3–5 V supply. The photographed pin order differs from that reference, so follow the actual module labels. Verify the driver compatibility visually; the I2C address alone does not identify a display controller.

Disconnect USB and previous modules. Connect **only the new OLED** to the Uno as follows.

| OLED | Arduino Uno |
|---|---|
| GND | GND |
| VCC | 5 V |
| SCK | A5 (SCL) |
| SDA | A4 |

Use the installed U8g2 library and Serial Monitor at 115200 baud. The test scans the bus and starts with SH1106, using a page-buffer constructor and a frame with edge markers. Send `s` to try SSD1306 and `h` to return to SH1106. Compare whether all edges, text, and bars appear at the expected positions. The scan reports the seven-bit address and the test also reports the per-driver page-buffer size and approximate full-frame draw time. See [U8g2 page rendering and address documentation](https://github.com/olikraus/u8g2/wiki/u8g2reference).

The old 0.96-inch OLED is already validated at 0x3C with the SSD1306-compatible driver. After the new address and compatible driver are confirmed, test the two screens independently on separate I2C addresses, or use distinct buses if both are fixed at 0x3C. Two full buffers total 2048 bytes before other variables on an Uno; page buffers or U8x8 text mode are better suited to this prototype. Do not change any address jumpers or traces during this test.

The probe builds on Arduino Uno using U8g2 2.36.19. Its two page-buffer driver objects use approximately 1052 bytes of static SRAM including the sketch and library state; each graphics page buffer is 128 bytes.

## Physical results

- The owner confirmed I2C address `0x3C` for the new display and provided photographs of both driver patterns. The SH1106 pattern rendered the complete border and edge markers. SSD1306 produced a horizontal offset and incomplete/doubled edge, confirming SH1106-compatible operation.
- Serial Monitor reported a 128-byte page buffer and a 94 ms full-frame render with SH1106; SSD1306 took 96 ms. The Arduino IDE reported 1052 bytes of static SRAM for the two-driver probe.
- The old display also uses 0x3C. Continue with the [independent dual-bus test](../dual_oled_test/README.md) to verify simultaneous display operation with a low-memory text-mode implementation.
