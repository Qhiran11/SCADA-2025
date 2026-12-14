import cv2
import numpy as np

# Variabel global untuk warna latar belakang
background_color = [0, 0, 0]  # Hitam

# Fungsi yang akan dieksekusi saat mouse di-klik (Callback)
def on_mouse_click(event, x, y, flags, param):
    global background_color
    # Cek jika event adalah klik kiri mouse
    if event == cv2.EVENT_LBUTTONDOWN:
        # Cek apakah koordinat (x, y) berada di dalam area tombol
        # Area tombol: x dari 50 sampai 250, y dari 50 sampai 100
        if 50 < x < 250 and 50 < y < 100:
            print("Tombol diklik!")
            # Ubah warna latar belakang menjadi warna acak
            background_color = np.random.randint(0, 256, size=3).tolist()

# 1. Buat jendela
window_name = 'Jendela dengan Tombol'
cv2.namedWindow(window_name)

# 2. Hubungkan fungsi callback mouse ke jendela
cv2.setMouseCallback(window_name, on_mouse_click)

# 3. Loop utama
while True:
    # Buat gambar kosong (latar belakang) dengan warna saat ini
    # Ukuran gambar 400x300 piksel
    frame = np.full((300, 400, 3), background_color, dtype=np.uint8)

    # --- Gambar Tombol ---
    # Koordinat tombol (kiri-atas dan kanan-bawah)
    top_left_corner = (50, 50)
    bottom_right_corner = (250, 100)
    button_color = (70, 70, 70)  # Abu-abu gelap

    # Gambar persegi panjang sebagai badan tombol
    cv2.rectangle(frame, top_left_corner, bottom_right_corner, button_color, -1) # -1 untuk mengisi penuh

    # Tambahkan teks pada tombol
    text = "Klik Saya!"
    text_color = (255, 255, 255) # Putih
    font = cv2.FONT_HERSHEY_SIMPLEX
    cv2.putText(frame, text, (75, 85), font, 1, text_color, 2)

    # Tampilkan frame di jendela
    cv2.imshow(window_name, frame)

    # Tunggu tombol 'q' ditekan untuk keluar
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

# Tutup semua jendela setelah loop selesai
cv2.destroyAllWindows()