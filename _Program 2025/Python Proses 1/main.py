import keyboard
import Baca_Data as B
import Kirim_Data as K
import gerakan_motor as G
from gerakan_motor import perbaikan, PID_Maju, target_pid
from Baca_Data import connect as nano, read as baca
from Kirim_Data import connect as mega, send as kirim
import argparse
import time
from collections import deque
import cv2
import imutils
from imutils.video import VideoStream
import sys


# Argument parser
ap = argparse.ArgumentParser()
ap.add_argument("-v", "--video", help="Path to the (optional) video file")
ap.add_argument("-b", "--buffer", default=64, type=int, help="max buffer size")
args = vars(ap.parse_args())
# ============================================================================================
# Buffer untuk menyimpan titik lintasan bola
pts = deque(maxlen=args["buffer"])
print("Mengambil gambar dari kamera...")
vs = VideoStream(src=0).start()
# vs =  cv2.VideoCapture(2, cv2.CAP_DSHOW)
print("kamera sudah siap")

time.sleep(2.0)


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

# connect ke arduino
# nano = nano('COM18', 115200)
mega = mega('COM6', 57600)
# if not nano or not mega:
#     sys.exit()

center = (0, 0)
tahap = 0

while True:
    frame = vs.read()
    frame = frame[1] if args.get("video", False) else frame
    if frame is None:
        break
    else:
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

        cv2.line(frame, (0, frame.shape[0] // 2), (frame.shape[1], frame.shape[0] // 2), (0, 0, 255), 1)
        cv2.line(frame, (frame.shape[1] // 2, 0), (frame.shape[1] // 2, frame.shape[0]), (255, 255, 255), 1)

        # center = None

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
    else: center = (0, 0)
    # Gambar garis tengah horizontal dan vertikal
    pts.append(center)
    cv2.imshow("Frame", frame)
    cv2.imshow("Mask", mask)
    key = cv2.waitKey(1) & 0xFF
    if key == ord('q'):
        break

# ========================================================================================================================================================================
    # baca data dari nano
    # baca()
# ====== Program Utama ==================================================================================================================================================================
#     if B.tombol_val == True: K.servo_1 = 180
#     else: K.servo_1 = 0

    # match tahap:
    #     case 1:
    #         perbaikan(B.angleZ_val)
    #     case 2:
    G.target_pid = 400
    # PID_Maju(B.angleZ_val, 80)
    PID_Maju(center[0], 80)
    # if center is not None:
    #     if center[0] < 180:
    #         K.servo_1 = center[0]
    #         send()
    #
    # elif center is None:
    #     temp = 100
# ========================================================================================================================================================================
    # kirim data ke arduino mega
    kirim()
# ========================================================================================================================================================================
    # Print data
    # if baca():
    #     print(
    #         f"Nano -> E1: {B.encoder1_val}, E2: {B.encoder2_val}, Z: {B.angleZ_val}, Prox: {B.proximity_val}, Btn: {B.tombol_val}"
    #         f"  |   Kamera -> {center[0]}, {center[1]}  |  ")


if not args.get("video", False):
    vs.stop()
else:
    vs.release()

cv2.destroyAllWindows()