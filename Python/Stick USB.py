import pygame
import time
import sys
import serial
import struct

pygame.init()
pygame.joystick.init()

a = 1
dots = ""

while True:
    joystick_count = pygame.joystick.get_count()
    if joystick_count > 0:
        print(f"\r✅ {joystick_count} joystick terhubung.                ")
        break
    else:
        # animasi titik berganti antara '.', '..', '...'
        if a <= 5:
            dots = " 💀 " * a
        
        else:
            dots = " "
            a = 0
        a += 1

        print(f"\r🔄 Mencari joystick {dots}   ", end="")
        
        time.sleep(0.5)  # Tunggu sebentar sebelum mencoba lagi
        pygame.joystick.quit()
        pygame.joystick.init()




# Ambil joystick pertama
joystick = pygame.joystick.Joystick(0)
joystick.init()

# Ambil informasi dasar joystick
joystick_name = joystick.get_name()
axis_count = joystick.get_numaxes()
button_count = joystick.get_numbuttons()
hat_count = joystick.get_numhats()

print(f"🎮 Joystick Terdeteksi: {joystick_name}")
print(f"🟢 Jumlah Axis: {axis_count}")
print(f"🔵 Jumlah Tombol: {button_count}")
print(f"🟡 Jumlah D-Pad (Hat): {hat_count}")
print("\n🔄 Menunggu input dari joystick...\n")

try:
    arduino_port = 'COM7'  # Sesuaikan dengan port Arduino
    arduino_baudrate = 9600  # Sesuaikan baudrate
    ser = serial.Serial(arduino_port, arduino_baudrate, timeout=1)
    time.sleep(2)  # Tunggu koneksi serial siap
except Exception as e:
    print(f"Error: {e}")
    print(f"Eror: Port {arduino_port} tidak terbuka")

def kirim(sumbuX, sumbuY):
    try:
        ser.write(struct.pack('>hh', sumbuX, sumbuY))
    except Exception as e:
        print(f"Gagal Mengirim : {e}")

arduino_close = False
# Loop utama untuk membaca input joystick
running = True
while running:
    for event in pygame.event.get():
        # Keluar jika jendela ditutup
        if event.type == pygame.QUIT:
            running = False

        # Membaca pergerakan analog stick (axis)
        if event.type == pygame.JOYAXISMOTION:
            print(f"🎛 Axis {event.axis} bergerak ke {event.value:.2f}")

        # Membaca tombol ditekan
        if event.type == pygame.JOYBUTTONDOWN:
            print(f"🔘 Tombol {event.button} DITEKAN")
            if event.button == 1:
                kirim(1,1)
            if event.button == 4:
                kirim(4,1)
            if event.button == 5:
                kirim(5,1)
            if event.button == 9 and arduino_close == False:
                ser.close()
                arduino_close = True
                print("🔴 Port Serial Ditutup")
            elif event.button == 9 and arduino_close == True:
                ser.open()
                arduino_close = False
                print("🔴 Port Serial Dibuka")
            

        # Membaca tombol dilepas
        if event.type == pygame.JOYBUTTONUP:
            print(f"⭕ Tombol {event.button} DILEPAS")
            kirim(0,0)
            if event.button == 1:
                kirim(3,3)

        # Membaca input dari D-Pad (hat)
        if event.type == pygame.JOYHATMOTION:
            print(f"🎯 D-Pad {event.hat} bergerak ke {event.value}")  # Nilai (x, y), contoh: (1, 0) = kanan
            if event.value == (0, 0):
                print("🎯 D-Pad kembali ke posisi tengah")
                kirim(0,0)
            elif event.value == (1, 0):
                print("🎯 D-Pad bergerak ke kanan")
                kirim(1,0)
            elif event.value == (-1, 0):
                print("🎯 D-Pad bergerak ke kiri")
                kirim(2,0)
            elif event.value == (0, -1):
                print("🎯 D-Pad bergerak ke bawah")
                kirim(0,1)
            elif event.value == (0, 1):
                print("🎯 D-Pad bergerak ke atas")
                kirim(0,2)
            else:
                print("🎯 D-Pad bergerak ke arah lain")

pygame.quit()
print("👋 Program selesai.")




# import serial
# import struct
# import time

# # Inisialisasi koneksi serial
# ser = serial.Serial('COM5', 9600)  # Ganti 'COM3' dengan port yang sesuai, dan 9600 dengan baudrate yang digunakan

# # Membaca satu baris data dari serial
# while True:
#     time.sleep(0.1)
#     data = ser.readline().decode().strip()
#     if data == "0":
#         break
#     time.sleep(0.1)  # Tunggu sebentar sebelum membaca lagi
#     try:
#         ser.write(struct.pack('>hh', 0, 0))
#         print("Data dikirim: 0,0")
#     except Exception as e:
#         print(f"Gagal Mengirim: {e}")
#         break
#     print("Data:", data)

import tensorflow as tf

converter = tf.lite.TFLiteConverter.from_saved_model("best_tf")
tflite_model = converter.convert()
with open("best.tflite", "wb") as f:
    f.write(tflite_model)
