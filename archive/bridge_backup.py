
import serial
import mido
import time

arduino = serial.Serial("COM3", 115200, timeout=1)
midi = mido.open_output("PocketRave 1")

time.sleep(2)

print("PocketRave connected!")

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

        # Play/Pause
        elif control == 6 and value in (0, 1):
            midi.send(mido.Message(
                "note_on" if value == 1 else "note_off",
                channel=0,
                note=6,
                velocity=127 if value == 1 else 0
            ))

        print(f"Control {control}: {value}")

    except ValueError:
        pass