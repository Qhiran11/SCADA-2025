import serial
import struct
import time

# variabel pwm
r_pwmx = 0
l_pwmx = 0
r_pwmy = 0
l_pwmy = 0
r_pwmz = 0
l_pwmz = 0

# variabel derajat servo
servo_1 = 0
servo_2 = 0

# variabel relay
relay = 0


ser_mega = None


def connect(MEGA_PORT, BAUD_RATE):
    global ser_mega
    try:
        print(f"Mencoba terhubung ke {MEGA_PORT}...")
        ser_mega = serial.Serial(MEGA_PORT, BAUD_RATE, timeout=1)
        print("Terhubung. Menunggu data...")
        return True
    except serial.SerialException as e:
        print(f"[FATAL] Gagal terhubung ke port serial: {e}")
        return False

def send():
    global l_pwmz, l_pwmy, l_pwmz
    try:
        # data_to_send = [r_pwmy, l_pwmy, r_pwmx, l_pwmx, r_pwmz, l_pwmz, servo_1, servo_2, relay]
        # packed_data = struct.pack('>hhhhhhhhh', *data_to_send)
        packed_data = struct.pack('>hh', l_pwmx, l_pwmy)
        ser_mega.write(packed_data)
        time.sleep(0.07)
        print(f"Berhasil mengirim : {l_pwmx}, {l_pwmy}")
        # print(f"Berhasil mengirim : {data_to_send}")
    except Exception as e:
        print(f"Eror : {e}")
