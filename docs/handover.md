# PocketRave project handover

## Read this first

PocketRave is a DIY compact two-deck DJ controller for a university project using an Arduino Uno, Python and Mixxx. The final controller should be genuinely usable for mixing and have exactly two jog wheels, a compact enclosure and at least four distinct sensor types.

The component order has since arrived in full. The CD74HC4067 three-potentiometer, PCF8575 sixteen-input, TTP229 sixteen-pad multitouch, four KY-040 encoder, three HW-233 slider and dual OLED functional bench tests passed on physical hardware. The sole 25-pixel WS2812B strip test is deferred until reliable electrical contacts can be made. The immediate task is **DJ workflow education and preliminary controller design**. The owner wants to learn enough practical DJing to identify essential controls, then decide the physical layout and resource budget before implementing the unified firmware. Follow the [ordered validation sequence](roadmap.md), [confirmed inventory](../hardware/inventory.md), and [initial layout proposal](controller-layout.md).

Start by reading the updated inventory, roadmap and layout proposal. Teach the owner the basic two-deck mixing workflow in Mixxx, using concrete exercises, then develop a practical control allocation. Assess pin and expansion capacity and settle the architecture before changing main firmware or assigning permanent serial IDs. Read `AGENTS.md`, `README.md`, `docs/roadmap.md`, `docs/protocol.md`, `hardware/pinout.md` and active source files if the repository is accessible. The files in this local checkout contain newer work than the GitHub remote.

## Current environment

- Windows, Arduino IDE 2.3.11, Python 3.12.10, Mixxx 2.5.6 and loopMIDI.
- Local checkout: `PocketRave-dev`. GitHub: https://github.com/tudor-vezentan/PocketRave.
- The Arduino is now connected through a USB extension on **COM6**, at 115200 baud. COM3 was used previously and remains the bridge default.
- loopMIDI virtual port name is `PocketRave`; Mido sees `PocketRave 1`.
- Start the bridge from the repository root with `python software/bridge.py --port COM6`. Close Arduino Serial Monitor first. A different COM port can be passed via `--port`.
- U8g2 2.36.19 and Adafruit NeoPixel 1.16.0 are installed in Arduino's libraries.
- The repository is on `main`, with local changes and new sketches/mappings. They have not been committed or pushed. The remote repository alone does not contain the latest work.

## Validated functionality and source locations

### Existing DJ controls

- Four rotary potentiometers: Deck 1 volume, Deck 2 volume, crossfader and Deck 1 Quick Effect. The existing Quick Effect can be configured as a filter in Mixxx.
- One rotary encoder for Deck 1 scratching and its push button for Play/Pause.
- The existing implementation is in `firmware/main/main.ino`. Additional Deck 2 controls, synchronization, manual tempo, EQ, browsing and other essential DJ functions remain to be designed and implemented.

### IR gesture effects

Standalone firmware: `firmware/tests/ir_test/ir_test.ino`.

- IR proximity sensor OUT is on D8, active LOW. Hand approach sends `12,1`; withdrawal sends `12,0`. The bridge maps these to MIDI CC 12 values 127 and 0.
- A false permanent detection was resolved by adjusting the sensor's sensitivity potentiometer.
- The project owner confirmed Drop Freeze, Slip Roll and the original fixed-start Progressive Drop Freeze on physical hardware with Mixxx.
- **Preferred mode: Progressive Slip Roll**, with a default starting length of 1/2 beat and a configurable starting length selected in Mixxx. It halves the loop to 1/4 and then 1/8 beat; 1/8 is the musical minimum to avoid excessive buzzing.
- Each progression step lasts two loop repetitions or two beats, whichever is longer, using deck BPM. Releasing the hand resumes the deck's underlying playback position in Slip Roll; Drop Freeze releases the normal loop where it is. The selected initial loop size is restored after normal release.
- The latest configurable code and revised 1/8 limit were software-verified; the owner expressed a preference for the latest version. A complete final regression of all cases remains to be done during integration.
- Consider future physical Loop Halve/Double controls or an encoder for selecting the start size. No new pin or serial ID is assigned yet.

### Ultrasonic Air Echo

**Preferred validated sketch:** `firmware/tests/air_echo_final/air_echo_final.ino`.

