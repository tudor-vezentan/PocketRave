# PocketRave

A compact DIY two-deck DJ controller for Mixxx. The original prototype uses Arduino Uno; the planned V1 controller uses ESP32, physical mixing controls and gesture effects.

## V1 team design — start here

- [Agreed functional scope, control map, parts and next steps](docs/pocketrave-v1-spec.md)
- [Dimensioned top-view panel draft](docs/panel-v1-draft.svg)
- [Owner-provided component measurements](hardware/mechanical-measurements.md)

V1 defers the microphone/Beat Engine. The historical Uno prototype described below is preserved; ESP32 integration and mechanical fit tests are pending.

## Current prototype

- Four analog potentiometers for deck volumes, crossfader and quick effect.
- Rotary encoder for scratching and a play/pause button.
- Ultrasonic Air Echo has been reconstructed and improved. The V6-based motion-tolerant candidate was successfully tested with physical hardware and Mixxx by the project owner.
- Adaptive microphone clap detection and Tap BPM, connected to a Python drum generator.
- Three experimental drum patterns: house, techno and hip-hop.
- Infrared proximity sensor and Deck 1 Drop Freeze successfully tested on physical hardware with Mixxx by the project owner.
- Deck 1 Slip Roll also successfully tested on physical hardware with Mixxx. Final IR effect selection is pending.
- Progressive Drop Freeze with a fixed 2-beat start and 1/4-beat minimum has been successfully tested on hardware. Configurable progression and Progressive Slip Roll are the next experiments.

The firmware is not yet unified. Individual sketches are tested independently.

## Architecture

Arduino Uno → USB serial (115200 baud) → Python bridge → virtual MIDI (loopMIDI) → Mixxx.
The Python bridge also controls a separate pygame-based beat engine.

## Repository layout

- `firmware/main/`: last saved basic controller sketch.
- `firmware/tests/`: microphone and IR experiments, plus an LDR and I2C display diagnostic sketch.
- `software/`: serial/MIDI bridge, beat engine and Python dependencies.
- `mixxx/`: V7 Drop Freeze and Slip Roll presets validated on hardware, plus the configurable progressive presets and their JavaScript files.
- `archive/`: previous mapping versions and bridge backup.
- `hardware/`: current wiring.
- `docs/`: protocol and development roadmap.

## Setup (Windows prototype)

1. Install Arduino IDE, Python 3.12, Mixxx and loopMIDI.
2. Keep or create the loopMIDI port named `PocketRave`. On this setup, Windows RtMidi appends the port index, so the bridge opens `PocketRave 1`. Run `python -c "import mido; print(mido.get_output_names())"` after installing the dependencies to check the exact name.
3. In Mixxx, go to Preferences > Controllers > Open User Mapping Folder. Copy the mapping files and JavaScript files from `mixxx/` into that folder. Reopen Preferences > Controllers, select the PocketRave virtual MIDI device, choose PocketRave V7 under Load Mapping, enable the device and click Apply.
4. Upload the desired Arduino sketch (each sketch is separate).
5. Close Arduino Serial Monitor before running the bridge.
6. From the repository root:

```cmd
python -m pip install -r software/requirements.txt
python software/bridge.py
```

The bridge defaults to COM3 and opens MIDI output PocketRave 1. Select the Arduino's current serial port without editing code, for example `python software/bridge.py --port COM6` when using the USB extension. To test the beat engine independently, run `python software/beat_engine.py`.

## Test Deck 1 Drop Freeze

The owner has successfully tested this feature on physical hardware with Mixxx. Use the following procedure to repeat the test after future changes.

1. Use Mixxx 2.4 or newer. If the V7 mapping is already installed, update it using the controller setup steps above.
2. Connect IR OUT to D8 and upload `firmware/tests/ir_test/ir_test.ino` to the Uno on its current serial port. In Serial Monitor at 115200 baud, verify `12,1` on approach and `12,0` on withdrawal. Close Serial Monitor and run the bridge with the matching `--port` option.
3. Play an analyzed track with a correct beat grid on Deck 1, with Slip off and no active loop. Bring a hand near the sensor shortly before the drop and hold for longer than it would normally take to reach the drop. Confirm that Mixxx repeats half a beat throughout the hold.
4. Remove the hand. Confirm that the loop turns off, the track continues from inside the loop, and the drop still plays. Repeat the gesture and confirm that Deck 2 is unaffected.
5. Try the gesture with a manual loop already active and confirm the loop stays active. Then start a Drop Freeze with no manual loop and stop the bridge with Ctrl+C while holding the gesture. Confirm that Deck 1 exits the loop.

