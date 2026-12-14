import argparse
import time
from collections import deque
import cv2
import imutils
import numpy as np
from imutils.video import VideoStream
import serial
import struct
import keyboard

# Argument parser
ap = argparse.ArgumentParser()
ap.add_argument("-v", "--video", help="Path to the (optional) video file")
ap.add_argument("-b", "--buffer", default=64, type=int, help="max buffer size")
args = vars(ap.parse_args())
# ============================================================================================
# Variabel untuk mengontrol status serial
a = False
aa = True

new_com = ''
pesan = ''
# ============================================================================================
# Inisialisasi koneksi serial dengan Arduino
try:
    arduino_port = 'COM13'  # Sesuaikan dengan port Arduino
    arduino_baudrate = 115200  # Sesuaikan baudrate
    ser = serial.Serial(arduino_port, arduino_baudrate, timeout=1)
except Exception as e:
    ser = False
# ============================================================================================
# PID Controller
class PID:
    def __init__(self, Kp, Ki, Kd):
        self.Kp = Kp
        self.Ki = Ki
        self.Kd = Kd
        self.prev_error = 0
        self.integral = 0

    def compute(self, setpoint, current):
        error = setpoint - current
        self.integral += error
        derivative = error - self.prev_error
        output = (self.Kp * error) + (self.Ki * self.integral) + (self.Kd * derivative)
        self.prev_error = error
        return output
    
    def reset(self):
        self.prev_error = 0
        self.integral = 0

# Target agar bola berada di tengah frame (x = 400)
target_x = 300
pid_x = PID(Kp=0.3, Ki=0.0, Kd=0.1)
def PROSES_PID(sumbuX, sumbuY):
    global ser, a, pesan

    # error_x = target_x - sumbuX
    koreksi = pid_x.compute(target_x, sumbuX)

    # Kecepatan dasar
    base_speed = 70

    # Koreksi untuk motor kiri dan kanan
    roda_kiri = int(base_speed + koreksi)
    roda_kanan = int(base_speed - koreksi)

    # Batasi nilai PWM agar tetap dalam 0-255
    roda_kiri = max(0, min(255, roda_kiri))
    roda_kanan = max(0, min(255, roda_kanan))


    try:
        ser.write(struct.pack('>BB', roda_kanan, roda_kiri))
        pesan = f"Data terkirim : {roda_kiri}, {roda_kanan}"
    except Exception as e:
        ser = False
        pesan = f"Gagal mengirim data \n ke Arduino"
        a = False

# ============================================================================================
# Buffer untuk menyimpan titik lintasan bola
pts = deque(maxlen=args["buffer"])
vs = VideoStream(src=0).start()

# ============================================================================================
# State terakhir yang dikirim
last_x_state, last_y_state = 0, 0

def get_zone(x):
    if 0 < x <= 200:
        return "far_left"
    elif 200 < x < 365:
        return "left"
    elif 365 <= x <= 435:
        return "center"
    elif 435 < x < 600:
        return "right"
    elif 600 <= x <= 800:
        return "far_right"

    else:
        return "out"

def PROSES(sumbuX, sumbuY):
    global last_x_state, ser
    if last_x_state is None:
        last_x_state = get_zone(sumbuX)
        return  # Jangan kirim dulu, hanya inisialisasi

    current_zone = get_zone(sumbuX)

    if current_zone != last_x_state:
        try:
            ser.write(struct.pack('>BB', sumbuX, sumbuY))
            last_x_state = current_zone  # Simpan zona terakhir
        except Exception as e:
            ser = False



# ===========================================================================================
# tombol untuk mengirim data ke Arduino
tinggi = 0
lebar = 0
def on_mouse_click(event, x, y, flags, param):
    global tinggi, lebar, a, ser, pesan
    if event == cv2.EVENT_LBUTTONDOWN:
        if 10 < x < 90 and tinggi-30 < y < tinggi and a == False:
            a = True
        elif 10 < x < 90 and tinggi-30 < y < tinggi and a == True:
            a = False
            ser = False

window_name = 'SCADA RT 2025'
cv2.namedWindow(window_name)
cv2.setMouseCallback(window_name, on_mouse_click)
# ============================================================================================
# Buat jendela untuk trackbar
cv2.namedWindow("Trackbars")

# Fungsi kosong untuk trackbar
def nothing(x):
    pass

