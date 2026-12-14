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

# Inisialisasi koneksi serial dengan Arduino
try:
    arduino_port = 'COM12'  # Sesuaikan dengan port Arduino
    arduino_baudrate = 9600  # Sesuaikan baudrate
    ser = serial.Serial(arduino_port, arduino_baudrate, timeout=1)
    time.sleep(2)  # Tunggu koneksi serial siap
except Exception as e:
    print(f"Error: {e}")
    print(f"Eror: Port {arduino_port} tidak terbuka")
    ser = None

# Warna deteksi bola


# Buffer untuk menyimpan titik lintasan bola
pts = deque(maxlen=args["buffer"])

# Pilih sumber video (webcam atau file)
if not args.get("video", False):
    vs = VideoStream(src=0).start()
else:
    vs = cv2.VideoCapture(args["video"])

time.sleep(2.0)

# Variabel status untuk tracking pergerakan bola

# State terakhir yang dikirim
last_x_state, last_y_state = None, None

port_baru = False

# def KIRIM_DATA(x, y):
#     global last_x_state, last_y_state, ser, port_baru

#     # Kirim hanya jika ada perubahan
#     if x != last_x_state or y != last_y_state:
#         data = f"{x},{y}\n"
#         try:
#             ser.write(data.encode())
#         except Exception as e:
#             print(f"Error: {e}")
#             print(f"Error: Data {data.strip()} tidak terkirim")
#             port_baru = True
#             return
        
#         print(f"Data dikirim: {data.strip()}")
#         last_x_state, last_y_state = x, y  # Update state terakhir

# def PROSES(sumbuX, sumbuY):
#     x_state, y_state = "0", "0"

#     # Logika X (Horizontal)
#     if 350 <= sumbuX <= 450:
#         x_state = "2"
        
#     elif 0 < sumbuX < 450:
#         x_state = "1"
        
#     elif 450 < sumbuX < 800:
#         x_state = "3"
        
#     # Logika Y (Vertikal)
#     if 250 <= sumbuY <= 350:
#         y_state = "2"
        
#     elif 0 < sumbuY < 250:
#         y_state = "1"
        
#     elif 350 < sumbuY < 600:
#         y_state = "3"
        

#     # Kirim data jika ada perubahan
#     KIRIM_DATA(x_state, y_state)


def PROSES(sumbuX, sumbuY):
    global last_x_state, last_y_state, ser, port_baru
    # Kirim hanya jika ada perubahan
    if sumbuX != last_x_state or sumbuY != last_y_state:
        try:
            ser.write(struct.pack('>hh',sumbuX,sumbuY))
        except Exception as e:
            print(f"Error: {e}")
            print(f"Error: Data {sumbuX},{sumbuY} tidak terkirim")
            port_baru = True
            return
        
        print(f"Data dikirim: {sumbuX},{sumbuY}")
        last_x_state, last_y_state = sumbuX, sumbuY  # Update state terakhir    

    

# Buat jendela untuk trackbar
cv2.namedWindow("Trackbars")

# Fungsi kosong untuk trackbar
def nothing(x):
    pass

# Inisialisasi trackbar untuk HSV
cv2.createTrackbar("H_min", "Trackbars", 5, 255, nothing)
cv2.createTrackbar("H_max", "Trackbars", 25, 255, nothing)
cv2.createTrackbar("S_min", "Trackbars", 150, 255, nothing)
cv2.createTrackbar("S_max", "Trackbars", 255, 255, nothing)
cv2.createTrackbar("V_min", "Trackbars", 150, 255, nothing)
cv2.createTrackbar("V_max", "Trackbars", 255, 255, nothing)

a = False

while True:
    frame = vs.read()
    frame = frame[1] if args.get("video", False) else frame
    if frame is None:
        break

    frame = imutils.resize(frame, width=800, height=600)  # Contoh dengan height = 600
    blurred = cv2.GaussianBlur(frame, (11, 11), 0)
    hsv = cv2.cvtColor(blurred, cv2.COLOR_BGR2HSV)

    # Deteksi bola berdasarkan warna
    H_min = cv2.getTrackbarPos("H_min", "Trackbars")
    H_max = cv2.getTrackbarPos("H_max", "Trackbars")
    S_min = cv2.getTrackbarPos("S_min", "Trackbars")
    S_max = cv2.getTrackbarPos("S_max", "Trackbars")
    V_min = cv2.getTrackbarPos("V_min", "Trackbars")
    V_max = cv2.getTrackbarPos("V_max", "Trackbars")

    # Gunakan nilai trackbar untuk thresholding warna
    orangeLower = (H_min, S_min, V_min)
    orangeUpper = (H_max, S_max, V_max)

    # Masking warna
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
    try:
        
        if keyboard.is_pressed('a'):
            a = True
            # ser.open()
        if keyboard.is_pressed('b'):
            a = False
            # ser.close()a
    except Exception as e:
        print(f"Error: {e}")
        
    
    if center is not None and a == True:
            PROSES(center[0], center[1])
    
    if port_baru is True:
        new_port = input("Masukkan port serial baru: ")
        try:
            ser = serial.Serial(new_port, 9600, timeout=1)
            time.sleep(1)
            print(f"Port {new_port}  terbuka")
            port_baru = False
        except Exception as e:
            print(f"Error: {e}")
            print(f"Error: Port {new_port} tidak terbuka")
            port_baru = True
        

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
    cv2.imshow("Mask", mask)
    key = cv2.waitKey(1) & 0xFF
    if key == ord('q'):
        break
    
if not args.get("video", False):
    vs.stop()
else:
    vs.release()

cv2.destroyAllWindows()