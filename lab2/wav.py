
import wave
import math
import struct

sample_rate = 44100
duration = 10

with wave.open("input.wav", "wb") as wav:
    wav.setnchannels(1)
    wav.setsampwidth(2)
    wav.setframerate(sample_rate)

    for i in range(sample_rate * duration):
        t = i / sample_rate
        sample = int(12000 * math.sin(2 * math.pi * 440 * t))
        wav.writeframesraw(struct.pack("<h", sample))

print("Создан input.wav")
