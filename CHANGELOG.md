# Changelog — SCADA (KRSBI Beroda) ROBOTECH Tadulako

Seluruh perkembangan utama proyek **SCADA (KRSBI Beroda)** tercatat dalam dokumen ini.

---

## [Unreleased] — Standarisasi Repositori & Dokumentasi Riset

### Added
- `readme.md` lengkap meliputi arsitektur sistem Mermaid, pemetaan pin Arduino Mega 2560, panduan instalasi lintas stack (Python, Arduino, .NET 8, RefBox), protokol komunikasi, dan panduan keselamatan solenoid.
- `RISET.MD` siap publikasi untuk **Portal Inovasi & Riset UKM Robotech Tadulako**.
- `.gitignore` multi-stack (Python `.venv`/`tf_env`, C# `.NET 8` `bin`/`obj`, Java/RefBox `java/`/`build/`, arsip binary, KiCad, IDE/OS).
- `.gitattributes` untuk normalisasi line ending, penandaan biner, aturan Git LFS (`*.pt`, `*.onnx`, `*.SLDASM`, `*.STEP`), dan Linguist.
- `LICENSE` (MIT License — ROBOTECH Tadulako 2025), `requirements.txt`, `CONTRIBUTING.md`, `CHANGELOG.md`, `.editorconfig`, dan template `.github/`.

---

## [2025.3] — Arsitektur Terdistribusi 2025 & BaseStation .NET 8

### Added
- Refaktorisasi sistem kendali ke arsitektur modular `_Program 2025/`:
  - **Arduino Mega (`mega.ino` – `mega5.ino`)**: kendali 3 motor omni BTS7960 dengan inisialisasi PWM aman (`0` sebelum enable) serta penerimaan paket biner `>hh` (`57600 bps`).
  - **Arduino Nano (`nano.ino` – `nano2.ino`)**: akuisisi sensor terpisah (2× Encoder, sudut yaw, proximity, tombol) via CSV `115200 bps` dan purwarupa I2C Slave (`0x08`).
  - **Python Proses 1 (`main.py`, `Baca_Data.py`, `Kirim_Data.py`, `gerakan_motor.py`)**: deteksi bola HSV + kontroler `simple-pid` (`Kp=0.3, Ki=0.0, Kd=0.1`).
  - Eksperimen **FPV Radio Telemetry** (`FPV_Radio_Telemtry.ino`, `Python/FPV Radio Telemetry/tes1.py`) dan purwarupa **OpenCM / ROS** (`opencm3_ROS.ino`).
- **BaseStation Host Custom 2025** (`Basestation HOST/BaseStation/`): aplikasi **C# .NET 8 Windows Forms + WebView2** dengan TCP server port `28097` untuk hingga 2 robot (`ROBOT_1` & `ROBOT_2`), klien Telnet **MSL RefBox 2.2**, monitor Wi-Fi, dan mode latihan (`Training1`, `Training2`).
- **BaseStation Client Python** (`Basestation CLIENT/Base_station4.py` TCP client & `websocket_server.py` WebSocket async port `8080`).

---

## [2025.2] — Sistem Vision Pelacakan Bola & Eksperimen Deep Learning

### Added
- Seri pengembangan pelacakan bola berbasis OpenCV `Python/Kamera V1/kamera_video_bola #1..#18.py`, optimasi capture `Kamera V2`, serta versi pameran `kamera_video_bola Main (Dies Natalis 2025).py` dengan kontroler PID dan pembagian 5 zona layar.
- Eksperimen deteksi objek menggunakan bobot **YOLO** (`Python/YOLO/best.pt`, `best.onnx`) dan **TensorFlow Hub SSD MobileNet v2** (`Python/Tensorflow.py`).
- Utilitas kendali manual **Gamepad USB** (`Python/Stick USB.py`).

---

## [2025.1] — Seri Firmware Lapangan Robot 1 & Robot 2 (Arduino Mega)

### Added
- Pengembangan bertahap `Arduino/Latihan_1` hingga `Latihan_19` (Robot 1) dan `Latihan_1_Robot_2` hingga `Latihan_7_Robot_2` (Robot 2):
  - Kontrol 3 motor roda omni BTS7960 (`Motor.ino`, `Gerak_normal.ino`).
  - Odometri 2× rotary encoder (`myEncoderX`, `myEncoderZ`).
  - Stabilisasi arah berbasis **CMPS12** (I2C `0x60`) dan **MPU6050** dengan kontrol PID (`Kp=3.0, Ki=0.1, Kd=1.0`).
  - Kontrol 3-relay penendang solenoid (`isi_pelan`, `isi_keras`, `tendang`, `berhenti_isi`) dan dribbler/handling otomatis berbasis sensor proximity (`pin 40` → `Relay_pin4 = 53`).
- Desain mekanik 3D (`3d Design/full assem.SLDASM`, `wheeled soccer robot.STEP`) serta arsip referensi historis (`Program Lama/SCADA/SCADART2019` & `robot2bsestation2024`).
