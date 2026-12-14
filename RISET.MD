---
title: "SCADA 2025: Sistem Robot Sepak Bola Beroda 3-Omni-Wheel, Vision PID & BaseStation .NET 8 (KRSBI) ~"
category: SCADA
year: "2025"
authors: "Qhiran (Ketua Divisi IRIS 2025), Tim Divisi KRSBI Beroda SCADA & Divisi IRIS Robotech Tadulako"
description: "Pengembangan ekosistem robot sepak bola beroda 3-omni-wheel KRSBI (Arduino Mega/Nano + CMPS12/MPU6050 + penendang solenoid 3-relay), pelacakan bola real-time OpenCV + PID dan YOLO, serta BaseStation multi-robot berbasis C# .NET 8 dan MSL RefBox 2.2."
tags: [KRSBI Beroda, Arduino Mega, Omni-Wheel, Computer Vision, PID Control, YOLO, .NET 8, BaseStation, TCP Socket]
status: published
version: v1.0.0
cover: https://res.cloudinary.com/drbivi2n4/image/upload/v1770878704/SCADA_jmkmum.webp
demo_url: ""
---

# SCADA 2025: Sistem Robot Sepak Bola Beroda 3-Omni-Wheel, Vision PID & BaseStation .NET 8 (KRSBI)

> Dokumen `RISET.MD` ini dirancang khusus untuk ditampilkan pada portal **Inovasi & Riset UKM Robotech Tadulako** (terpisah dari `README.md` teknis di GitHub).

## 1. Latar Belakang & Tujuan

**Kontes Robot Sepak Bola Indonesia (KRSBI) Beroda** menantang tim robotika untuk membangun robot sepak bola otonom berukuran menengah (*Middle-Size League*) yang mampu bergerak lincah ke segala arah, mendeteksi dan menggiring bola secara *real-time*, mengeksekusi operan maupun tembakan ke gawang, serta berkoordinasi antar-robot di bawah instruksi wasit digital (**MSL RefBox**). Pada siklus riset 2025, tim **Divisi KRSBI Beroda (SCADA)** bersama **Divisi Inovasi dan Riset (IRIS) UKM Robotech Tadulako** merancang ulang arsitektur kendali robot beroda 3-omni-wheel dan sistem BaseStation multi-robot.

Empat tantangan teknis utama yang melatarbelakangi riset ini meliputi:

1. **Kestabilan Gerak Omnidirectional & Heading Lock**: Pergerakan cepat robot 3-roda omni rentan mengalami penyimpangan sudut (*yaw drift*) akibat gesekan permukaan lapangan maupun ketidakseimbangan torsi motor, sehingga memerlukan koreksi arah tertutup (*closed-loop*) berbasis kompas/IMU dan odometri.
2. **Pemisahan Beban Komputasi Sensor, Aktuator & Vision**: Pembacaan encoder, kompas, proximity, dan eksekusi PWM motor dalam satu siklus mikrokontroler sering menimbulkan *bottleneck* saat dipadukan dengan pemrosesan kamera, sehingga diperlukan arsitektur terdistribusi (**Onboard PC + Arduino Mega + Arduino Nano**).
3. **Pelacakan Bola Responsif di Pencahayaan Dinamis**: Perubahan pencahayaan arena memengaruhi konsistensi deteksi bola berbasis warna, sehingga dibutuhkan kalibrasi HSV interaktif yang dipadukan kendali **PID** serta studi awal deteksi objek berbasis *deep learning* (**YOLO** & **TensorFlow Hub**).
4. **Komunikasi Multi-Robot Terintegrasi dengan RefBox**: Dibutuhkan **BaseStation Host** modern berbasis **.NET 8** untuk menjembatani perintah wasit **MSL RefBox 2.2** menuju maksimal 2 unit robot (*Robot 1* & *Robot 2*) secara simultan melalui jaringan TCP Wi-Fi.

### Tujuan Riset

