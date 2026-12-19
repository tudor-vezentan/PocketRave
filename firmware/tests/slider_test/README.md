# Three HW-233 slider bench test

The photographed slide potentiometer has two 10 kΩ analog tracks operated by the same mechanical slider. Each header exposes GND, VCC and an output (OTA or OTB). Power both headers from Uno 5 V and a common ground for this isolated test. See the [HW-233 module specification](https://allnewsemi.com.cn/show-219789.html).

Disconnect USB and all previous modules, including I2C devices. All six Uno ADC inputs are available in this test.

| Terminal | S1 | S2 | S3 |
|---|---|---|---|
| OTA | A0 | A2 | A4 |
| OTB | A1 | A3 | A5 |
| Both GND | GND | GND | GND |
| Both VCC | 5 V | 5 V | 5 V |

Use Serial Monitor at 115200 baud. The test samples the six signals every 10 ms, discarding the first conversion after selecting each ADC input. Ordinary reports show only sliders that have moved by at least three ADC counts, approximately every 250 ms. Raw measurements are retained for statistics. Send `r` to reset observed ranges and `s` to display all readings, min/max endpoints and peak-to-peak spans.

Example output (illustrative, actual track directions may differ):

```text
S1 A=512 | B=508
S2 A=720 | B=715
S3 A=1000 | B=998
```

1. Move each slider through its entire travel with the other sliders stationary. Verify that only its own pair changes, and use `s` to record endpoint ranges.
2. Position all sliders at their mechanical midpoint. Send `s` to record each track's actual midpoint; check whether both tracks increase in the same or opposite directions and whether approximately equal physical movements give approximately equal changes.
3. Keep the sliders stationary. Send `r`, wait five seconds, and send `s`; the span now measures stationary variation. Repeat near the ends if needed.
4. Move two sliders simultaneously and verify independent values. Exercise fast and slow movement and check for abrupt jumps or dead zones.

Only one analog track per slider is needed for the planned DJ controls. Choose the most suitable track following physical testing and calibrate endpoints and midpoint per control during integration.

## Physical results

The owner's recorded bench test and Serial Monitor captures confirmed the following results for all six tracks.

| Slider | A midpoint | B midpoint | A stationary span | B stationary span | A/B endpoint range |
|---|---:|---:|---:|---:|---|
| S1 | 510 | 512 | 0 | 1 | 0–1023 |
| S2 | 512 | 510 | 0 | 1 | 0–1023 |
| S3 | 510 | 512 | 0 | 0 | 0–1023 |

Both tracks followed the same direction with closely matching readings. Simultaneous movement of S2 and S3 was visible in the recording, including movement in opposite directions. The three-slider functional bench test passed. One ADC input per slider is sufficient for the planned DJ controls; use OTA provisionally and repeat calibration following final assembly.
