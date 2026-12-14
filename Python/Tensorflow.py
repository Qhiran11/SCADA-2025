# from ultralytics import YOLO
# import cv2

# # Load model
# model = YOLO("C:/Users/LENOVO LOQ/OneDrive/Documents/dataset/best.pt")

# # Buka webcam (ubah ke 0/1 sesuai index kamera USB-mu)
# cap = cv2.VideoCapture(1)

# while True:
#     ret, frame = cap.read()
#     if not ret:
#         break

#     # Deteksi objek
#     results = model.predict(source=frame, conf=0.5, save=False, show=False, verbose=False)

#     korban_ada = False
#     dummy_ada = False

#     for result in results:
#         boxes = result.boxes

#         for box in boxes:
#             x1, y1, x2, y2 = box.xyxy[0].cpu().numpy()
#             conf = box.conf[0].cpu().numpy()

#             width = x2 - x1
#             height = y2 - y1
#             ratio = width / height  # rasio lebar dibanding tinggi

#             # Atur ambang batas rasio (coba mulai dari 0.7)
#             if ratio > 0.7:
#                 label = f"korban {conf:.2f}"
#                 color = (255, 0, 0)
#                 korban_ada = True
#             else:
#                 label = f"dummy {conf:.2f}"
#                 color = (0, 0, 255)
#                 dummy_ada = True

#             # Gambar kotak & label
#             cv2.rectangle(frame, (int(x1), int(y1)), (int(x2), int(y2)), color, 2)
#             cv2.putText(frame, label, (int(x1), int(y1) - 10),
#                         cv2.FONT_HERSHEY_SIMPLEX, 0.6, color, 2)

#     # Output kondisi ke terminal
#     if korban_ada and dummy_ada:
#         print("korban dan dummy")
#     elif korban_ada:
#         print("korban")
#     elif dummy_ada:
#         print("dummy")
#     else:
#         print("Tidak ada deteksi")

#     # Tampilkan frame
#     cv2.imshow("Deteksi Korban & Dummy", frame)

#     # Tekan 'q' untuk keluar
#     if cv2.waitKey(1) & 0xFF == ord('q'):
#         break

# cap.release()
# cv2.destroyAllWindows()




import cv2
import numpy as np
import tensorflow as tf
import tensorflow_hub as hub

# Load model dari TensorFlow Hub
model = hub.load("https://tfhub.dev/tensorflow/ssd_mobilenet_v2/2")

# Label COCO (kita hanya ambil untuk 'person' misalnya)
coco_labels = {1: 'person'}

# Inisialisasi kamera
print("Membuka kamera...")
cap = cv2.VideoCapture(0)
print("Kamera terbuka, mulai deteksi...")

while True:
    ret, frame = cap.read()
    if not ret:
        break

    # Preprocess: ubah ke float32, ubah ukuran dan normalisasi
    input_tensor = cv2.resize(frame, (320, 320))
    input_tensor = np.expand_dims(input_tensor, axis=0).astype(np.float32)

    # Model prediksi
    outputs = model(input_tensor)
    boxes = outputs["detection_boxes"].numpy()[0]
    classes = outputs["detection_classes"].numpy()[0].astype(np.int32)
    scores = outputs["detection_scores"].numpy()[0]

    korban_ada = False
    dummy_ada = False

    h, w, _ = frame.shape
    for i in range(len(scores)):
        if scores[i] < 0.5:
            continue

        # Ambil box dan skala ke ukuran frame asli
        y1, x1, y2, x2 = boxes[i]
        x1, x2 = int(x1 * w), int(x2 * w)
        y1, y2 = int(y1 * h), int(y2 * h)

        width = x2 - x1
        height = y2 - y1
        ratio = width / height

        if ratio > 0.7:
            label = f"korban {scores[i]:.2f}"
            color = (255, 0, 0)
            korban_ada = True
        else:
            label = f"dummy {scores[i]:.2f}"
            color = (0, 0, 255)
            dummy_ada = True

        # Gambar kotak dan label
        cv2.rectangle(frame, (x1, y1), (x2, y2), color, 2)
        cv2.putText(frame, label, (x1, y1 - 10),
                    cv2.FONT_HERSHEY_SIMPLEX, 0.6, color, 2)

    # Output ke terminal
    if korban_ada and dummy_ada:
        print("korban dan dummy")
    elif korban_ada:
        print("korban")
    elif dummy_ada:
        print("dummy")
    else:
        print("Tidak ada deteksi")

    # Tampilkan frame
    cv2.imshow("Deteksi Korban & Dummy", frame)

    # Tekan 'q' untuk keluar
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()
