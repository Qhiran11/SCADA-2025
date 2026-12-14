import struct
import serial
import threading
import time

a = False;
# Ganti sesuai port dan baudrate Arduino
ser = serial.Serial('COM7', 9600, timeout=1)

# Fungsi untuk menerima data dari Arduino
# def baca_serial():
#     while True:
#         if ser.in_waiting > 0 :
#             data = ser.readline().decode('utf-8').strip()
#             print(f"[Dari Arduino]: {data}")
#         if data == "start":
#             print("🔴 Program dihentikan")
#             time.sleep()
#             break

# # Fungsi untuk mengirim data ke Arduino
# def kirim_serial():
#     while True:
#         ser.write(struct.pack('>hh', 0, 0))
#         print("Data dikirim: 0,0")

# # # Jalankan thread untuk membaca dan mengirim
# baca_thread = threading.Thread(target=baca_serial, daemon=True)
# kirim_thread = threading.Thread(target=kirim_serial)

# baca_thread.start()
# kirim_thread.start()

# # Tunggu sampai kirim selesai
# kirim_thread.join()

while True:
    if ser.in_waiting > 0 :
        data = ser.readline().decode('utf-8').strip()
        print(f"[Dari Arduino]: {data}")
    # else:
    #     ser.write(struct.pack('>hh', 0, 0))
    #     print("Data dikirim: 0,0")
    #     time.sleep(0.1)  # Tunggu sebentar sebelum membaca lagi