## Test Deck 1 Slip Roll (experimental)

Slip Roll uses the same IR sketch, D8 wiring and Python bridge as Drop Freeze. Only the Mixxx mapping selection changes.

1. Copy the two experimental files, `PocketRave V7 Slip Roll.midi.xml` and `PocketRaveSlipRoll.js`, from `mixxx/` into the Mixxx user mapping folder. Keep the two original V7 files there as well.
2. With no hand in front of the sensor, go to Preferences > Controllers > PocketRave. Select **PocketRave V7 Slip Roll** under Load Mapping, enable the device and click Apply. Reopen Preferences if the new preset is missing.
3. Upload the standalone IR sketch if necessary, close Serial Monitor and run `python software/bridge.py`.
4. On Deck 1, play a track with a correct beat grid, Slip off and no active loop. Hold a hand over the sensor for several seconds. The half-beat loop should repeat and Slip should turn on.
5. Remove the hand. The deck should jump to the playback position it would have reached normally, and Slip should turn off. Compare with Drop Freeze using the original PocketRave V7 preset and the same part of the track.
6. Repeat the gesture and verify Deck 2 remains unaffected. Check that a pre-existing manual loop or active Slip mode is preserved. With Slip off and no loop, hold the gesture and stop the bridge with Ctrl+C; the roll should release.
7. Release the sensor before switching back to PocketRave V7 in the controller settings.

Slip Roll has been successfully tested on physical hardware with Mixxx by the project owner. Its final role and preferred loop length are still under evaluation.

## Test configurable progressive IR loops (experimental)

The same Arduino IR sketch and bridge drive both progressive presets. Progressive Slip Roll is the preferred IR mode based on the project owner's feedback. Both presets default to a 1/2-beat start when enabled on an inactive loop deck. Choose a different starting length using the loop-size selector on Deck 1 in Mixxx, with no active loop. The script halves the loop after two repetitions or after two beats, whichever is longer, and holds the musical minimum of 1/8 beat until release.

| Loop size | Time held at 120 BPM |
|---|---|
| 1/2 beat | 0–1 second |
| 1/4 beat | 1–2 seconds |
| 1/8 beat | 2 seconds until release |

1. Copy `PocketRaveProgressiveFreeze.js` and both `PocketRave V7 Progressive Drop Freeze.midi.xml` and `PocketRave V7 Progressive Slip Roll.midi.xml` from `mixxx/` into the Mixxx user mapping folder. The original `PocketRaveV5.js` must also be present. Replace the previous progressive script.
2. With the sensor clear, open Preferences > Controllers > PocketRave. Select **PocketRave V7 Progressive Drop Freeze** under Load Mapping, enable the device and click Apply.
3. Run `python software/bridge.py` with Serial Monitor closed. Load an analyzed track on Deck 1, turn Slip off, disable any active loop and turn Quantize on. In the deck's loop section, use the loop-size input box between the halve and double controls to select 2 beats.
4. Play a section before the drop. Hold the sensor until the loop reaches 1/8 beat and confirm it stays at that length. Remove the hand and confirm playback continues normally, with the original drop still ahead. The selected initial size should return to 2.
5. Select 4 beats in the same box and repeat. Verify that the progression starts at 4 and that the selector returns to 4 after release.
6. Release the sensor, then switch to **PocketRave V7 Progressive Slip Roll** in Preferences > Controllers > PocketRave. Check the default 1/2-beat start and hold until 1/8 beat. Slip should stay active throughout the reductions. On release the track should resume at its underlying playback position and Slip should turn off.
7. Test a short hold, early release and an already active manual loop. With a fresh progressive loop active, stop the bridge using Ctrl+C and confirm the loop exits.

The fixed-start Drop Freeze progression was validated by the project owner. The configurable version and Progressive Slip Roll are pending physical validation. Future physical loop-size buttons or an encoder can use the existing Mixxx loop halve and double controls; their assignments are provisional.

## LDR and OLED bench test

The LDR is planned exclusively for automatic display and RGB brightness. The existing potentiometer controls the Mixxx Quick Effect.

The standalone `firmware/tests/ldr_oled_probe/ldr_oled_probe.ino` sketch scans the I2C bus once and prints raw and smoothed LDR readings at 115200 baud. See the [temporary wiring](hardware/pinout.md). Record the readings with the sensor shaded, in normal room lighting and in brighter light.

