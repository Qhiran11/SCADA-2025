import socket
import serial
import time

HOST = "192.168.43.44"  # Ganti dengan IP server C# Anda
PORT = 28097  # Port yang digunakan oleh server C#
SERIAL_PORT = 'COM17'  # Ganti dengan port serial ESP32 Anda

def socket_client():
    while True:
        try:
            # Membuka koneksi socket
            with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
                s.connect((HOST, PORT))
                response = s.recv(1024).decode()
                print("Balasan dari server:", response)
                send_to_serial(response)
                        
        except Exception as e:
            print(f"Error during socket connection: {e}")


# """
def send_to_serial(response):
    try:
        # Membuka port serial untuk mengirim data ke ESP32
        with serial.Serial(SERIAL_PORT, baudrate=9600, timeout=1) as serial_port:
            time.sleep(2)  # Menunggu koneksi serial stabil
            serial_port.write(response.encode())  # Mengirim data melalui serial
            print(f"Data sent to serial port {SERIAL_PORT}: {response}")
            
    except serial.SerialException as e:
        print(f"Error while communicating with serial port: {e}")
"""
"""""""""
if __name__ == "__main__":
    socket_client()

"""
import serial
import time  # Tambahkan import time

SERIAL_PORT = 'COM17'  # Ubah nama variabel agar tidak konflik
DATA = "Halo Arduino"
baudrate = 9600

with serial.Serial(SERIAL_PORT, baudrate, timeout=1) as ser:  # Gunakan 'ser' untuk objek serial
    time.sleep(2)  # Menunggu koneksi serial stabil
    ser.write(DATA.encode())  # Mengirim data melalui serial
    print(f"Data sent to serial port {SERIAL_PORT}: {DATA}")
"""