import serial
import time

arduino = serial.Serial('COM4', 9600)
time.sleep(1)
arduino.write(b'4')  # Kirim data
time.sleep(1)  # Tunggu 1 detik agar tidak spam
arduino.write(b'3')  # Kirim data
time.sleep(1)  # Tunggu 1 detik agar tidak spam
arduino.write(b'2')  # Kirim data
      # Tunggu 1 detik agar tidak spam
