# PocketRave Development Roadmap

## Completed milestone

- Deck 1 IR Drop Freeze has been successfully tested on physical hardware with Mixxx by the project owner. Its half-beat normal loop activates on hand detection and releases on withdrawal.
- Preserve the tested standalone IR sketch, serial ID 12, Python bridge behavior and Mixxx V7 mapping as the working baseline.
- The validated V7 XML and JavaScript were recovered from the Mixxx user mapping folder and preserved byte-for-byte in the repository.
- Deck 1 Slip Roll has also been successfully tested on physical hardware with Mixxx by the project owner.
- The fixed-start Progressive Drop Freeze (2 to 1/4 beat) was successfully tested on physical hardware with Mixxx by the project owner.
- The standalone ambient-light and OLED test was successfully tested on physical hardware by the project owner. The GME12864-51 display responds at 0x3C and the LDR readings change with ambient light.
- LDR-controlled RGB LED intensity was successfully tested on physical hardware. Keep the LDR away from direct LED illumination and tune the brightness ceiling and ambient-light range after final mounting.
- The V6-based motion-tolerant Air Echo version was successfully tested on physical hardware with Mixxx. The project owner confirmed significantly improved behavior after the release tolerance adjustment.

## Phase 1 — Sensor experiments

- Final IR preference: Progressive Slip Roll with a configurable starting size, default 1/2 beat, and a musical minimum of 1/8 beat. Preserve the Drop Freeze alternatives. Verify the revised limits in a short hardware regression check.
- Retain LDR-based RGB brightness and keep the OLED at a readable fixed contrast if preferred. Keep audio filtering on the existing manual Quick Effect control.
- Preserve the validated V6-based Air Echo implementation with its 8–30 cm entry zone, five valid readings, 90 ms interval, 5000 µs timeout, 0–90 mix limit and four-reading release tolerance. Evaluate the final sensor position and orientation during enclosure integration. Preserve both tested alternatives and the planned effect on/off control.
- Evaluate each sensor's usefulness and select the sensors that deserve to remain in the final product.

## Hardware validation sequence

The component order is fully delivered. See the [confirmed inventory](../hardware/inventory.md). Run each experiment separately on a breadboard, document the owner's physical results, and wait for confirmation before advancing.