# Inisialisasi trackbar untuk HSV
cv2.createTrackbar("H_min", "Trackbars", 0, 255, nothing)
cv2.createTrackbar("H_max", "Trackbars", 100, 255, nothing)
cv2.createTrackbar("S_min", "Trackbars", 150, 255, nothing)
cv2.createTrackbar("S_max", "Trackbars", 255, 255, nothing)
cv2.createTrackbar("V_min", "Trackbars", 100, 255, nothing)
cv2.createTrackbar("V_max", "Trackbars", 255, 255, nothing)

kernel = np.ones((5,5),np.uint8)
# ============================================================================================

"""
██╗      ██████╗  ██████╗ ██╗██╗  ██╗ █████╗      ██╗   ██╗████████╗ █████╗ ███╗   ███╗ █████╗    
██║     ██╔═══██╗██╔════╝ ██║██║ ██╔╝██╔══██╗     ██║   ██║╚══██╔══╝██╔══██╗████╗ ████║██╔══██╗    
██║     ██║   ██║██║  ███╗██║█████╔╝ ███████║     ██║   ██║   ██║   ███████║██╔████╔██║███████║   
██║     ██║   ██║██║   ██║██║██╔═██╗ ██╔══██║     ██║   ██║   ██║   ██╔══██║██║╚██╔╝██║██╔══██║   
███████╗╚██████╔╝╚██████╔╝██║██║  ██╗██║  ██║     ╚██████╔╝   ██║   ██║  ██║██║ ╚═╝ ██║██║  ██║   
╚══════╝ ╚═════╝  ╚═════╝ ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝      ╚═════╝    ╚═╝   ╚═╝  ╚═╝╚═╝     ╚═╝╚═╝  ╚═╝  """
# Loop utama
while True:
    frame = vs.read()
    frame = frame[1] if args.get("video", False) else frame
    if frame is None:
        break

    frame = imutils.resize(frame, width=600, height=400)  # Contoh dengan height = 600
    blurred = cv2.GaussianBlur(frame, (11, 11), 0)
    hsv = cv2.cvtColor(blurred, cv2.COLOR_BGR2HSV)

    WEBCAM_HEIGHT, WEBCAM_WIDTH, _ = frame.shape
    canvas = np.zeros((WEBCAM_HEIGHT, WEBCAM_WIDTH + 250, 3), dtype=np.uint8)

    # Deteksi bola berdasarkan warna
    H_min = cv2.getTrackbarPos("H_min", "Trackbars")
    H_max = cv2.getTrackbarPos("H_max", "Trackbars")
    S_min = cv2.getTrackbarPos("S_min", "Trackbars")
    S_max = cv2.getTrackbarPos("S_max", "Trackbars")
    V_min = cv2.getTrackbarPos("V_min", "Trackbars")
    V_max = cv2.getTrackbarPos("V_max", "Trackbars")

    # Gunakan nilai trackbar untuk thresholding warna
    orangeLower = np.array([H_min, S_min, V_min])
    orangeUpper = np.array([H_max, S_max, V_max])

    # Masking warna
    mask = cv2.inRange(hsv, orangeLower, orangeUpper)

    Trackbars = cv2.bitwise_and(frame,frame,mask = mask)
    mask = cv2.erode(mask,kernel,iterations=2)
    mask = cv2.dilate(mask,kernel,iterations=2)

    mask = cv2.dilate(mask,kernel,iterations=2)
    mask = cv2.erode(mask,kernel,iterations=2)

    cnts = cv2.findContours(mask.copy(), cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
    cnts = imutils.grab_contours(cnts)

    
    center = None

    if len(cnts) > 0:
        c = max(cnts, key=cv2.contourArea)
        ((x, y), radius) = cv2.minEnclosingCircle(c)
        M = cv2.moments(c)
        center = (int(M['m10'] / M['m00']), int(M['m01'] / M['m00']))

        if radius > 10:
            cv2.circle(frame, (int(x), int(y)), int(radius), (0, 255, 255), 2)
            cv2.circle(frame, center, 5, (255, 255, 255), -1)
            cv2.putText(frame, "BOLA", (center[0] + 10, center[1]), cv2.FONT_HERSHEY_SIMPLEX, 0.4, (255, 0, 0), 1)
            cv2.putText(frame, f"({center[0]},{center[1]})", (center[0] + 10, center[1] + 15),cv2.FONT_HERSHEY_SIMPLEX, 0.4, (0, 0, 0), 1)
    
    # =================================================================================================
    # Gambar tombol
    tinggi = WEBCAM_HEIGHT - 10
    try:
        key = cv2.waitKey(1) & 0xFF
    # ================================================================================================= 
    # Logika untuk port serial baru
        if not ser:
            pesan = "Hubungkan Arduino Terlebih Dahulu"
            cv2.putText(canvas, pesan, (10, WEBCAM_HEIGHT - 20), cv2.FONT_HERSHEY_SIMPLEX, 0.4, (255, 255, 255), 1)
            if key == 8:  # ASCII untuk Backspace
                new_com = new_com[:-1]
            elif key == 13:  # ASCII untuk Enter
                if new_com == "quit":break
                else:
                    try:
                        ser = serial.Serial(new_com, 115200, timeout=1)
                        arduino_port = new_com
                        new_com = ''
                        pesan = ''
                    except serial.SerialException as e:
                        arduino_port = new_com
                        new_com = ''
            elif 32 <= key <= 126: # Karakter yang bisa dicetak (spasi sampai ~)
                new_com += chr(key)
            cv2.putText(canvas, f"Masukkan COM : {new_com}", (10, 20), cv2.FONT_HERSHEY_SIMPLEX,0.4, (0, 255, 255), 1)  # Contoh warna kuning
            if not ser: 
                cv2.putText(canvas, f"Gagal terhubung : {arduino_port}", (10, 40), cv2.FONT_HERSHEY_SIMPLEX,0.4, (255, 255, 0), 1)  # Contoh warna kuning
    # ================================================================================================= 
    # Tampilkan Status Serial dan Pengirman Data
        elif ser:
            cv2.rectangle(canvas, (10, WEBCAM_HEIGHT - 40), ( 90, WEBCAM_HEIGHT - 10), (70, 70, 70), -1) # -1 untuk mengisi penuh
            if a:
                cv2.putText(canvas, "Stop", (35, WEBCAM_HEIGHT - 20), cv2.FONT_HERSHEY_SIMPLEX, 0.4, (255, 255, 255), 1)
            elif not a:
                cv2.putText(canvas, "Kirim", (35, WEBCAM_HEIGHT - 20), cv2.FONT_HERSHEY_SIMPLEX, 0.4, (255, 255, 255), 1)

            cv2.putText(canvas, pesan, ( 110, WEBCAM_HEIGHT - 20), cv2.FONT_HERSHEY_SIMPLEX, 0.4, (255, 255, 255), 1)
            cv2.putText(canvas, f"Berhasil terhubung : {arduino_port}", (10, 20), cv2.FONT_HERSHEY_SIMPLEX,0.4, (255, 255, 0), 1)  # Contoh warna kuning
            cv2.putText(canvas, f"klik 'Kirim' untuk mengirim data", (10, 36), cv2.FONT_HERSHEY_SIMPLEX,0.4, (255, 255, 0), 1)  # Contoh warna kuning
            if not aa: pesan = "Data terkirim : 0, 0"
    # ================================================================================================= 
    # Logika untuk mengirim data ke Arduino
        if center is not None and a == True:
            PROSES_PID(center[0], center[1])
            aa = True
        if center is None and aa == True : # kirim data 0,0 jika tidak ada bola
            aa = False
            pid_x.reset() # reset PID nilai eror pid
            print("Data dikirim: 0,0 (Tidak ada bola)")
            ser.write(struct.pack('>BB', 0, 0))
    # ================================================================================================= 
        
            
            

    except Exception as e:
        print(f"Error: {e}")
    # ================================================================================================= 
    
    # Jika serial terbuka, kirim koordinat
    
    
    # =================================================================================================
    # logika untuk port serial baru
    

    # Gambar garis tengah horizontal dan vertikal
    cv2.line(frame, (0, frame.shape[0] // 2), (frame.shape[1], frame.shape[0] // 2), (0, 0, 255), 1)
    for i in range(frame.shape[0]//10):
        cv2.line(frame, (i, 0), (i, frame.shape[0]), (255, 255, 255), 1)
    # cv2.line(frame, (frame.shape[1] // 2, 0), (frame.shape[1] // 2, frame.shape[0]), (255, 255, 255), 1)

    pts.append(center)
    canvas[0:WEBCAM_HEIGHT, 250:WEBCAM_WIDTH + 250] = frame
    
    Trackbars = cv2.resize(Trackbars,(320,240))
    mask = cv2.resize(mask,(320,240))
    # cv2.imshow("Frame", frame)
    cv2.imshow("Trackbars", Trackbars)
    cv2.imshow(window_name, canvas)
    key = cv2.waitKey(1) & 0xFF
    if key == ord('q'):
        break
    
if not args.get("video", False):
    vs.stop()
else:
    vs.release()

cv2.destroyAllWindows()