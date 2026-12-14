# from pynput.mouse import Listener
# import matplotlib.pyplot as plt
# import matplotlib.animation as animation

# # Konfigurasi DPI mouse (standar biasanya 800-1600, tergantung jenis mouse)
# DPI = 1000
# MM_PER_COUNT = 25.4 / DPI  # Konversi dari count ke mm

# # Skala peta: 1 mm = 1 piksel (1:1000)
# SCALE = 1.0  # kamu bisa ubah jadi 0.5 kalau mau lebih lambat tampilannya

# # Posisi dan lintasan
# position = [0.0, 0.0]
# path_x = []
# path_y = []
# last_mouse_pos = None

# def on_move(x, y):
#     global position, last_mouse_pos, path_x, path_y

#     if last_mouse_pos is None:
#         last_mouse_pos = (x, y)
#         return

#     dx_counts = x - last_mouse_pos[0]
#     dy_counts = y - last_mouse_pos[1]

#     dx_mm = dx_counts * MM_PER_COUNT
#     dy_mm = dy_counts * MM_PER_COUNT

#     # Update posisi robot berdasarkan gerakan fisik
#     position[0] += dx_mm
#     position[1] += dy_mm

#     # Simpan lintasan
#     path_x.append(position[0] * SCALE)
#     path_y.append(position[1] * SCALE)

#     last_mouse_pos = (x, y)

# def update_plot(frame):
#     plt.cla()
#     plt.plot(path_x, path_y, 'b-')
#     plt.scatter(path_x[-1:], path_y[-1:], c='r', label='Robot')
#     plt.title("Peta Gerakan Robot (Skala 1:1000)")
#     plt.xlabel("X (mm)")
#     plt.ylabel("Y (mm)")
#     plt.axis('equal')
#     plt.grid(True)
#     plt.legend()

# # Setup plot animasi
# fig = plt.figure()
# ani = animation.FuncAnimation(fig, update_plot, interval=100)

# # Mulai listener
# with Listener(on_move=on_move) as listener:
#     plt.show()
#     listener.join()




import cv2

# Buka kamera (biasanya index 0 untuk webcam utama)
print("Membuka kamera...")
cap = cv2.VideoCapture(0)
print("Kamera terbuka")
# Atur resolusi yang lebih rendah, misalnya 320x240
cap.set(cv2.CAP_PROP_FRAME_WIDTH, 320)
cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 240)

# Cek apakah kamera berhasil dibuka
if not cap.isOpened():
    print("Tidak bisa membuka kamera")
    exit()

while True:
    ret, frame = cap.read()
    if not ret:
        print("Gagal membaca frame")
        break

    # Tampilkan frame
    cv2.imshow('Kamera Resolusi Rendah', frame)

    # Tekan 'q' untuk keluar
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

# Bersihkan
cap.release()
cv2.destroyAllWindows()
