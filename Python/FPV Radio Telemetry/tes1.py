import serial
import threading
import time

# --- PENGATURAN ---
# Ganti dengan COM Port dari Ground Module Anda (cek di Device Manager)
COM_PORT = 'COM6' 
# Pastikan baud rate sama dengan konfigurasi modul telemetri Anda
BAUD_RATE = 57600

# Fungsi untuk membaca data dari port serial secara terus-menerus
def read_from_port(ser):
    """Membaca data dari port serial dan menampilkannya."""
    while True:
        try:
            if ser.in_waiting > 0:
                # Baca satu baris data yang masuk
                data_line = ser.readline().decode('utf-8', errors='ignore').strip()
                if data_line:
                    print(f"Diterima << {data_line}")
        except (serial.SerialException, OSError):
            print("Koneksi terputus...")
            break
        time.sleep(0.01)

# --- PROGRAM UTAMA ---
if __name__ == "__main__":
    ser = None
    try:
        # Mencoba membuka koneksi serial
        ser = serial.Serial(COM_PORT, BAUD_RATE, timeout=1)
        print(f"Berhasil terhubung ke {COM_PORT} dengan baud rate {BAUD_RATE}")

        # Membuat dan memulai thread untuk membaca data agar tidak memblokir input
        reader_thread = threading.Thread(target=read_from_port, args=(ser,))
        reader_thread.daemon = True  # Thread akan berhenti jika program utama berhenti
        reader_thread.start()

        print("Ketik pesan Anda dan tekan Enter untuk mengirim. Ketik 'exit' untuk keluar.")

        # Loop utama untuk mengirim data dari input pengguna
        while True:
            message_to_send = input()
            if message_to_send.lower() == 'exit':
                break
            # Tambahkan newline agar bisa dibaca oleh readline() di Arduino
            ser.write((message_to_send + '\n').encode('utf-8'))

    except serial.SerialException as e:
        print(f"Error: Gagal terhubung ke port serial. {e}")
    finally:
        if ser and ser.is_open:
            ser.close()
            print("Koneksi serial ditutup.")