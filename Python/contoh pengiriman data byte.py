import serial
import struct
import time

arduino_port = 'COM6'  # Sesuaikan dengan port Arduino
arduino_baudrate = 9600  # Sesuaikan baudrate
ser = serial.Serial(arduino_port, arduino_baudrate, timeout=1)
time.sleep(2)  # Tunggu koneksi serial siap


# telemetry_port = 'COM10'  # Sesuaikan dengan port Telemetri
# telemetry_baudrate = 57600  # Sesuaikan baudrate
# ser_telemetry = serial.Serial(telemetry_port, telemetry_baudrate, timeout=1)
# time.sleep(2)  # Tunggu koneksi serial siap



# ser.write(struct.pack('>hh',400,700))

# while True:
#     data = ser.readline().decode('utf-8')  # Baca 1 baris, decode ke teks
#     print("Dari Arduino:", data)  # Cetak data ke termina


# ser.write(struct.pack('>BB',400,700))

while True:
    ser.write(struct.pack('>hhh',400,700,500))
    

    # data = ser_telemetry.readline().decode('utf-8')  # Baca 1 baris, decode ke teks
    # print("Dari Telemetri:", data)  # Cetak data ke terminal
    time.sleep(0.5)

