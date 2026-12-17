# PocketRave

A compact DIY DJ controller built around Arduino Uno, Python and Mixxx. The project explores physical mixing controls, gesture-controlled effects and clap-based tempo detection.

## Current prototype

- Four analog potentiometers for deck volumes, crossfader and quick effect.
- Rotary encoder for scratching and a play/pause button.
- Ultrasonic Air Echo mapped to the Mixxx effect mix (tested separately; firmware source currently missing).
- Adaptive microphone clap detection and Tap BPM, connected to a Python drum generator.
- Three experimental drum patterns: house, techno and hip-hop.
- Infrared proximity sensor tested separately; Drop Freeze and Slip Roll are planned.

The firmware is not yet unified. Individual sketches are tested independently.

## Architecture

Arduino Uno → USB serial (115200 baud) → Python bridge → virtual MIDI (loopMIDI) → Mixxx.
The Python bridge also controls a separate pygame-based beat engine.

## Repository layout

- `firmware/main/`: last saved basic controller sketch.
- `firmware/tests/`: microphone and IR experiments.
- `software/`: serial/MIDI bridge, beat engine and Python dependencies.
- `mixxx/`: current V7 MIDI mapping and matching JavaScript.
- `archive/`: previous mapping versions and bridge backup.
- `hardware/`: current wiring.
- `docs/`: protocol and development roadmap.

## Setup (Windows prototype)

1. Install Arduino IDE, Python 3.12, Mixxx and loopMIDI.
2. Create a loopMIDI port named PocketRave.
3. Copy both files from `mixxx/` to the Mixxx user controllers directory and select the V7 mapping for the virtual MIDI input.
4. Upload the desired Arduino sketch (each sketch is separate).
5. Close Arduino Serial Monitor before running the bridge.
6. From the repository root:

```cmd
python -m pip install -r software/requirements.txt
python software/bridge.py
```

The current bridge expects COM3 and MIDI output PocketRave 1; adjust these values for your machine. To test the beat engine independently, run `python software/beat_engine.py`.

## Next milestones

- IR Drop Freeze and optional Slip Roll.
- Unified nonblocking firmware and microphone activation switch.
- Kick-first modular percussion with capacitive pads.
- OLED, RGB feedback, additional controls and compact enclosure.

## License

MIT. See LICENSE.
