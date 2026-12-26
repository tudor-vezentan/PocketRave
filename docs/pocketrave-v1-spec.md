# PocketRave V1 — team specification (2026-12-27)

Status: agreed functional scope, proposed mechanical layout, not an integrated or production-ready unit. Prior Uno tests are retained; ESP32 migration and combined testing have not yet been performed. This specification supersedes older provisional layout proposals, not the existing firmware or protocol.

## Goal
Build a compact, two-deck DJ MIDI controller for Mixxx with physical controls for simultaneous mixing and a small set of distinctive gesture effects. The laptop plays music and handles audio. The course allows ESP32 and requires four sensors or actuators. No microphone/Beat Engine, no second OLED, no onboard speaker, no buzzer and no four-deck extension in V1.

## Control map

| Quantity | Control | Function |
|---:|---|---|
| 6 | rotary pots | HIGH/MID/LOW EQ per deck |
| 2 | rotary pots | deck filters |
| 2 | rotary pots | separate deck volume |
| 1 | rotary pot | master volume |
| 1 | rotary pot | selected FX intensity |
| 2 | linear sliders | independent deck tempos; soft takeover after Sync |
| 1 | horizontal slider | crossfader |
| 2 | AS5600 jogs | angular movement, seek on pause and beat nudge during playback; scratch behavior needs separate mode/control and testing |
| 2 | push buttons | Play/Pause per deck |
| 2 | push buttons | CUE per deck (transport cue, not headphone monitoring) |
| 2 | push buttons | Beat Sync per deck |
| 2 | push buttons | PFL / headphone cue per deck |
| 1 | KY-040 encoder | rotate to select effect (Echo, Flanger, Filter, Reverb, Bitcrusher etc. depending on Mixxx); short press FX enable, long press target A/B |
| 4 | slide switches | Air Echo enable, IR Slip Roll enable, LDR automatic/fixed brightness, pad mode Hot Cues/Loops |
| 16 | TTP229 capacitive pads | 8 Hot Cues per deck, or 8 loop controls per deck (1/2, 1, 2, 4, 8, 16 beats, halve/double; use same length pad to toggle off, verify mapping) |
| 1 | OLED 1.3 | effect/target, pad mode, useful status |
| 25 | WS2812B | status and beat lighting, LDR-adjusted brightness, proposed 8/9/8 sections |

Key Lock, track browsing/loading, Record, Quantize, headphone volume/mix and balance remain accessible in Mixxx on laptop. Audio monitoring requires independent master/headphones outputs (e.g. laptop and USB audio adapter; a splitter alone does not provide independent signals).

## Sensors and actuators
HC-SR04: Air Echo, distance-dependent echo with deliberate entry range; IR: Progressive Slip Roll, shortening repeat while hand present, resumes underlying play position on release; LDR: ambient RGB brightness with manual fixed brightness option; TTP229: 16 capacitive electrodes; two AS5600: magnetic angular measurement; WS2812B RGB lighting and OLED output. Confirm course classification with instructor if required. Preserve sensor test implementations; integration is pending.

## Electronic architecture
ESP32-WROOM-32 DevKit V1, 30 pins, removable from two 15-position female headers; owner measured row spacing 26 mm, verify before PCB layout (do not force into perfboard). USB serial to Python bridge -> loopMIDI -> Mixxx; existing control IDs remain stable. Two hardware I2C buses, one AS5600 (0x36) each; OLED and PCF8575 may share one bus. No extra I2C mux required in candidate design. PCF8575: 8 buttons + 4 switches + FX encoder push = 13/16 used. CD74HC4067: 12 pots + 3 sliders = 15/16; LDR direct ADC. Optional second 4067 shares select lines but has separate signal to second ADC, so up to 32 channels without replacing tested module. No permanent GPIO allocation until combined test. TTP229 uses two GPIO serial signals (not assumed I2C); HC-SR04 two GPIO, IR one, KY encoder rotation two, strip one data GPIO.
All analog inputs/mux and I2C pull-ups must be compatible with 3.3 V. 5 V sensor signals require level adaptation; TXS0108E is optional general-purpose logic translator (not an analog translator or preferred long-wire LED driver). 74AHCT125/74HCT125 preferred for 5 V WS2812B data. Strip powered from verified 5 V supply, not the ESP32 3.3 V pin, with common ground and no backfeed to laptop USB; add 1000 µF 10 V capacitor and suitable series data resistor, verify low-voltage supply and current. Owner's charger is marked 5 V 2.5 A / 9 V 2 A / 12 V 1.5 A, use only verified 5 V mode. Test actual current and brightness limits. No mains wiring.

