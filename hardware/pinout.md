# Prototype pinout

Arduino Uno, current breadboard setup. Disconnect USB before rewiring.

| Pin | Function |
|---|---|
| A0–A3 | Four potentiometers |
| A4 | Microphone analog output (will need relocation for I2C OLED) |
| D2 | Encoder CLK |
| D3 | Encoder DT |
| D4 | Encoder SW |
| D5 | Ultrasonic TRIG (provisional reconstructed bench test) |
| D6 | Ultrasonic ECHO (provisional reconstructed bench test) |
| D7 | Microphone digital output (not used by current microphone sketch) |
| D8 | IR OUT, active LOW |
| D9–D13 | Currently unassigned |
| D0–D1 | USB serial |

The main sketch only implements pots and encoder. Microphone, IR, ultrasonic and lighting sketches are independent.

## Temporary LDR and OLED bench wiring

Disconnect USB before rewiring. The LDR bench test temporarily uses A0; disconnect the potentiometer signal currently connected to A0. For a bare LDR, connect it from 5 V to A0 and connect a 10 kΩ resistor from A0 to GND. If using a module, confirm its voltage and analog output requirements first.

The Uno uses A4 for SDA and A5 for SCL. Disconnect the microphone analog signal from A4 before enabling I2C. The packaging identifies the module as GME12864-51 (GM009605v4.3 PCB), a 0.96-inch 128x64 yellow/blue OLED using an SSD1315 controller. Its module supports a 3.3–5 V supply and its front pin labels are GND, VDD, SCK and SDA. Connect GND to GND, VDD to 5 V, SCK to A5 (I2C SCL), and SDA to A4. Confirm the detected I2C address using the diagnostic sketch. Both display pins are reserved for I2C during this test. [Manufacturer datasheet](https://www.icbanq.com/icdownload/data/ICBShop/Board/202208/97ca8408ea44461690249a0d17ca75b0.pdf).

The LDR probe reports readings to Serial Monitor, without allocating a new serial control ID or driving an audio effect. The final LDR analog channel will be chosen after multiplexer integration.

The project owner verified the OLED at I2C address 0x3C and LDR readings of approximately 633–654 in room light and 270 when covered. Bridge the two halves of each split breadboard power rail separately to maintain a continuous 5 V and GND supply.

## Temporary RGB bench wiring

The separate RGB test uses the same LDR and OLED wiring.

| RGB LED connection | Arduino connection |
|---|---|
| Lead 4, red | D9 through its own 220 Ω resistor |
| Lead 2, green | D10 through its own 220 Ω resistor |
| Lead 1, blue | D11 through its own 220 Ω resistor |
| Lead 3, longest | GND (common cathode) |

The owner identified the pin order for the tested LED from the shortest lead toward the other outer lead. The RGB test succeeded with common cathode and individual current-limiting resistors. This is diagnostic wiring and does not reserve the PWM pins in the final controller. Position the LDR away from LEDs in the final enclosure; proximity raised the observed readings to approximately 800 unshaded and 600 shaded.

## Provisional expansion

The three incoming slide potentiometers are provisionally assigned to Deck 1 tempo, Deck 2 tempo and crossfader, respectively. Their analog channels will be assigned after the delivered inventory and multiplexer integration are verified.

The expansion modules have arrived. See the [confirmed inventory](inventory.md). Reserve final pin and control assignments until each module and the combined system have been validated. Resolve A4 microphone/I2C sharing during integration. See the [hardware validation sequence](../docs/roadmap.md).

The Uno uses A4/A5 for I2C, leaving A0–A3 as direct analog channels. One CD74HC4067 can multiplex 16 slow analog controls through one analog input using four selection lines; preserve a direct analog input for microphone sampling. The PCF8575 adds 16 digital inputs/outputs through I2C. Keep fast jog-wheel signals on the Uno where possible.

Two I2C OLEDs can share A4/A5 if their addresses differ. If both have the same fixed address, an I2C multiplexer such as the TCA9548A is an option. Prefer text or page-buffer rendering on the Uno's 2 KB SRAM and verify display update timing alongside scratching. These are provisional architecture options pending delivery and integration tests.

## Test 1 — CD74HC4067 temporary wiring

Use a breadboard, Arduino Uno, one CD74HC4067 breakout and three rotary potentiometers. Disconnect USB before rewiring. Isolate the previous prototype from the Uno for this test; in particular, disconnect the LDR or potentiometer signal from A0 and the RGB LED signals from D9–D11. Use a common 5 V and GND supply for the multiplexer and potentiometers. Check that the breakout headers are already attached before using a breadboard.

| CD74HC4067 label | Uno or breadboard connection |
|---|---|
| VCC | 5 V |
| GND | GND |
| EN (active low) | GND |
| SIG / COM | A0 |
| S0 | D9 |
| S1 | D10 |
| S2 | D11 |
| S3 | D12 |
| C0 / I0 | Potentiometer 1 center terminal |
| C1 / I1 | Potentiometer 2 center terminal |
| C2 / I2 | Potentiometer 3 center terminal |

Connect one outer terminal of each potentiometer to 5 V and the other outer terminal to GND. Unused multiplexer channels remain unconnected and are skipped by the test. The chip supports a 2–6 V supply; the signal voltage must remain between GND and VCC. See the [TI datasheet](https://www.ti.com/product/CD74HC4067).

Use `firmware/tests/cd74hc4067_test/cd74hc4067_test.ino` and Serial Monitor at 115200 baud. See the [test notes and physical results](../firmware/tests/cd74hc4067_test/README.md). C0–C2 passed the recorded breadboard test.

## Test 2 — PCF8575 temporary wiring

Disconnect USB and isolate all earlier modules before wiring. Use the module's five-pin communication header and leave the solder bridges and side VDD pins untouched.

| Module header | Arduino Uno |
|---|---|
| GND | GND |
| VCC | 5 V |
| SDA | A4 |
| SCL | A5 |
| INT | Unconnected |

Connect two buttons between P00/GND and P01/GND. Connect the SPDT common to P10 and one outer contact to GND; leave the other contact open. See the [standalone test](../firmware/tests/pcf8575_test/README.md).

## Test 3 — TTP229 HW-136 temporary wiring

Disconnect USB and the earlier modules. Keep the pad surface clear at power-on.

| Module | Uno |
|---|---|
| VCC | 5 V |
| GND | GND |
| SCL | D4 |
| SDO | D2 |
| OUT1–OUT8 | Unconnected |

Use the [standalone test and option-link instructions](../firmware/tests/ttp229_test/README.md). The interface uses its own clock/data protocol.

## Test 4 — Four KY-040 encoders

Disconnect USB and all previous modules. Connect the four encoders directly to Uno inputs for this bench test.

| Encoder terminal | E1 | E2 | E3 | E4 |
|---|---|---|---|---|
| CLK | D2 | D4 | D6 | D8 |
| DT | D3 | D5 | D7 | D9 |
| SW | D10 | D11 | D12 | A0 |
| + | 5 V | 5 V | 5 V | 5 V |
| GND | GND | GND | GND | GND |

See the [standalone encoder test](../firmware/tests/ky040_test/README.md). The test requires the ATmega328P Uno pin-change interrupt registers.

## Test 5 — Three HW-233 sliders

Disconnect USB and all previous modules, including I2C devices. Both tracks of each slider are powered from 5 V and share Uno ground for this standalone test.

| Terminal | S1 | S2 | S3 |
|---|---|---|---|
| OTA | A0 | A2 | A4 |
| OTB | A1 | A3 | A5 |
| Both VCC | 5 V | 5 V | 5 V |
| Both GND | GND | GND | GND |

See the [standalone slider test](../firmware/tests/slider_test/README.md). These are temporary bench assignments.

## Test 6 — 1.3-inch I2C OLED

Disconnect USB and all previous modules, including the old OLED. Connect the new module using the labels on the front.

| OLED | Uno |
|---|---|
| GND | GND |
| VCC | 5 V |
| SCK | A5 |
| SDA | A4 |

Use the [OLED probe](../firmware/tests/oled_probe/README.md) to identify its address and driver compatibility before the dual-display test.

Both OLEDs were detected separately at 0x3C. For the [dual OLED bench test](../firmware/tests/dual_oled_test/README.md), retain new OLED SDA/SCK on A4/A5 and connect old OLED SDA/SCK to D7/D6 respectively. Power both from shared 5 V and GND. Keep the buses' signal lines separate.

## Test 7 — WS2812B strip

The inventory contains one continuous 25-LED strip. Use secure insulated contacts and a separate regulated 5 V supply; connect strip GND to supply GND and Uno GND. Disconnect USB and supply power before wiring. Connect Din to D6 through 300–500 Ω and leave DO unconnected. See the [standalone test and power notes](../firmware/tests/ws2812b_test/README.md). Physical testing is deferred until secure connections are available.
