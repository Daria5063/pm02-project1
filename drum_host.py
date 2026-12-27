import serial
import pygame
import time

# --- Настройки ---
PORT = 'COM15'      # замените на ваш COM
BAUD = 9600

pygame.mixer.init(frequency=44100, size=-16, channels=2, buffer=512)
samples = {
    1: pygame.mixer.Sound("kick.wav"),
    2: pygame.mixer.Sound("snare.wav"),
    3: pygame.mixer.Sound("hihat.wav"),
}

ser = serial.Serial(PORT, BAUD, timeout=0.1)
print(f"Слушаю {PORT}...")

while True:
    line = ser.readline().decode('utf-8', errors='ignore').strip()
    if line.startswith("HIT"):
        parts = line.split(",")
        if len(parts) >= 2:
            idx = int(parts[1])
            if idx in samples:
                samples[idx].play()
                print(f"Играю сэмпл {idx}")