- Membangun arsitektur kendali terdistribusi **3-Omni-Wheel (BTS7960)** dengan kendali arah PID berbasis **CMPS12/MPU6050**, odometri **2× Rotary Encoder**, mekanisme *dribbler/handling* otomatis (sensor proximity), dan **penendang solenoid 2-level** (umpan pelan & tembakan keras).
- Mengimplementasikan pipeline **Computer Vision + PID** (`OpenCV` + `simple-pid`) berlatensi rendah untuk pelacakan bola real-time beserta model eksperimental **YOLO (`.pt` / `.onnx`)**.
- Mengembangkan **BaseStation Host C# .NET 8 WinForms** (TCP server port `28097`, klien Telnet RefBox 2.2, monitor Wi-Fi) dan **BaseStation Client Python** (TCP & WebSocket).

---

## 2. Arsitektur Sistem

| Subsistem | Komponen / Stack | Keterangan |
| :--- | :--- | :--- |
| Komputasi Vision & Strategi | **Onboard PC / Laptop** (Python 3.10–3.12, OpenCV, `simple-pid`, YOLO) | Segmentasi bola HSV real-time, kontrol PID pelacakan bola, eksperimen inferensi `best.pt` / `best.onnx` |
| Kontroler Aktuator | **Arduino Mega 2560** | Kendali 3 driver motor **BTS7960** (X, Y, Z), 3-relay solenoid kicker (`pin 47, 49, 51`), relay handling (`pin 53`), 2 servo (`pin 12, 13`) |
| Kontroler Sensor *(Arsitektur 2025)* | **Arduino Nano** | Akuisisi 2× rotary encoder (`2,3` & `18,19`), yaw CMPS12/MPU6050, proximity (`pin 40`), tombol start (`pin 50/52`), streaming CSV `115200 bps` / I2C Slave `0x08` |
| Sensor Navigasi & Bola | **CMPS12** (`I2C 0x60`), **MPU6050**, 2× Rotary Encoder, Sensor Proximity, Kamera USB | Penentuan orientasi yaw `0–359°`, jarak tempuh odometri, deteksi bola di dribbler, dan pelacakan visual |
| BaseStation & Wasit Digital | **C# .NET 8 WinForms + WebView2** & **MSL RefBox 2.2** (Java/Processing) | Server TCP port `28097` (maks. 2 robot), klien Telnet RefBox, pemantau Wi-Fi, dan mode latihan |
| Komunikasi Nirkabel & Telemetri | **TCP Socket (`28097`)**, **WebSocket (`8080`)**, **FPV Radio Telemetry (`57600 bps`)** | Koordinasi BaseStation ↔ Robot Client (`Base_station4.py`, `websocket_server.py`) & telemetri serial |
| Desain Mekanik 3D | **SolidWorks** (`.SLDASM`) & **STEP** (`3d Design/`) | Model perakitan penuh Middle-Size Wheeled Soccer Robot 3-omni-wheel |

---

## 3. Metode & Implementasi

### 3.1 Heading Lock PID Berbasis Kompas CMPS12 & Penendang Solenoid 3-Relay

Pada firmware lapangan (`Arduino/Latihan_19`), orientasi robot dibaca dari sensor **CMPS12** melalui bus I2C (`0x60`, register `2`). Kesalahan sudut dinormalisasi ke rentang `-180°..+180°` agar robot selalu mengambil jalur koreksi sudut terpendek sebelum masuk ke perhitungan PID (`Kp=3.0, Ki=0.1, Kd=1.0`):

```cpp
// Cuplikan inti stabilisasi arah (Compas.ino)
void maju_compas() {
  error = angleZ - targetAngle;
  if (error > 180)  error -= 360;
  if (error < -180) error += 360;

  integral += error;
  derivative = error - lastError;
  pidOutput = (Kp * error) + (Ki * integral) + (Kd * derivative);
  lastError = error;

  int speedY = constrain(baseSpeedY - pidOutput, 0, 150);
  int speedX = constrain(baseSpeedX + pidOutput, 0, 150);
  analogWrite(l_pwmx, speedX);
  analogWrite(r_pwmy, speedY);
}
```

