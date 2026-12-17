
import serial
import mido
import time

from beat_engine import BeatEngine

arduino = serial.Serial("COM3", 115200, timeout=1)
midi = mido.open_output("PocketRave 1")

engine = BeatEngine()

styles = ["house", "techno", "hiphop"]

time.sleep(2)

print("PocketRave connected!")
print("Beat Engine ready!")

try:
    while True:
        line = arduino.readline().decode(errors="ignore").strip()

        try:
            control, value = map(int, line.split(","))

            # Potentiometre si Air FX
            if control in (1, 2, 3, 4, 7) and 0 <= value <= 127:
                midi.send(mido.Message(
                    "control_change",
                    channel=0,
                    control=control,
                    value=value
                ))

            # Scratching
            elif control == 5 and value in (-1, 1):
                midi.send(mido.Message(
                    "control_change",
                    channel=0,
                    control=5,
                    value=1 if value == 1 else 127
                ))

            # Deck Play/Pause
            elif control == 6 and value in (0, 1):
                midi.send(mido.Message(
                    "note_on" if value == 1 else "note_off",
                    channel=0,
                    note=6,
                    velocity=127 if value == 1 else 0
                ))

            # Beat BPM
            elif control == 8 and 40 <= value <= 240:
                engine.set_bpm(value)
                engine.play()
                print(f"Beat BPM: {engine.bpm}")

            # Beat Volume
            elif control == 9 and 0 <= value <= 127:
                engine.set_volume(value / 127)
                print(f"Beat Volume: {engine.volume * 100:.0f}%")

            # Beat Style
            elif control == 10 and 0 <= value < len(styles):
                engine.set_style(styles[value])
                print(f"Beat Style: {engine.style}")

            # Beat ON/OFF
            elif control == 11 and value in (0, 1):
                if value == 1:
                    engine.play()
                else:
                    engine.stop()

                print(f"Beat Playing: {engine.playing}")

            print(f"Control {control}: {value}")

        except ValueError:
            pass

except KeyboardInterrupt:
    print("\nStopping PocketRave...")

finally:
    engine.close()
    arduino.close()
    midi.close()
    print("PocketRave disconnected.")