| Step | Experiment | Acceptance criteria | Status |
|---|---|---|---|
| 1 | CD74HC4067 | Three independent analog controls; stable values, endpoint calibration and scan speed | Validated on C0–C2 ([results](../firmware/tests/cd74hc4067_test/README.md#physical-results)); final midpoint calibration pending |
| 2 | PCF8575 | I2C detection, digital inputs, buttons, switches and debounce | Validated ([results](../firmware/tests/pcf8575_test/README.md#physical-results)) |
| 3 | TTP229 | All 16 keys, simultaneous touches, latency and operation through thin plastic | Functional test validated; quantitative latency pending ([results](../firmware/tests/ttp229_test/README.md#physical-results)) |
| 4 | Four KY-040 encoders | Direction, speed, push buttons and simultaneous reads; direct Uno reads for jog wheels prioritized | Functional test validated ([results](../firmware/tests/ky040_test/README.md#physical-results)); jog-wheel feel pending |
| 5 | Three linear sliders | Precision, endpoint calibration, center and fluctuations | Validated ([results](../firmware/tests/slider_test/README.md#physical-results)) |
| 6 | New 1.3-inch OLED | Controller identification, I2C address, coexistence with old OLED and SRAM usage | Validated ([probe](../firmware/tests/oled_probe/README.md#physical-results), [dual display results](../firmware/tests/dual_oled_test/README.md#physical-results)); integration timing pending |
| 7 | WS2812B strip (25 LEDs) | Per-pixel control, animations, LDR brightness and power budget | Deferred until secure strip connections are available ([test notes](../firmware/tests/ws2812b_test/README.md)) |
| 8 | Combined hardware | Simultaneous module operation, latency and controller resource budget | Pending |
| 9 | Final architecture | Final control functions, pin assignments and protocol | Preliminary layout planning started ([draft](controller-layout.md)); final assignments pending |
| 10 | Mixxx integration | Progressive integration, real mixing tests and enclosure design | Pending |

## Phase 2 — Essential DJ functionality

- Begin preliminary control allocation and enclosure layout while the LED test is deferred. The owner has deferred firmware integration until this architecture is agreed. See the [project handover](handover.md) and [layout draft](controller-layout.md).
- Two independent jog wheels with scratching and beat alignment.
- Use the validated KY-040 encoders provisionally for jog wheels. Evaluate physical feel, detents and scratching resolution in Mixxx before final mechanical design; consider a detent-free optical or magnetic encoder if finer rotation is needed.
- Two dedicated Play/Pause controls.
- Two dedicated Beat Sync buttons, one for each deck.
- Two independent manual tempo controls.
- Key Lock.
- Headphone Cue and track preview.
- Independent deck volumes.
- Low, mid and high frequency EQ controls for both decks.
- Crossfader.
- Track browsing and loading controls.
- Hot cues and loop controls, depending on available hardware. Evaluate physical loop-size selection via halve/double buttons or an encoder for the progressive IR modes.

Provisional allocation of the three incoming slide potentiometers:

| Slider | Proposed function |
|---|---|
| 1 | Deck 1 tempo |
| 2 | Deck 2 tempo |
| 3 | Crossfader |

Evaluate soft takeover for the physical tempo controls after automatic synchronization to avoid sudden tempo changes when a slider is moved.

## Phase 3 — Modular Beat Engine

- Replace the current style-based percussion with a modular sequencer.
- Clap-based Tap BPM starts a prominent kick-only rhythm.
- Activate additional percussion and musical layers independently through the 16 capacitive pads.
- Evaluate an insulating labeled overlay and adequate touch separation to reduce accidental adjacent pad activation.
- Keep all layers on a shared timing grid and align changes to musical boundaries.
- Retain independent playback and volume controls.
- Add a dedicated microphone activation switch and refine detection reliability.
- Provide capacitive Tap BPM as an alternative.
- Improve percussion sound quality.
- Investigate synchronization between the Beat Engine and Mixxx. The prototype currently uses its own clock.

## Phase 4 — Hardware expansion and integration

Validate the delivered modules in the prescribed hardware test order before assigning pins or final control functions for:

- CD74HC4067 analog multiplexer.
- PCF8575 digital expander.
- TTP229 capacitive touch module.
- Additional rotary encoders and potentiometers.
- SH1106 OLED.
- WS2812B RGB LEDs.
- Physical switches.

## Phase 5 — Unified firmware

- Integrate all validated components.
- Eliminate blocking operations that affect responsiveness, particularly scratching.
- Resolve I2C and pin conflicts, including the microphone currently using A4.
- Ensure reliable serial communication and preserve existing control IDs.
- Add meaningful OLED information and RGB feedback.
- Verify that all controls work simultaneously on physical hardware.

## Phase 6 — Final product

- Design a compact, intuitive controller layout with exactly two jog wheels.
- Design and manufacture the enclosure.
- Finalize wiring and power distribution.
- Perform real mixing sessions and reliability tests.
- Remove redundant or impractical features.
- Complete the GitHub documentation and demonstration video.

## Development principles

- Prioritize usability over the number of features. Essential DJ controls take priority over experimental effects.
- Avoid overcrowding the enclosure.
- Maintain at least four distinct sensor types as required by the university project.
- Treat all proposed control and pin assignments as provisional until the hardware arrives and the delivered inventory is confirmed.
- Implement and test one feature at a time, keeping hardware experiments separate until validated.
- Use independent sketches under `firmware/tests/`; preserve the main sketch until architecture and integration are approved. Wait for the owner's confirmation between hardware experiments.
- Verify module documentation, voltage and pin labels. Provide pin-by-pin wiring, required disconnections and expected Serial Monitor output.
- Provide explicit, step-by-step physical testing instructions in Romanian, including exact Mixxx menu paths, control names and settings.
- Keep source code and repository documentation in English.
- Record physical validation only after the project owner confirms the test result.
- Preserve the working implementation and wait for confirmation before committing or pushing changes.
