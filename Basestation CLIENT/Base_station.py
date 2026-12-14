import warnings
warnings.filterwarnings("ignore", category=DeprecationWarning)
import telnetlib
import serial
import time
import threading




# Inisialisasi koneksi serial
# serial_port = serial.Serial('COM17', baudrate=9600)  # Ganti 'COM' dengan port serial ESP32
# time.sleep(2)  # Beri waktu untuk koneksi serial

# Fungsi untuk membaca data dari koneksi Telnet
def read_data(tn):
    return tn.read_some().decode("utf-8")

# Fungsi untuk menulis data ke koneksi Telnet
def send_data(tn, data):
    tn.write(data.encode("utf-8"))

# Alamat server Telnet dan port
HOST = "192.168.43.44"
PORT = 28097  # Ganti port sesuai dengan port Telnet server Anda

# Membuat objek Telnet
tn = telnetlib.Telnet(HOST, PORT)

# Fungsi untuk membaca data dari koneksi Telnet dan mengirimkannya ke Arduino
def telnet_to_arduino():
    while True:
        try:
            tlnt_msg = read_data(tn)
            print("Pesan yang Diterima dari Telnet: {}".format(tlnt_msg))
            # serial_port.write(tlnt_msg.encode())
        except EOFError:
            print("Koneksi Telnet ditutup.")
            break

# Mulai thread untuk membaca data dari Telnet dan mengirimkannya ke Arduino
telnet_thread = threading.Thread(target=telnet_to_arduino)
telnet_thread.daemon = True  # Setel agar thread berhenti ketika program utama berhenti
telnet_thread.start()

# Baca dan mencetak pesan yang diterima dari Arduino secara berkelanjutan
# while True:
#     received_data = serial_port.readline().decode().strip()
#     print("Pesan yang Diterima dari Arduino: {}".format(received_data))