Untuk mekanisme tendangan (`relay.ino`), tiga kanal relay *active-LOW* mengatur pengisian kapasitor dalam dua tingkat kekuatan—`isi_pelan()` (`Relay_pin2 = LOW`) untuk operan antar-robot, `isi_keras()` (`Relay_pin3 = LOW`) untuk tembakan ke gawang, `tendang()` (`Relay_pin1 = LOW`) untuk melepaskan muatan ke solenoid, serta `berhenti_isi()` sebagai state pengaman default. Sementara itu, mekanisme *dribbler/handling* (`Relay_pin4 = 53`) diaktifkan otomatis saat sensor proximity (`pin 40`) mendeteksi bola masuk ke area tangkap.

### 3.2 Pelacakan Bola Real-Time (OpenCV HSV + `simple-pid`) & Protokol Biner Mega

Pada arsitektur terdistribusi 2025 (`_Program 2025/Python Proses 1/`), frame kamera diubah ukurannya menjadi `800×600`, dihaluskan dengan *Gaussian Blur* (`11×11`), dikonversi ke ruang warna **HSV**, lalu disegmentasi melalui masking morfologi (*erode* + *dilate* 2 iterasi). Titik pusat kontur bola terbesar (`center[0]`) dibandingkan terhadap target tengah frame (`setpoint = 400`) menggunakan `simple-pid` untuk menghasilkan PWM diferensial yang dikirim sebagai paket biner 4-byte (`>hh`, `57600 bps`) ke `mega5.ino`:

```python
# Kontroler PID pelacakan bola & pengiriman paket biner (gerakan_motor.py & Kirim_Data.py)
from simple_pid import PID
import struct

pid_x = PID(Kp=0.3, Ki=0.0, Kd=0.1, setpoint=400)
pid_x.output_limits = (-85, 85)
pid_x.sample_time = 0.01

def PID_Maju(ball_x: int, base_speed: int = 80) -> tuple[int, int]:
    koreksi = pid_x(ball_x)
    roda_kiri  = max(0, min(255, int(base_speed - koreksi)))
    roda_kanan = max(0, min(255, int(base_speed + koreksi)))
    ser_mega.write(struct.pack(">hh", roda_kiri, roda_kanan))
    return roda_kiri, roda_kanan
```

Selain deteksi berbasis warna HSV, tim juga melakukan eksperimen deteksi berbasis *deep learning* menggunakan model terlatih **YOLO** (`Python/YOLO/best.pt` & `best.onnx`) serta evaluasi **SSD MobileNet v2** melalui TensorFlow Hub (`Python/Tensorflow.py`).

### 3.3 BaseStation Host Multi-Robot (.NET 8) & Klien Komunikasi

Aplikasi **BaseStation Host** (`Basestation HOST/BaseStation/Base_Station.cs`) dibangun dengan **C# .NET 8 Windows Forms + WebView2** dan menjalankan `TcpListener` multi-thread pada port **`28097`** dengan kuota hingga **2 klien robot** (`ROBOT_1`, `ROBOT_2`), klien Telnet menuju **MSL RefBox 2.2**, serta thread pemantau konektivitas Wi-Fi. Di sisi robot, `Basestation CLIENT/Base_station4.py` bertindak sebagai klien TCP yang menerima perintah pertandingan secara *real-time*, dilengkapi prototipe server **WebSocket** asinkron (`websocket_server.py`, port `8080`).

---

## 4. Hasil Pengujian

