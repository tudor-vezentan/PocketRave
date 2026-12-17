
import pygame
import numpy as np
import time
import threading

RATE = 44100


class BeatEngine:

    def __init__(self):
        pygame.mixer.init(RATE, -16, 2, 256)
        pygame.mixer.set_num_channels(16)

        self.bpm = 120
        self.volume = 0.5
        self.style = "house"

        self.playing = False
        self.running = True
        self.step = 0

        self.rng = np.random.default_rng()

        self.kick = self.make_kick()
        self.snare = self.make_snare()
        self.hihat = self.make_hihat()

        self.patterns = {
            "house": {
                "kick":  [0, 4, 8, 12],
                "snare": [4, 12],
                "hihat": [2, 6, 10, 14]
            },
            "techno": {
                "kick":  [0, 4, 8, 12],
                "snare": [4, 12],
                "hihat": [0, 2, 4, 6, 8, 10, 12, 14]
            },
            "hiphop": {
                "kick":  [0, 6, 8, 11],
                "snare": [4, 12],
                "hihat": [0, 2, 4, 6, 8, 10, 12, 14]
            }
        }

        self.set_volume(self.volume)

        self.thread = threading.Thread(
            target=self.run,
            daemon=True
        )

        self.thread.start()

    # SOUND GENERATION

    def make_sound(self, signal):
        signal = np.clip(signal, -1, 1)
        stereo = np.column_stack((signal, signal))
        audio = (stereo * 32767).astype(np.int16)

        return pygame.sndarray.make_sound(audio)

    def make_kick(self):
        t = np.arange(int(RATE * 0.25)) / RATE
        freq = 45 + 110 * np.exp(-t * 35)
        phase = 2 * np.pi * np.cumsum(freq) / RATE

        signal = np.sin(phase) * np.exp(-t * 16)

        return self.make_sound(signal * 0.9)

    def make_snare(self):
        t = np.arange(int(RATE * 0.18)) / RATE

        noise = self.rng.uniform(-1, 1, len(t))
        tone = np.sin(2 * np.pi * 180 * t)

        signal = noise * 0.7 + tone * 0.3
        signal *= np.exp(-t * 25)

        return self.make_sound(signal * 0.7)

    def make_hihat(self):
        t = np.arange(int(RATE * 0.08)) / RATE

        noise = self.rng.uniform(-1, 1, len(t))
        noise = np.diff(noise, prepend=0)

        signal = noise * np.exp(-t * 65)

        return self.make_sound(signal * 0.35)

    # CONTROLS

    def set_bpm(self, bpm):
        self.bpm = max(40, min(240, float(bpm)))

    def set_volume(self, volume):
        self.volume = max(0, min(1, float(volume)))

        self.kick.set_volume(self.volume)
        self.snare.set_volume(self.volume)
        self.hihat.set_volume(self.volume)

    def set_style(self, style):
        if style in self.patterns:
            self.style = style
        else:
            raise ValueError("Invalid style")

    def play(self):
        if not self.playing:
            self.step = 0
            self.playing = True

    def stop(self):
        self.playing = False

        self.kick.stop()
        self.snare.stop()
        self.hihat.stop()

    def toggle(self):
        if self.playing:
            self.stop()
        else:
            self.play()

    # BEAT LOOP

    def run(self):
        next_step = time.perf_counter()

        while self.running:

            if not self.playing:
                next_step = time.perf_counter()
                time.sleep(0.005)
                continue

            now = time.perf_counter()

            if now >= next_step:

                pattern = self.patterns[self.style]

                if self.step in pattern["kick"]:
                    self.kick.play()

                if self.step in pattern["snare"]:
                    self.snare.play()

                if self.step in pattern["hihat"]:
                    self.hihat.play()

                self.step = (self.step + 1) % 16

                next_step += 60 / self.bpm / 4

                if next_step < now:
                    next_step = now + 60 / self.bpm / 4

            time.sleep(0.001)

    def close(self):
        self.stop()
        self.running = False
        self.thread.join()
        pygame.mixer.quit()


# STANDALONE TEST

if __name__ == "__main__":

    engine = BeatEngine()

    print("\nPocketRave Beat Engine V2")
    print("-------------------------")
    print("play")
    print("stop")
    print("toggle")
    print("bpm 140")
    print("style house")
    print("style techno")
    print("style hiphop")
    print("volume 50")
    print("status")
    print("exit")

    try:
        while True:

            command = input("\n> ").lower().strip().split()

            if not command:
                continue

            try:
                if command[0] == "play":
                    engine.play()

                elif command[0] == "stop":
                    engine.stop()

                elif command[0] == "toggle":
                    engine.toggle()

                elif command[0] == "bpm":
                    engine.set_bpm(command[1])
                    print("BPM:", engine.bpm)

                elif command[0] == "style":
                    engine.set_style(command[1])
                    print("Style:", engine.style)

                elif command[0] == "volume":
                    engine.set_volume(float(command[1]) / 100)
                    print("Volume:", engine.volume * 100, "%")

                elif command[0] == "status":
                    print("Playing:", engine.playing)
                    print("BPM:", engine.bpm)
                    print("Style:", engine.style)
                    print("Volume:", engine.volume * 100, "%")

                elif command[0] == "exit":
                    break

                else:
                    print("Unknown command")

            except (ValueError, IndexError):
                print("Invalid command")

    except KeyboardInterrupt:
        pass

    finally:
        engine.close()
        print("Beat Engine stopped.")