# PocketRave preliminary controller layout

This is a proposal for a physical layout using the delivered inventory. The owner can revise the controls and arrangement before mechanical design, pin allocation and firmware integration. All six earlier module experiments passed functional tests; the 25-pixel WS2812B strip and combined hardware remain pending.

## Proposed top view (not to scale)

```text
┌─────────────────────────────────────────────────────────────────┐
│             [ OLED 1.3: DJ status ] [ OLED .96: Beat Engine ]    │
│ [IR] [Air Echo]       [Mic] [LDR, away from LEDs]                │
│                                                                 │
│ TEMPO 1   DECK 1       VOLUME 1   VOLUME 2      DECK 2   TEMPO 2│
│   │        ┌─────┐     FILTER 1   FILTER 2      ┌─────┐     │    │
│   │        │ JOG │                              │ JOG │     │    │
│   │        │  1  │     BROWSE     EQ/MODE       │  2  │     │    │
│   │        └─────┘                              └─────┘     │    │
│         PLAY SYNC CUE    ┌─────────────┐    CUE SYNC PLAY        │
│                          │  16 PADS    │                         │
│                          │  4 × 4      │                         │
│                          └─────────────┘                         │
│              [4 switches]    CROSSFADE ─────                    │
└─────────────────────────────────────────────────────────────────┘
```

## First control allocation

| Hardware | Count used | Proposed assignment |
|---|---:|---|
| Jog encoders | 2 | Deck 1 and Deck 2 scratching and beat alignment |
| Extra encoders | 2 | Browse tracks (press to load selected deck); EQ adjustment (press to cycle low/mid/high) |
| Linear sliders | 3 | Deck 1 tempo, Deck 2 tempo, crossfader |
| Rotary pots | 4 | Independent deck volumes and Quick Effect filters |
| Physical buttons | 6 | Play/Pause, Beat Sync and headphone Cue per deck |
| SPDT switches | 4 | IR enable, Air Echo enable, microphone enable, selected deck for browsing/EQ |
| Capacitive pads | 16 | Independently activated Beat Engine layers |
| OLED 1.3 inch | 1 | Selected deck, tempo, EQ band/value, effect status |
| OLED 0.96 inch | 1 | Beat Engine BPM, active layers and synchronization status |
| WS2812B strip | 25 pixels | Optional segmented deck/beat/status lighting; position after power and contact test |

The two jog encoder push buttons are available for additional functions such as deck-specific scratch mode or cue actions after Mixxx testing. This allocation covers six per-deck EQ parameters through a selected deck and band. Dedicated EQ knobs, key lock, performance hot cues, and physical loop-size selection remain open allocation decisions. Use soft takeover for tempo sliders after synchronization and for any physical controls whose software values can change independently. Headphone cue requires a suitable Mixxx audio output configuration.

## Controller architecture and mechanical decisions

- ESP32 is a candidate for the final controller due to its larger SRAM and hardware peripherals. Evaluate module voltage compatibility and signal levels, pin availability, and analog input behavior before choosing it. Keep the existing Uno tests as baseline references.
- Measure the actual slider length, control bodies, OLED boards, pad board, perfboards and desired jog diameter before designing the enclosure. Confirm spacing for hand access and the four sensor positions. Leave room for wiring beneath the surface and for the selected controller.
- Do not assign permanent pins until the control allocation and controller choice are agreed. Perform a combined hardware bench test and complete the WS2812B test before final assembly. Consider an insulating pad overlay to reduce accidental neighboring touches. Keep LDR out of direct LED light and provide unobstructed sensing zones for IR and ultrasonic.
