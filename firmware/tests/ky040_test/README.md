# Four KY-040 encoder bench test

The photographed HW-040 modules have CLK, DT, SW, + and GND terminals. Use Uno 5 V and a shared ground. See the [module evaluation circuit](https://components101.com/sites/default/files/component_datasheet/KY-04-Rotary-Encoder-Datasheet.pdf) and [Uno pinout](https://docs.arduino.cc/static/c57a658e0f7afad334f6f73e82dfd83d/A000066-full-pinout.pdf).

Disconnect USB and all previous modules. Connect the four encoders as follows; these assignments are for this standalone test only.

| Module terminal | E1 | E2 | E3 | E4 |
|---|---|---|---|---|
| CLK | D2 | D4 | D6 | D8 |
| DT | D3 | D5 | D7 | D9 |
| SW | D10 | D11 | D12 | A0 |
| + | 5 V | 5 V | 5 V | 5 V |
| GND | GND | GND | GND | GND |

The sketch uses ATmega328P pin-change interrupts on D2–D9 and a two-bit quadrature transition table to count valid motion in either direction. SW inputs use internal pull-ups and independent 25 ms debounce. Rotation reports occur at most once per 200 ms per encoder when a count or error changes. An invalid transition is a simultaneous change of both signals between observed states, potentially indicating noise or missed edges. Bounce can cancel itself in the signed count; the invalid counter cannot detect every missed edge.

Open Serial Monitor at 115200 baud. Expected example output (illustrative):

```text
E1 ticks=4 delta=4 ticks/s=20 invalid=0
E1 ticks=0 delta=-4 ticks/s=-20 invalid=0
E1 button pressed
E1 button released
```

`ticks` counts individual quadrature transitions; the number per mechanical detent may vary across encoder models. `delta` and `ticks/s` are signed movement and average movement rate over the report interval. Send `r` to reset counts and invalid transitions.

1. Rotate each encoder clockwise by ten physical clicks, then ten counterclockwise. Record direction and count per click; the net count should return close to zero (ideally exactly zero). Repeat for all four.
2. Press and release each button; verify one press and release for the correct encoder. Hold a button while rotating its encoder.
3. Rotate each encoder quickly and reverse direction repeatedly. Check responsiveness, counts and invalid transitions.
4. Rotate two encoders simultaneously, including opposite directions, and press a third or hold a button. Confirm independent counts and button events. Repeat with other pairs.

## Physical results

- The owner's recorded bench test showed valid bidirectional rotation on E1–E4. Slow detents typically produced two quadrature ticks. Counts returned to zero on E1, E2 and E3 following equal rotation in opposite directions; E4 also showed reversal and a decreasing count.
- All four push buttons produced independent press and release events. Rapid direction changes were observed, with rates up to at least 80 ticks/s averaged over the 200 ms report window. The visible `invalid` counters remained zero throughout the sampled recording.
- Simultaneous movement of E1 and E4 was observed near the end of the recording, and both channels reported independent changes. The owner described difficulty holding and spinning the bare shafts and noted their mechanical detents and resistance to free rotation.

Functional bench testing passed. The KY-040 remains a provisional jog-wheel option for cueing, beat alignment and basic scratching. Evaluate a lightweight, comfortably sized control and secure mounting before committing to the enclosure. A larger disc improves leverage but does not increase angular resolution or eliminate detents. If smoother, freely rotating wheels are required, evaluate a detent-free high-resolution optical encoder or a contactless magnetic angle sensor with a supported shaft. Final jog-wheel resolution and latency must be assessed in Mixxx after hardware integration.
