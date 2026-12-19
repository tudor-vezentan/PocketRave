# PCF8575 bench test

Use the Arduino Uno with only the pictured 16-bit I/O expander connected. Its open VCC–VDD bridge and onboard regulator/level-shifting circuit indicate the module's default configuration; feed its header VCC from Uno 5 V and leave the VDD header and solder pads alone. Connect SDA to A4, SCL to A5, and GND to Uno GND. Leave INT disconnected. See [module description](https://www.tinytronics.nl/en/communication-and-signals/io-converters/open-smart-pcf8575-io-expander-module-16-extra-io-pins) and [PCF8575 datasheet](https://www.ti.com/lit/ds/symlink/pcf8575.pdf).

| Input | Connection |
|---|---|
| P00 | Momentary button to GND |
| P01 | Second momentary button to GND |
| P10 | SPDT common terminal; one outer terminal to GND; other outer terminal unconnected |

Use a 115200 baud Serial Monitor. Confirm a single I2C device in 0x20–0x27. The sketch writes two 0xFF bytes before reading the inputs and applies independent 20 ms debounce to all sixteen inputs. The active input list prints only when a debounced state changes. Send `s` to report successful 16-bit scans per second and read errors since startup or the previous statistics request.

Example output (illustrative):

```text
I2C device at 0x20
Ready. Ground an input to activate it. Send s for scan statistics.
Active: none
Active: P00
Active: P00 P01
Active: P01
Active: none
Active: P10
Active: P00 P10
```

Test each button separately, both together, and switch positions with the buttons. One debounced event should appear for each settled change; no changes should appear when untouched. For four-leg momentary buttons, use diagonally opposite terminals of the tested button type. With USB disconnected, move the switch common or a button wire to each remaining port in turn to verify the complete input bank. Send `s` after several seconds and record the scan rate and error count.

## Physical results

- The owner's module responded at I2C address `0x27` and reported 1888 complete 16-bit scans/s with zero read errors in the initial test.
- After correcting the momentary button wiring, P00 and P01 activated and released independently, including simultaneous activation. P10 also changed with the SPDT switch. The recorded output confirmed all three inputs active together (`P00 P01 P10`).
- The owner subsequently confirmed that each of the remaining thirteen physical terminals detected the button. All sixteen inputs passed individual physical verification.