## Inventory and purchasing

| Item | Required | Owned | Buy / status |
|---|---:|---:|---|
| Rotary linear pots | 12 | 4 | 8 minimum; 12 identical WH148 5k with threaded 6 mm shaft recommended, keep original 4 spares if so |
| Sliders 10k | 3 | 3 | none |
| AS5600 + diametric magnet | 2 | 0 | 2 |
| KY-040 | 1 | 4 | 3 spare |
| Push buttons | 8 | 6 | 2 |
| SPDT switches | 4 | 4 | none |
| TTP229, OLED 1.3, LDR, IR, HC-SR04, CD74HC4067, PCF8575 | 1 each | 1 each | none |
| WS2812B | 25 pixels | 25 | none |
| ESP32 DevKitV1 | 1 | 1 | none |
| perfboard 90 x 70 | 2 | 2 | none |
| female headers 2.54 mm | 2 x 15 | not confirmed | 2 strips, or 2 x 40 cut to size |
| 1000 µF 10 V electrolytic | 1 | 0 | 1–2 |
| 74AHCT125 or 74HCT125 | 1 | 0 | 1 |
| USB audio adapter with stereo out | 1 if separate monitoring needed | not confirmed | optional |
| 625ZZ bearings | 4 proposed | 0 | defer until mechanism test |
| 5 mm shafts | 2 proposed | 0 | defer; printed shaft prototype, 2 mm steel shaft not compatible with 625ZZ |
| knob caps | 12 + FX encoder | verify | match exact shaft profile; WH148 6 mm, KY-040 measured ~5 mm |
| mechanical pad caps | 16 proposed | 0 | prototype ONE before buying full set; standard switch caps may not match |
| 2nd CD74HC4067, TXS0108E | optional reusable spares | 0 | optional, not dependencies |

## Mechanics
[Dimensioned draft SVG](panel-v1-draft.svg) — top view, mm, 400 x 210 mm proposed, sections 125/150/125 mm, all fit nominal 220 x 220 mm Ender 3 Pro bed. Exact coordinates for preliminary layout, not production cutout CAD. Existing dimensions in [mechanical measurements](../hardware/mechanical-measurements.md). At 100% print scale verify with ruler, preferably A3 or tiled sheets. New potentiometer bodies, actual connector clearance, screws, sensor apertures and AS5600 assembly still need fit test. Planned 80 mm printed jogs; shaft/bearing support independent of sensor PCB. TTP229 board 65 x 50 mm, pad pitch 14 mm. Try a thin labeled overlay first, then one moving conductive cap; spreading caps beyond electrode pitch requires a mechanism and crosstalk test. OLED visible area 30 x 15 mm; raised bezel hides soldered header with clearance. ESP32 on sockets, USB accessible and removable. LED proposed 8/9/8 sections with 12 mm pitch; confirm cut lines and orientation, chain DOUT to DIN. Cut only marked copper lines with power disconnected; use a diffuser and keep LDR away from direct LED light.
CAD: Fusion education (eligible students) or FreeCAD; Cura for slicing with Ender 3 Pro profile. PLA test fit before full enclosure. Use a removable bottom, modular joinery, cable clearance and safe mounting.

## Next stages (no firmware changes yet)
1. Finish ESP32 board package installation; USB serial smoke test, confirm pinout. 
2. Procure remaining parts; migrate individually as needed with 3.3 V checks, retain Uno baseline. Test two AS5600 on separate buses, encoder latency, LED strip and one TTP pad cap.
3. Produce 1:1 paper mockup from draft; test ergonomics and refine actual mounting cutouts. 
4. Combined hardware bench and pin/protocol tests. Integrate firmware, Mixxx XML/JS and bridge incrementally; preserve old verified mappings.
5. CAD model, print fit coupons, enclosure prototype, safe permanent wiring and assembly.
6. Mixxx mixing session, reliability test, final demonstration and documentation.