- HC-SR04: TRIG D5, ECHO D6, supply 5 V and GND.
- Serial ID 7, transmitted intensity 0–90. Python maps this to MIDI CC 7, which controls Mixxx Effect Unit 1 Mix. Choose Echo in Effect Unit 1 and enable FX1 for the target deck.
- The final candidate is based on the recovered V6 behavior. A hand must enter 8–30 cm and produce five consecutive valid readings, sampled every 90 ms with a 5000 µs nonblocking echo timeout.
- Once activated, readings below 8 cm are clamped to maximum intensity, 30–35 cm allows a smooth fade toward zero, and four consecutive misses or readings beyond 35 cm release the gesture.
- The distance filter weights the previous reading by 0.7 and the new reading by 0.3. Intensity is averaged with its target, with a maximum of 90.
- The owner physically compared three versions and reported that this motion-tolerant final candidate works much better. Keep it as the baseline. Reevaluate the physical orientation and enclosure mounting during final testing; moving or angled hands can temporarily lose ultrasonic reflections.
- Plan a dedicated effect on/off control to prevent unwanted Echo engagement while mixing.
- Comparison sketches remain available: `firmware/tests/air_echo/air_echo.ino` (recovered V6 with an immediate 8–30 cm cutoff) and `firmware/tests/air_echo2/air_echo2.ino` (continuous inverse-distance response). They are alternatives for comparison.

### Ambient light, OLED and RGB

- A bare two-lead LDR and the existing OLED are physically validated. Use the LDR for automatic visual feedback brightness only. Audio filtering is already served by the Quick Effect potentiometer. A shadow gesture could otherwise be triggered accidentally by ambient lighting changes.
- OLED module: GME12864-51, PCB GM009605v4.3, 0.96-inch 128×64, fixed yellow/blue areas, SSD1315 controller with SSD1306-compatible U8g2 driver, detected I2C address `0x3C`.
- Temporary test wiring: LDR between 5 V and A0, 10 kΩ resistor from A0 to GND; OLED GND, VDD to 5 V, SCK to A5 (SCL), SDA to A4.
- Typical LDR readings were about 633–654 in room light and about 270 with a finger covering it. The LED close to the LDR raised readings to about 800 and 600 respectively. Place the LDR away from direct LED illumination in the final enclosure.
- Four-lead common-cathode RGB LED, also physically validated. With the tested orientation, shortest lead 1 = blue, lead 2 = green, longest lead 3 = GND, lead 4 = red. Temporary PWM wiring: red D9, green D10, blue D11, each through its own 220 Ω resistor.
- The test cycles colors every four seconds and varies intensity with the filtered LDR readings. The owner observed the LED dimming successfully. Limit the final RGB brightness to a comfortable level; the current LED was quite bright. The OLED contrast change is less noticeable and the owner is comfortable with a readable fixed OLED contrast.
- The diagnostic sketches are `firmware/tests/ldr_oled_probe/ldr_oled_probe.ino`, `firmware/tests/ldr_oled_brightness/ldr_oled_brightness.ino`, and `firmware/tests/ldr_oled_rgb/ldr_oled_rgb.ino`.
- Initial failure of both OLED and LDR was traced to split breadboard power rails and a poorly seated resistor. Bridge the separate halves of the positive rails together and the negative rails together, and verify component contact.

### Microphone and Beat Engine

- Previously physically validated adaptive clap detection, Tap BPM estimation with experimental missed-beat correction, and Arduino-to-Python Beat Engine integration.
- Sketches: `firmware/tests/mic_stable/mic_stable.ino` and `firmware/tests/mic_bpm/mic_bpm.ino`. Microphone analog output was on A4, digital output on D7; D7 is unused by the current microphone sketch.
- `software/beat_engine.py` generates kick, snare and hi-hat using pygame and NumPy. Its current house, techno and hip-hop patterns are similar; its clock is independent of Mixxx.
- Future replacement: Tap BPM starts a prominent kick-only rhythm; independently selectable rhythm layers from the 16 touch pads, shared timing grid, musical-boundary changes, independent playback and volume, improved sounds and optional Mixxx synchronization.
- Add a dedicated microphone activation switch and capacitive Tap BPM as an alternative. Prevent accidental triggers during normal DJ mixes.

## Current prototype pin assignments