- [x] **Desain Mekanik 3D & Integrasi Penggerak 3-Omni-Wheel**: Model perakitan CAD selesai (`3d Design/full assem.SLDASM`, `wheeled soccer robot.STEP`) dan uji gerak omnidirectional 3× BTS7960 berhasil pada Robot 1 (`Latihan_1..19`) dan Robot 2 (`Latihan_1..7_Robot_2`).
- [x] **Kalibrasi Sensor Navigasi & Solenoid Kicker**: Pembacaan sudut **CMPS12** / **MPU6050**, **2× Rotary Encoder**, sensor **Proximity** untuk auto-handling, serta uji penendang solenoid 2-level (`isi_pelan`, `isi_keras`, `tendang`) terverifikasi pada perangkat keras.
- [x] **Validasi Pelacakan Bola Real-Time (OpenCV + PID)**: Skrip `kamera_video_bola Main (Dies Natalis 2025).py` dan `_Program 2025/Python Proses 1/` berhasil melacak bola secara real-time dengan kalibrasi HSV interaktif dan mengirim koreksi PWM biner stabil ke `mega5.ino`.
- [x] **Pengujian Komunikasi BaseStation Host (.NET 8) ↔ Client (Python)**: Server TCP port `28097` mampu menerima dan memantau koneksi multi-robot sekaligus mendukung komunikasi alternatif WebSocket (`port 8080`) dan kendali uji Gamepad USB (`Stick USB.py`).
- [ ] **Lokalisasi Global & Strategi Tim Otonom Terpadu**: Integrasi lokalisasi posisi lapangan (*omni-vision* 360° + fusi odometri/IMU) serta strategi umpan dinamis 2-robot penuh di bawah RefBox pada pertandingan resmi *(pengembangan lanjutan)*.

### Catatan Evaluasi Teknis

- **Keamanan Inisialisasi BTS7960**: Revisi `_Program 2025/mega/mega5.ino` memperbaiki potensi sentakan motor saat menyala dengan menolkan seluruh pin PWM (`4–9`) sebelum mengaktifkan pin enable (`R_EN`/`L_EN`).
- **Optimasi Akuisisi Kamera Windows**: Penggunaan `cv2.VideoCapture(idx, cv2.CAP_DSHOW)` pada `Kamera V2` & `Dies Natalis 2025` mempercepat inisialisasi kamera USB dan menjaga latensi kontrol PID tetap rendah.
- **Modularisasi Arsitektur 2025**: Pemisahan node **Arduino Nano** (pembaca sensor) dari **Arduino Mega** (eksekutor aktuator) dan **Python Proses 1** (vision & PID) mempermudah debugging tiap subsistem secara independen.

---

## 5. Dokumentasi & Media

![Identitas SCADA 2025 — Robot Sepak Bola Beroda ROBOTECH Tadulako](https://res.cloudinary.com/drbivi2n4/image/upload/v1770878704/SCADA_jmkmum.webp)

![Tim & Robot UKM ROBOTECH Tadulako 2025](https://res.cloudinary.com/drbivi2n4/image/upload/v1769842496/20250603_094721_aoayg3.png)

![Logo Resmi SCADA KRSBI Beroda](./SCADA.png)

**Aset Teknis & Arsip dalam Repositori:**
- **Aplikasi BaseStation Host (.NET 8)**: `./Basestation HOST/BaseStation/` (dilengkapi antarmuka lapangan `Base_Station.cs`, `Training1.cs`, `Training2.cs`)
- **Bobot Model AI Eksperimental**: `./Python/YOLO/best.pt` & `./Python/YOLO/best.onnx`
- **Model Mekanik CAD 3D**: `./3d Design/full assem.SLDASM` & `./3d Design/wheeled soccer robot.STEP`

---

## 6. Tim & Referensi

- **Divisi:** SCADA (KRSBI Beroda) & Divisi Inovasi dan Riset (IRIS)
- **Tim Peneliti:** Qhiran *(Ketua Divisi IRIS 2025)* bersama Tim Divisi KRSBI Beroda SCADA & Divisi IRIS UKM Robotech Tadulako
- **Laboratorium:** Sekretariat UKM Robotech Tadulako, Universitas Tadulako, Palu
- **Repositori Proyek:** [`Qhiran11/SCADA-2025`](https://github.com/Qhiran11/SCADA-2025) · [`readme.md`](./readme.md) · [`CHANGELOG.md`](./CHANGELOG.md) · [`CONTRIBUTING.md`](./CONTRIBUTING.md)
- **Referensi Teknis:**
  - RoboCup Middle Size League (MSL) — *MSL Referee Box (RefBox 2.2) Communication Protocol*
  - Pedoman Kontes Robot Indonesia (KRI) — *Divisi Kontes Robot Sepak Bola Indonesia (KRSBI) Beroda*
  - OpenCV, `simple-pid`, Ultralytics YOLO, & Microsoft .NET 8 Windows Forms Documentation
