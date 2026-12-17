# Serial protocol

115200 baud; one line per message: control,value.

| ID | Meaning | Value | Status |
|---|---|---|---|
| 1–4 | Pots | 0–127 | Implemented |
| 5 | Encoder | -1 / 1 | Implemented |
| 6 | Deck play button | 0 / 1 | Implemented |
| 7 | Air Echo | 0–127 | Bridge/mapping ready; firmware missing |
| 8 | Beat BPM | 40–240 | Implemented in microphone test |
| 9 | Beat volume | 0–127 | Bridge ready |
| 10 | Beat style | 0–2 | Bridge ready |
| 11 | Beat playback | 0 / 1 | Bridge ready |
| 12 | IR gesture | 0 / 1 | Reserved, not integrated |

Debug text is ignored by the bridge. BPM messages currently start percussion automatically; the future version should gate Tap BPM with a dedicated switch.
