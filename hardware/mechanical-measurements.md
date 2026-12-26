# PocketRave V1 — mechanical survey and design inputs

Owner-provided measurements, recorded 2026-12-26. All values below are converted to millimetres. They are preliminary hand measurements, not verified CAD dimensions or machining tolerances. L = length, W = width, H = height. Preserve orientation as originally measured. Do not generate final cutouts before resolving the flagged items.

## Confirmed project constraints and selected scope

- Course permits ESP32 (Arduino Uno is not mandatory) and requires at least four sensors or actuators. Owner wants the microcontroller to be removable and reusable. ESP32-WROOM-32 DevKit1 is the preferred platform; electrical integration and pin assignment are pending.
- Two deck controller: 12 rotary analog pots (6 EQ, 2 filters, 2 deck volumes, Main Volume, FX intensity), 3 linear sliders (two tempos, crossfader), 2 magnetic jog sensors (AS5600 candidate), 1 KY-040 for FX selection with push function, 8 dedicated buttons (Play, Cue, Sync, PFL per deck), 4 switches, TTP229 16 pads (Hot Cues / Loops), 1.3-inch OLED, HC-SR04 Air Echo, IR Progressive Slip Roll, LDR automatic LED brightness, addressable LED strip. Microphone/Beat Engine and second OLED are deferred.
- Switch allocation to be finalized: owner prefers switches for Echo, IR and LDR plus pad mode; FX target selection can use a spare encoder push or another software control. LDR OFF should mean fixed brightness, not lights off. Existing KY-040 push switches are available.
- Creality Ender-3 Pro nominal build volume: 220 x 220 x 250 mm. A controller larger than its bed must be designed in printable sections. The earlier approximately 350 x 210 mm panel and 80 mm jogs are concept targets only.
- ESP32 has two hardware I2C controllers; consider one AS5600 per bus, with PCF8575 and OLED on one of them, after testing. No I2C multiplexer required in this candidate architecture. All signal voltage compatibility, power budget, latency and GPIO allocation need verification before permanent wiring.

## Owner measurements

| Component | Mounting feature / centre spacing (mm) | Overall envelope (mm) | User-facing feature / requirements (mm) |
|---|---|---|---|
| Linear slider | 85 L x 15 W (verify which holes form pattern) | 90.5 L x 21.5 W x 32 H | 75 L x 10 W x 20 H above panel per owner; verify actual slot, travel, lever and cap geometry |
| Rotary potentiometer | Three pins, no mechanical mounting holes reported | 21 L x 16 W x 23.5 H; L measured to beginning of pin | Shaft approx. dia. 5; cap/top about 15 above board; actual shaft profile and height relative to top panel TBD |
| TTP229 | Two holes, 44 mm centre distance across width | 65 L x 50 W; pins extend 11 on touch-pad side | 16 pad overlays undecided. Measure exact pad pitch, electrode centres and edge offsets, hole diameters/offsets and connector footprint |
| Prototyping PCB (x2) | 84 x 65 centre spacing | 90 x 70 x 1.5 | underside solder and mounting clearance required |
| HC-SR04 | 42.5 x 18 centre spacing | 45 x 23 x 21 | transducers face surface, 12 H excluding pins and PCB per owner; measure individual transducer diameters/centre spacing |
| LDR | Leads only | head 4 x 5; 35.5 including leads | head thickness approx. 1; place near surface away from LED illumination |
| SPDT switch | 3 pins | 13 x 9 x 3 | lever only visible, owner wrote 0.4 mm (verify whether 4 mm and whether height or width) |
| KY-040 rotary encoder | two holes longitudinally, owner reported 1.4 mm (verify likely 14 mm) | 31 x 19 x 29 | shaft approx. dia. 5 x 9 H; cap required, preserve push travel |
| Push button with cap | 4 pins | maximum 13 x 12 x 10 | cap dia. 10; body approx. 5 below top panel per owner; measure travel and cap clearance |
| IR proximity module | 3 pins | 45 x 15, max thickness 8; L 40 excluding pins; 31 from board end to bottom of emitters per owner (orientation to verify) | proposed 12 x 6 rectangular opening for emitters/receiver; ensure unobstructed optical path |
| OLED 1.3 inch | 4 holes, 31 x 29 centre spacing | 36 x 34 x 11.5 | owner estimates display/glass 29 x 34, protrudes about 1 above PCB; four soldered pins on display side approx. 10 x 4, located approx. 2 above screen, same protrusion as screen. Confirm visible active window, glass extent, header/plug clearance and orientation. Recess connector under bezel rather than relying on an extremely thin wall. |
| WS2812B strip | adhesive; cut only at marked copper pads | width 10; total length TBD | individual LED 5 x 5; measured cut-line pitch 12 (verify across several LEDs before drawing); measure total length and exact count |
| ESP32 DevKit1 | TBD | TBD | measure exact board, pin-row spacing, USB connector position, height when socketed, and header count (DevKit clones vary) |
| AS5600 module and jog mechanism | TBD | TBD | proposed 80 mm disc; magnet/shaft/bearing arrangement and module footprint after purchasing and testing |

## Design workflow

1. Confirm real component models and electrical interfaces; acquire missing parts, test ESP32 at 3.3 V logic and both magnetic encoders together. Validate 5 V sensor signal adaptation and LED power/data adaptation.
2. Record remaining mechanical dimensions: mounting hole diameters and edge offsets, actual slider travel/cutout, OLED visible screen and connector clearance, TTP pad pitch, shaft profiles, actual ESP32 module and AS5600 board dimensions. Measure knob caps. Verify the two ambiguous measurements above.
3. Prototype a 1:1 paper panel and small print-fit samples for knobs / caps / sensor openings / bearing holder before the case. TTP229 cap concepts are unverified: start with labelled thin insulating overlay; test one passive conductive-cap or moving-electrode prototype without adhesive or pressure on PCB before considering replication.
4. Mechanical design in CAD (Fusion/FreeCAD or parametric equivalent). Two or more printable enclosure sections, serviceable bottom, removable ESP32 on female sockets with USB opening, independent board mounting, no permanent pin assignment yet. Keep cable clearance and sensor field of view.
5. Perform combined bench tests and confirm usable controller layout before permanent assembly. No main sketch or existing mappings modified by this survey.
