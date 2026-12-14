import argparse
import time
from collections import deque
import cv2
import imutils
import numpy as np
from imutils.video import VideoStream
import serial

# Argument parser
ap = argparse.ArgumentParser()
ap.add_argument("-v", "--video", help="Path to the (optional) video file")
ap.add_argument("-b", "--buffer", default=64, type=int, help="max buffer size")
args = vars(ap.parse_args())

# Inisialisasi koneksi serial dengan Arduino
arduino_port = 'COM4'  # Sesuaikan dengan port Arduino
arduino_baudrate = 9600  # Sesuaikan baudrate
ser = serial.Serial(arduino_port, arduino_baudrate, timeout=1)
time.sleep(2)  # Tunggu koneksi serial siap

# Warna deteksi bola
orangeLower = (5, 150, 150)
orangeUpper = (25, 255, 255)

# Buffer untuk menyimpan titik lintasan bola
pts = deque(maxlen=args["buffer"])

# Pilih sumber video (webcam atau file)
if not args.get("video", False):
    vs = VideoStream(src=1).start()
else:
    vs = cv2.VideoCapture(args["video"])

time.sleep(2.0)

# Variabel status untuk tracking pergerakan bola
kanan, kiri, tengah = True, True, True
atas, bawah, tengah1 = True, True, True

# State terakhir yang dikirim
last_x_state, last_y_state = None, None

def KIRIM_DATA(x, y):
    global last_x_state, last_y_state

    # Kirim hanya jika ada perubahan
    if x != last_x_state or y != last_y_state:
        data = f"{x},{y}\n"
        ser.write(data.encode())  
        print(f"Data dikirim: {data.strip()}")
        last_x_state, last_y_state = x, y  # Update state terakhir

def PROSES(sumbuX, sumbuY):
    global kanan, kiri, tengah, atas, bawah, tengah1
    x_state, y_state = "0", "0"

    # Logika X (Horizontal)
    if 250 <= sumbuX <= 350 and tengah:
        x_state = "2"
        # kiri, tengah, kanan = True, False, True
    elif 0 < sumbuX < 250 and kiri:
        x_state = "1"
        # kanan, kiri, tengah = False, False, True
    elif 350 < sumbuX < 600 and kanan:
        x_state = "3"
        # kanan, kiri, tengah = False, True, True

    # Logika Y (Vertikal)
    if 192 <= sumbuY <= 242 and tengah1:
        y_state = "2"
        # bawah, atas, tengah1 = True, True, False
    elif 0 < sumbuY < 167 and atas:
        y_state = "1"
        # bawah, tengah1, atas = True, True, False
    elif 267 < sumbuY < 434 and bawah:
        y_state = "3"
        # tengah1, atas, bawah = True, True, False

    # Kirim data jika ada perubahan
    KIRIM_DATA(x_state, y_state)

while True:
    frame = vs.read()
    frame = frame[1] if args.get("video", False) else frame
    if frame is None:
        break

    frame = imutils.resize(frame, width=600)
    blurred = cv2.GaussianBlur(frame, (11, 11), 0)
    hsv = cv2.cvtColor(blurred, cv2.COLOR_BGR2HSV)

    # Deteksi bola berdasarkan warna
    mask = cv2.inRange(hsv, orangeLower, orangeUpper)
    mask = cv2.erode(mask, None, iterations=2)
    mask = cv2.dilate(mask, None, iterations=2)

    cnts = cv2.findContours(mask, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
    cnts = imutils.grab_contours(cnts)

    center = None

    if len(cnts) > 0:
        c = max(cnts, key=cv2.contourArea)
        ((x, y), radius) = cv2.minEnclosingCircle(c)
        M = cv2.moments(c)
        center = (int(M['m10'] / M['m00']), int(M['m01'] / M['m00']))

        if radius > 10:
            cv2.circle(frame, (int(x), int(y)), int(radius), (0, 255, 255), 2)
            cv2.circle(frame, center, 5, (0, 0, 255), -1)
            cv2.putText(frame, "BOLA", (center[0] + 10, center[1]), cv2.FONT_HERSHEY_SIMPLEX, 0.4, (255, 0, 0), 1)
            cv2.putText(frame, f"({center[0]},{center[1]})", (center[0] + 10, center[1] + 15),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.4, (0, 0, 255), 1)

    # Jika serial terbuka, kirim koordinat
    if ser.is_open and center is not None:
        PROSES(center[0], center[1])

    # Gambar garis tengah horizontal dan vertikal
    cv2.line(frame, (0, frame.shape[0] // 2), (frame.shape[1], frame.shape[0] // 2), (0, 0, 255), 1)
    cv2.line(frame, (frame.shape[1] // 2, 0), (frame.shape[1] // 2, frame.shape[0]), (255, 255, 255), 1)

    pts.append(center)

    for i in range(1, len(pts)):
        if pts[i - 1] is None or pts[i] is None:
            continue
        thickness = int(np.sqrt(args["buffer"] / float(i + 1)) * 2.5)
        cv2.line(frame, pts[i - 1], pts[i], (0, 0, 255), thickness)

    cv2.imshow("Frame", frame)
    key = cv2.waitKey(1) & 0xFF
    if key == ord('q'):
        break

if not args.get("video", False):
    vs.stop()
else:
    vs.release()

cv2.destroyAllWindows()
ser.close()  # Tutup koneksi serial setelah selesai
