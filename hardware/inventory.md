# Hardware inventory

The project owner confirmed that the component order has arrived in full. Quantities below describe the current inventory, including previously owned components.

| Component | Quantity | Planned use or test |
|---|---:|---|
| Arduino Uno | 1 | Current prototype microcontroller |
| ESP32 ESP-WROOM-32 DevKit1 | 1 | Available for future architectural evaluation |
| CD74HC4067 analog multiplexer | 1 | 16 selectable analog channels |
| PCF8575 digital I/O expander | 1 | 16 digital ports over I2C |
| TTP229 capacitive touch module | 1 | 16 touch pads |
| Rotary potentiometers | 4 | Existing analog controls |
| 10 kΩ linear slide potentiometers | 3 | Proposed deck tempos and crossfader |
| KY-040 rotary encoders with push buttons | 4 | Jog wheels and additional controls |
| SPDT switches | 4 | Mode and effect enable controls |
| Physical push buttons | 6 | Existing controls |
| OLED, 0.96 inch GME12864-51 | 1 | Validated at I2C address 0x3C |
| OLED, 1.3 inch | 1 | 1.30 IIC Ver. 3.1, SH1106-compatible, 128×64, physically detected at 0x3C |
| WS2812B LED strip | 1 continuous strip, 25 LEDs | Addressable RGB feedback; exposed solder pads, physical test deferred until secure connections are available |
| HC-SR04 ultrasonic sensor | 1 | Air Echo |
| Microphone module | 1 | Clap Tap BPM |
| IR proximity sensor | 1 | Progressive Slip Roll |
| LDR | 1 or more | Ambient brightness |
| Four-lead RGB LED | 1 | Previously validated brightness test |
| Double-sided perforated prototyping boards, 7 × 9 cm | 2 | Future assembly |
| Dupont jumpers | 80 | Breadboard prototypes |

Use the Arduino Uno for the initial independent hardware tests. Confirm each module's labels, voltage and behavior before allocating permanent pins. The ESP32 remains available; platform selection will follow resource and simultaneous-operation testing. Breadboard-only testing is the current stage.

The [development roadmap](../docs/roadmap.md) defines the required test order. Wiring and results are documented in [pinout.md](pinout.md) and the corresponding test sketch notes.
