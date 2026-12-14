# data_parser.py
# Menerima satu baris data dari Arduino dan memisahkannya kembali
# menjadi variabel-variabel yang bisa digunakan.
import serial

encoder1_val = 0
encoder2_val = 0
angleZ_val = 0
proximity_val = 0
# Konversi '0' atau '1' kembali menjadi boolean (False/True)
tombol_val = False
ser_nano = None

bantu = True
# Fungsi untuk memproses satu baris data
def read():
    global encoder1_val, encoder2_val, angleZ_val, proximity_val, tombol_val, bantu
    line = ser_nano.readline().decode('utf-8')
    """Memisahkan string CSV dan mengonversi ke tipe data yang benar."""
    try:
        # 1. Pisahkan string berdasarkan koma menjadi sebuah list
        #    Contoh: "2000,2000,90,0,1" -> ['2000', '2000', '90', '0', '1']
        parts = line.strip().split(',')

        # 2. Periksa apakah kita menerima jumlah data yang benar
        if len(parts) == 5:
            # 3. Konversi setiap string ke tipe data yang sesuai
            encoder1_val = int(parts[0])
            encoder2_val = int(parts[1])
            angleZ_val = int(parts[2])
            proximity_val = int(parts[3])
            # Konversi '0' atau '1' kembali menjadi boolean (False/True)
            tombol_val = bool(int(parts[4]))

            # 4. Sekarang Anda bisa menggunakan variabel-variabel ini
            # print(f"Data Diterima -> E1: {encoder1_val}, E2: {encoder2_val}, Z: {angleZ_val}, Prox: {proximity_val}, Tombol: {tombol_val}")
            # if bantu:
            #     return True
            #     bantu = False
        else:
            print(f"[Peringatan] Data tidak lengkap diterima: {line}")
            # if bantu:
            #     return False
            #     bantu = False


    except ValueError:
        # Terjadi jika salah satu `int()` gagal, misal menerima teks "abc"
        print(f"[Error] Gagal mengonversi data: {line}")
    except Exception as e:
        print(f"Error tak terduga saat parsing: {e}")


def connect(NANO_PORT, BAUD_RATE):
    global ser_nano
    try:
        print(f"Mencoba terhubung ke {NANO_PORT}...")
        ser_nano = serial.Serial(NANO_PORT, BAUD_RATE, timeout=1)
        print("Terhubung. Menunggu data...")
        return True
    except serial.SerialException as e:
        print(f"[FATAL] Gagal terhubung ke port serial: {e}")
        return False

# def read():
#     global ser_nano
#     if ser_nano and ser_nano.in_waiting > 0:
#         # Baca satu baris data lengkap (sampai ada '\n')
#         line = ser_nano.readline().decode('utf-8')
#         parse_and_use_data(line)
#     else:
#         print("tak ada data")