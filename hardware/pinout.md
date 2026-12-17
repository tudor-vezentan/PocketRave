# Prototype pinout

Arduino Uno, current breadboard setup. Disconnect USB before rewiring.

| Pin | Function |
|---|---|
| A0–A3 | Four potentiometers |
| A4 | Microphone analog output (will need relocation for I2C OLED) |
| D2 | Encoder CLK |
| D3 | Encoder DT |
| D4 | Encoder SW |
| D5–D6 | Ultrasonic trigger/echo pair; exact assignment to be recovered |
| D7 | Microphone digital output (not used by current microphone sketch) |
| D8 | IR OUT, active LOW |
| D9–D13 | Currently unassigned |
| D0–D1 | USB serial |

The main sketch only implements pots and encoder. Microphone and IR sketches are independent. Ultrasonic firmware was not recovered.