| Uno pins | Existing or temporary function |
|---|---|
| A0–A3 | Four potentiometers in the basic sketch; A0 is temporarily used for LDR testing |
| A4 / SDA | Microphone analog output in its standalone test; OLED I2C data in the display test |
| A5 / SCL | OLED I2C clock |
| D0–D1 | USB serial transport |
| D2 / D3 / D4 | Encoder CLK / DT / push button |
| D5 / D6 | Air Echo TRIG / ECHO |
| D7 | Microphone digital output (currently unused by the clap sketch) |
| D8 | IR OUT |
| D9–D11 | Temporary RGB LED PWM test only |
| D12–D13 | Available |

During the lighting experiment the owner disconnected the potentiometer analog leads and the microphone analog lead from the Uno. Confirm actual connections before reconnecting or uploading another sketch. These assignments are prototype wiring; the final allocation remains undecided. The main sketch remains the original basic controller sketch.

## Serial and Mixxx compatibility

Serial is one line per message in the form `control,value`. Debug text is ignored by the bridge.

| ID | Meaning | Value |
|---|---|---|
| 1–4 | Deck 1 volume, Deck 2 volume, crossfader, Quick Effect | 0–127 |
| 5 | Deck 1 scratching encoder | -1 / 1 |
| 6 | Deck 1 Play/Pause button | 0 / 1 |
| 7 | Air Echo Mix | protocol 0–127; preferred firmware 0–90 |
| 8 | Beat Engine BPM | 40–240 |
| 9 | Beat Engine volume | 0–127 |
| 10 | Beat Engine style | 0–2 |
| 11 | Beat Engine playback | 0 / 1 |
| 12 | IR gesture | 0 / 1 |

The bridge is `software/bridge.py`. There are four Mixxx V7 presets in `mixxx/`: original Drop Freeze (PocketRave V7), Slip Roll, Progressive Drop Freeze and preferred Progressive Slip Roll. All use the same previously established MIDI controls; the progressive presets share `PocketRaveProgressiveFreeze.js`. The original scratch script is `PocketRaveV5.js`. Select the desired mapping using Mixxx Preferences > Controllers > PocketRave > Load Mapping, enable it, then Apply. Use Open User Mapping Folder to install updated XML and JavaScript files. MIDI Learn is unnecessary for already mapped controls.

## Inventory and expansion planning

Known hardware in use: Uno-style ATmega328P board (the IDE labels it Arduino UNO Mini), breadboards, four rotary potentiometers, one rotary encoder with push button, HC-SR04, microphone module, IR module, bare LDR, GME12864-51 OLED and common-cathode RGB LED.

Delivered components are listed in [the confirmed inventory](../hardware/inventory.md). The previous planned expansion included:

- CD74HC4067 16-channel analog multiplexer.
- PCF8575 16-bit I2C digital expander.
- TTP229 16-key capacitive touch module.
- Three 10 kΩ linear slide potentiometers.
- Four KY-040 encoders with push buttons and four rotary potentiometers in the confirmed inventory.
- 1.3-inch SH1106 128×64 OLED.
- One continuous WS2812B addressable RGB LED strip, 25 pixels (the owner corrected the earlier order description).
- SPDT slide switches, prototype PCBs and wiring.

An Uno has 6 analog inputs, 14 digital I/O pins and 2 KB SRAM. With I2C on A4/A5, four direct analog channels remain. A CD74HC4067 multiplexes 16 analog channels into one ADC input, using four selection lines. With one such device and one direct ADC reserved for microphone sampling, the two other ADC inputs remain available. A PCF8575 adds 16 digital I/O on the existing I2C bus, suitable for buttons and switches. Keep fast jog-wheel signals on the Uno where possible. Verify TTP229 module interface; its touch channels are distinct from Uno GPIO count.

Both OLEDs are confirmed at 0x3C. The new OLED works correctly with the SH1106 driver; the old SSD1315 uses the SSD1306-compatible driver. Separate hardware and software I2C buses on Uno successfully drove both displays, but updating ten characters took 9.3 ms on hardware I2C versus 94.9 ms on software I2C. The text-mode sketch used 812 bytes static SRAM. An ESP32 ESP-WROOM-32 DevKit1 is available and is a promising final-controller candidate due to memory and peripheral resources, although its 3.3 V signal levels and analog behavior require verification against the existing modules. An I2C multiplexer is another option if keeping one hardware bus. Verify I2C bus timing, RAM, total current draw and jog responsiveness in combined operation. The WS2812B strip will need a suitable power budget and a shared ground.

