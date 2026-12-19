# CD74HC4067 bench test

## Setup

Use the Arduino Uno, a CD74HC4067 breakout with attached headers, three rotary potentiometers and an isolated breadboard. Use the existing 115200 baud serial setup. The temporary wiring is in [hardware/pinout.md](../../../hardware/pinout.md#test-1--cd74hc4067-temporary-wiring).

[Wiring diagram](../../../hardware/diagrams/cd74hc4067-test.png).

The multiplexer selects only one analog channel at a time. This test scans C0, C1 and C2 consecutively, allowing three controls to be read independently using one Uno analog pin. After switching a channel, it pauses for five microseconds and discards the first ADC conversion before reading the value.

## Serial Monitor

Example format (illustrative, not measured):

```text
C0 raw=512 range=0..1023 span=2 | C1 raw=240 range=0..1020 span=3 | C2 raw=800 range=1..1023 span=1 | scans/s=1450 avg_scan_us=680
```

- `raw`: present 10-bit ADC reading, 0–1023.
- `range`: minimum and maximum observed since startup or the last calibration reset. Send `r` via Serial Monitor to reset these endpoints.
- `span`: peak-to-peak raw variation during the last report window, useful when a knob is stationary.
- `scans/s`: measured complete three-channel scans per second, including serial reporting overhead.
- `avg_scan_us`: mean active scanning time for all three channels, excluding serial reporting.

## Physical checks

1. Connect all three potentiometers and set them near the middle. Confirm independent raw readings on C0, C1 and C2.
2. Move only potentiometer 1 while leaving 2 and 3 stationary. Confirm only C0 follows the movement. Repeat for C1 and C2.
3. Send `r`, then rotate each potentiometer through its full travel. Record the observed min/max endpoints and approximate center. Small endpoint differences are possible.
4. Hold all three controls stationary for at least five seconds. Record the fluctuation spans; a few ADC counts are a reasonable initial target. Investigate larger changes or channel interaction before proceeding.
5. Move two or three controls during the same report interval and confirm all respond. Record scans/s and avg_scan_us.

## Physical results

The project owner's recorded breadboard test verified three potentiometers on C0–C2.

- All three channels reached the full ADC range of 0–1023.
- Stationary readings typically showed a span of 0–2 ADC counts.
- Individual movement and simultaneous movement of C0 and C2 were observed; stationary channels remained stable.
- Complete three-channel scanning ran at approximately 1270–1276 scans/s, with an average active scan time of 768 microseconds.

The three-channel bench test passed. Repeat calibration and timing measurements with the final channel count and wiring during combined hardware testing. Mechanical midpoint calibration and simultaneous movement of all three controls were not measured.
