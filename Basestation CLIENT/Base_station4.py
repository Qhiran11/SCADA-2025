import socket
import json # Jika Anda berencana mengirim/menerima data JSON


# Konfigurasi dari sisi Python (sesuaikan dengan server Java)
# HOST harus alamat IP mesin tempat aplikasi Java (server) berjalan.
# Jika Python dan Java berjalan di mesin yang sama, Anda bisa menggunakan 'localhost'.
HOST = '192.168.43.173'  # Atau alamat IP server Java, misal: '192.168.1.100'


# Ambil port dari konfigurasi Java (asumsi kita menargetkan remoteServerPort)
# Jika remoteControlEnable di Java adalah false, server mungkin tidak aktif di port ini.
REMOTE_SERVER_PORT = 28097
# BASESTATION_SERVER_PORT = 28097 # Port alternatif jika diperlukan


# Pilih port yang akan digunakan untuk koneksi
TARGET_PORT = REMOTE_SERVER_PORT


def connect_to_java_server(host, port):
    """
    Mencoba terhubung ke server Java dan mengirim/menerima pesan sederhana.
    """
    # Buat socket TCP/IP
    # AF_INET menunjukkan kita menggunakan alamat IPv4
    # SOCK_STREAM menunjukkan kita menggunakan protokol TCP
    try:
        with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
            print(f"Mencoba terhubung ke {host}:{port}...")
            s.connect((host, port))
            print(f"Berhasil terhubung ke {host}:{port}")


            # Contoh: Mengirim pesan ke server
            # Pesan harus di-encode ke bytes sebelum dikirim
            message_to_send = "Halo dari klien Python!"
            print(f"Mengirim pesan: '{message_to_send}'")
            s.sendall(message_to_send.encode('utf-8'))


            # Contoh: Menerima respons dari server (jika server mengirim balasan)
            # Parameter 1024 adalah ukuran buffer (berapa banyak byte yang diterima sekaligus)
            while True:
                data_received = s.recv(1024)
                try:
                    if data_received:
                        print(f"Menerima balasan: '{data_received.decode('utf-8')}'")
                except ConnectionRefusedError:
                    print(f"Koneksi ditolak. Pastikan server Java berjalan di {host}:{port} dan port terbuka.")
                except socket.timeout:
                    print(f"Koneksi timeout. Server di {host}:{port} tidak merespons.")
                except Exception as e:
                    print(f"Terjadi kesalahan: {e}")


                # else:
                    # print("Tidak ada balasan dari server atau koneksi ditutup.")


            # Jika Anda ingin mengirim data JSON:
            # command_data = {"command": "getStatus", "param": "robot1"}
            # s.sendall(json.dumps(command_data).encode('utf-8'))
            # response_json_str = s.recv(4096).decode('utf-8')
            # if response_json_str:
            #     response_data = json.loads(response_json_str)
            #     print(f"Menerima data JSON: {response_data}")


    except ConnectionRefusedError:
        print(f"Koneksi ditolak. Pastikan server Java berjalan di {host}:{port} dan port terbuka.")
    except socket.timeout:
        print(f"Koneksi timeout. Server di {host}:{port} tidak merespons.")
    except Exception as e:
        print(f"Terjadi kesalahan: {e}")


if __name__ == "__main__":
    # PENTING: Pastikan aplikasi Java yang menggunakan kelas Config
    # sudah berjalan dan mendengarkan (listening) pada HOST dan TARGET_PORT.
    # Selain itu, pastikan 'remoteControlEnable' di set ke 'true' dalam konfigurasi
    # jika Anda menargetkan REMOTE_SERVER_PORT.
    connect_to_java_server(HOST, TARGET_PORT)


    # Jika Anda ingin Python bertindak sebagai "Score Client":
    # Maka Python perlu menjalankan server sendiri dan mendengarkan pada IP dan Port
    # yang telah Anda daftarkan di 'scoreClientHosts' dan 'scoreClientPorts'
    # dalam konfigurasi Java. Aplikasi Java kemudian akan mencoba terhubung ke Python.
    # Ini adalah skenario yang berbeda dari
