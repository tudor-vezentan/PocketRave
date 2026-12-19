# Serial protocol

115200 baud; one line per message: control,value. COM3 is the bridge default; use `--port COM6` (or the current Arduino port) to override it.

| ID | Meaning | Value | Status |
|---|---|---|---|
| 1–4 | Pots | 0–127 | Implemented |
| 5 | Encoder | -1 / 1 | Implemented |
| 6 | Deck play button | 0 / 1 | Implemented |
| 7 | Air Echo | 0–127 (preferred sketch outputs 0–90) | V6-based motion-tolerant sketch validated on physical hardware with Mixxx |
| 8 | Beat BPM | 40–240 | Implemented in microphone test |
| 9 | Beat volume | 0–127 | Bridge ready |
| 10 | Beat style | 0–2 | Bridge ready |
| 11 | Beat playback | 0 / 1 | Bridge ready |
| 12 | IR gesture | 0 = hand absent, 1 = hand present | Drop Freeze validated on physical hardware with Mixxx by the project owner |

Debug text is ignored by the bridge. BPM messages currently start percussion automatically; the future version should gate Tap BPM with a dedicated switch.

The standalone Air Echo sketch restores the Arduino V6 parameters recovered by the project owner. It samples every 90 ms using a nonblocking 5000 µs echo timeout. Only distances of 80–300 mm count as valid. Five consecutive valid samples activate the effect; an invalid sample resets the count and immediately sends zero if the mix was nonzero. The distance filter is `0.7 * filteredDistance + 0.3 * distance`, seeded with the first valid reading of each gesture. The filtered 80–300 mm range maps linearly to intensity 90–0, clamped to 0–90. Intensity is smoothed by averaging the previous intensity with its target and rounded for serial transmission. Changed values are sent through ID 7 at 115200 baud. Diagnostic lines are ignored by the bridge. Existing MIDI CC 7 controls Mixxx Effect Unit 1 mix; a dedicated on/off control remains planned.

The preferred `air_echo_final` implementation retains the V6 activation and mapping parameters. During an active gesture, positive readings below 80 mm are clamped at 80 mm for full intensity, and readings from 300–350 mm are clamped to 300 mm for a gradual decrease to zero. Four consecutive readings beyond 350 mm or missing echoes deactivate the gesture and fade the intensity toward zero with the existing averaging filter. Before activation, only five consecutive readings within 80–300 mm can enable the effect. The project owner validated its improved behavior on physical hardware with Mixxx.

The IR sketch sends the initial stable state and subsequent changes on D8 after 10 ms of stability. The bridge sends MIDI channel 1 CC 12 with value 127 on detection and 0 on release. If it exits while the gesture is held, it sends a release before closing MIDI.

Mixxx V7 routes CC 12 to Deck 1. On detection, the mapping pulses `beatloop_0.5_activate` if the deck is playing, Slip is off, and no loop is already active. On release, it writes 0 to `loop_enabled` while the Drop Freeze loop is still active with the same boundaries. Loop exit requires Mixxx 2.4 or newer. See the [Mixxx controls reference](https://manual.mixxx.org/2.5/en/chapters/appendix/mixxx_controls.html).

Drop Freeze is the validated IR baseline. The experimental `PocketRave V7 Slip Roll` mapping uses the same MIDI CC 12 and Deck 1. Its script sets `beatlooproll_0.5_activate` to 1 on detection and 0 on withdrawal or mapping shutdown. This allows Mixxx to resume the underlying playback position after the roll. Start with a playing deck, Slip off and no active loop. Select the original V7 preset to return to Drop Freeze. No new serial ID or physical mode-selector assignment is required for this experiment. Slip Roll has also been validated on physical hardware with Mixxx by the project owner.

The original fixed 2-beat Progressive Drop Freeze was physically validated by the project owner. The configurable **Progressive Drop Freeze** and **Progressive Slip Roll** presets use Deck 1 and CC 12. They default to a 1/2-beat start and read the initial `beatloop_size` selected in Mixxx (standard power-of-two loop sizes from 1/8 to 512 beats). The loop is resized by successive halves down to a musical minimum of 1/8 beat; smaller selected sizes start at 1/8. Each interval lasts at least two beats or two current loop repetitions, whichever is longer, calculated from rate-adjusted `bpm` using nonblocking one-shot timers. Drop Freeze uses `beatloop_X_activate` and `loop_enabled`; Slip Roll holds the initial `beatlooproll_X_activate` control through the entire progression and releases that same control on withdrawal. Both cancel timers on release or mapping shutdown and restore the starting selector when the gesture ends normally. Progressive Slip Roll is the preferred IR effect following the owner's feedback. The revised limits are pending physical validation.

A future physical control can map to `loop_halve` and `loop_double` to select the starting loop length. Keep its serial ID, pin assignment and behavior provisional until the hardware layout is confirmed.