## Exact next planning task

First give the owner a practical beginner tutorial with exercises in Mixxx: load two tracks, set and compare tempo, beatmatch, use headphone cue, adjust gain/volume and EQ, crossfade, and learn basic transitions. Explain exactly where each setting is located and relate each exercise to which physical controls deserve dedicated space. Then review the [initial layout proposal](controller-layout.md), design the complete control allocation and estimate the required resources with the owner before integration. Begin with a table with columns for physical control, quantity, function, input/output type, deck, priority and provisional status. Reserve permanent pin and expansion channel assignments until the platform and control functions are confirmed.

Essential DJ functions to account for:

- Exactly two independent jog wheels with scratching and beat alignment.
- Two dedicated Play/Pause controls and two dedicated Beat Sync buttons.
- Independent manual tempo controls and Key Lock. Consider soft takeover after Beat Sync.
- Headphone Cue and track preview.
- Two independent deck volumes, six EQ knobs (low/mid/high for both decks), crossfader.
- Track browsing and loading, plus hot cues and loop controls if the layout allows.
- Three incoming sliders are provisionally Deck 1 tempo, Deck 2 tempo and crossfader.

Then account for the experimental and feedback controls:

- IR Progressive Slip Roll and its configurable starting size.
- Air Echo with explicit enable/disable.
- Dedicated Beat Engine microphone activation, capacitive Tap BPM, beat playback, volume and independent musical layers.
- LDR for RGB brightness, readable OLED information and functional RGB status/beat feedback.
- Decide which display information should be shown and whether both OLEDs improve usability enough to justify space and resource cost.

Count the analog controls including EQ knobs, sliders and sensors; count buttons, encoder signals and push buttons, I2C addresses, LED data/power requirements and RAM. Compare against the actual inventory and choose an architecture that is realistically responsive. Do not assign everything just because spare channels exist. Consider shared Shift/mode controls only when they remain intuitive. Confirm the layout and priority decisions with the owner before writing integrated firmware.

After planning, finish deferred LED and combined hardware tests, implement essential DJ controls incrementally, then build the modular Beat Engine, unify firmware, perform real mixing and reliability tests, finalize wiring/power/enclosure and complete the GitHub documentation and demonstration video. Full roadmap is in `docs/roadmap.md`.

## Working agreement

- Speak to the owner in Romanian, concisely and step by step. Give exact Mixxx menu paths and explicit physical wiring/test instructions.
- Keep code and repository documentation in English. Verify technical assumptions with official documentation.
- Preserve validated experiments, serial IDs and Mixxx mappings. Work directly with repository files when accessible, and explain proposed functional changes beforehand.
- The owner carries out physical hardware tests. Distinguish those results from software checks or compiled sketches.
- Keep firmware responsive, especially during scratching; avoid blocking sensor operations and unnecessary architecture changes.
- Keep credentials, personal recordings and music out of the public repository.
- Do not commit or push without the owner's confirmation.
- **Current stopping point:** CD74HC4067 bench test validated on three channels ([results](../firmware/tests/cd74hc4067_test/README.md#physical-results)). The [PCF8575 input test](../firmware/tests/pcf8575_test/README.md#physical-results) passed on all sixteen terminals. The [TTP229 test](../firmware/tests/ttp229_test/README.md#physical-results) passed for all sixteen keys and simultaneous touches through 1 mm plastic; quantitative latency remains pending. The [four KY-040 encoder test](../firmware/tests/ky040_test/README.md#physical-results) passed functional testing; jog-wheel mechanical feel and scratching remain to be evaluated. The [three HW-233 slider test](../firmware/tests/slider_test/README.md#physical-results) passed on both tracks of all sliders. The [1.3-inch OLED probe](../firmware/tests/oled_probe/README.md#physical-results) validated SH1106 compatibility at 0x3C; the [dual display test](../firmware/tests/dual_oled_test/README.md#physical-results) demonstrated both displays simultaneously, with 812 bytes static SRAM and 9.3 ms versus 94.9 ms counter write times. The 25-pixel WS2812B strip test is deferred until secure connections are available. The owner requested preliminary [controller layout planning](controller-layout.md). Combined testing and final pin/platform decisions remain pending.