The available 0.96-inch OLED is a GME12864-51 (GM009605v4.3 PCB), using the SSD1315 controller with fixed yellow/blue areas. The U8g2 SSD1306-compatible display driver is used for this test. After the probe confirms an I2C address of 0x3C or 0x3D, install **U8g2** by oliver in Arduino IDE's Tools > Manage Libraries, then upload `firmware/tests/ldr_oled_brightness/ldr_oled_brightness.ino`. The display should show the LDR reading and gradually adjust contrast. The initial calibration is provisional; record the actual sensor readings before tuning it.

The project owner confirmed the OLED and LDR work on physical hardware at address 0x3C. The separate `firmware/tests/ldr_oled_rgb/ldr_oled_rgb.ino` experiment adds an RGB LED on D9/D10/D11, cycles red, green and blue every four seconds, and applies the same smoothed light-based brightness to both indicators. RGB intensity changes were confirmed on physical hardware. Keep the final OLED readable at a comfortable fixed contrast if preferred. Place the LDR away from the LED output and tune the RGB intensity ceiling after mounting it.

## Test reconstructed Air Echo

1. For the standalone HC-SR04 experiment, connect VCC to 5 V, GND to GND, TRIG to D5 and ECHO to D6. These signal assignments are provisional; confirm the labels on the module.
2. Upload `firmware/tests/air_echo/air_echo.ino`. At 115200 baud in Serial Monitor, confirm the initial `7,0`. Keep the hand outside the 8–30 cm gesture zone, then briefly pass through it: the mix should stay at zero until five consecutive valid samples. Hold the palm at 20 cm, move slowly toward 8 cm, then withdraw it beyond 30 cm. The intensity should rise toward a maximum of 90 and return immediately to zero when a sample leaves the valid range. Diagnostic lines show raw distance, filtered distance, validation count, active status and mix.
3. Close Serial Monitor, start the Python bridge and choose a PocketRave V7 preset in Mixxx Preferences > Controllers > PocketRave.
4. On Mixxx Effect Unit 1, select Echo, enable the effect and route Deck 1 to FX1. With the track playing, the Mix knob should follow the hand's distance.

The reconstructed firmware restores the owner-recovered, previously hardware-tested Arduino V6 parameters using nonblocking measurements and the existing serial ID 7. The 8–30 cm gesture zone, five consecutive valid measurements, 90 ms sampling interval, 5000 µs echo timeout and 0–90 intensity limit are intended to prevent accidental effects. Physical validation of this reconstruction is pending.

The earlier continuous-distance experiment is preserved separately in `firmware/tests/air_echo2/air_echo2.ino` for direct comparison. It uses the same pins, baud rate and MIDI mapping, with a 6 cm full-mix point and low background mix for distant echoes. Upload one of the two sketches at a time and use the same Mixxx Effect Unit 1 settings when comparing them.

The preferred implementation is `firmware/tests/air_echo_final/air_echo_final.ino`, based on the V6 behavior. It retains the five-reading activation gate, 8–30 cm entry zone and maximum intensity of 90. Once active, closer positive readings saturate at the 8 cm target and readings of 30–35 cm smoothly approach zero. Four consecutive readings beyond 35 cm or missing echoes release the effect gradually to zero. The project owner confirmed significantly improved behavior in a physical Mixxx test. Both earlier comparison sketches are preserved. Recheck responsiveness during final integration and enclosure testing.

## Next milestones

- The [CD74HC4067 three-potentiometer](firmware/tests/cd74hc4067_test/README.md), [PCF8575 sixteen-input](firmware/tests/pcf8575_test/README.md), [TTP229 sixteen-pad multitouch](firmware/tests/ttp229_test/README.md), [four KY-040 encoders](firmware/tests/ky040_test/README.md), [three HW-233 sliders](firmware/tests/slider_test/README.md), and [dual OLED](firmware/tests/dual_oled_test/README.md) functional bench tests passed on physical hardware. The 25-pixel WS2812B strip test is deferred until secure connections are available. Preliminary [controller layout planning](docs/controller-layout.md) has started; combined hardware testing and final control allocation remain pending.
- Phase 1: Validate the preferred Progressive Slip Roll, test automatic LDR-driven display/RGB brightness and reconstruct Air Echo.
- Phase 2: Build essential two-deck DJ controls, including independent jog wheels, transport, tempo, EQ, cue and browsing.
- Phase 3: Develop the kick-first modular Beat Engine with independent capacitive-pad layers.
- Phase 4: Integrate the incoming hardware after confirming the inventory.
- Phase 5: Unify responsive firmware, serial communication, OLED and RGB feedback.
- Phase 6: Design and manufacture the compact two-jog-wheel controller and validate it in real mixing sessions.

See the [development roadmap](docs/roadmap.md) for phase details, provisional control assignments and development principles.

## License

MIT. See LICENSE.
