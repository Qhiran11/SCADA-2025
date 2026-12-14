import serial
import struct
import time


# Argument parser

# ============================================================================================
# Inisialisasi koneksi serial dengan Arduino Mega
arduino_baudrate = 115200  # Sesuaikan baudrate
# arduino_baudrate = 500000   # Sesuaikan baudrate
mega_port = 'COM12'  # Sesuaikan dengan port Arduino
mega = serial.Serial(mega_port, arduino_baudrate, timeout=0)
print(f"Port Mega {mega_port} terbuka")

data_to_send = [40, 0, 0, 0, 0, 0, 0, 0, 0]

roda_kanan = 100
roda_kiri = 100

while True:
    try:
        # Kirim paket data ke Arduino
        # mega.write(struct.pack('>hhhhhhhhh', *data_to_send))
        mega.write(struct.pack('>hh', roda_kanan, roda_kiri))
        
        print(f"Data dikirim: {roda_kanan}, {roda_kiri}")
        # print(f"Data dikirim: {data_to_send}")
        # data_to_send[0] += 1  # Contoh perubahan data
        # if data_to_send[0] == 40:
        #     data_to_send[0] = 0
        # elif data_to_send[0] == 0:
        #     data_to_send[0] = 40
        if roda_kiri == 100:
            roda_kiri = 0
        elif roda_kiri == 0:
            roda_kiri = 100
        time.sleep(5)  # Delay untuk menghindari pengiriman terlalu cepat
    

    except Exception as e:
        print(f"Error: {e}")
        break
    
