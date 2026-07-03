import pygame
import serial
import time

ser = serial.Serial(
    '/dev/ttyUSB0',
    115200,
    timeout=1
)

pygame.init()
pygame.joystick.init()

js = pygame.joystick.Joystick(0)
js.init()

last_sent = (None, None, None)  # untuk cek perubahan data

try:
    while True:
        pygame.event.pump()

        x = js.get_axis(0)
        y = -js.get_axis(1)
        en = js.get_axis(2)
        rot = js.get_axis(3)

        current = (round(x, 2), round(y, 2), round(en, 2), round(rot, 2))

        # Hanya kirim kalau ada perubahan nilai, hindari spam data identik
        if current != last_sent:
            data = f"{current[0]:.2f},{current[1]:.2f},{current[2]:.2f},{current[3]:.2f}\n"
            ser.write(data.encode())
            print(data.strip())
            last_sent = current

        time.sleep(0.05)  # 20x per detik, jauh lebih responsif dari 1x/detik

except KeyboardInterrupt:
    print("Program dihentikan.")

finally:
    ser.close()
    pygame.quit()