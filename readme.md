<table align="center">
  <tr>
    <td align="center" width="50%">
      <img src="https://res.cloudinary.com/drbivi2n4/image/upload/v1770878704/SCADA_jmkmum.webp" width="100%" alt="Logo SCADA ROBOTECH Tadulako" />
    </td>
    <td align="center" width="50%">
      <img src="https://res.cloudinary.com/drbivi2n4/image/upload/v1769842496/20250603_094721_aoayg3.png" width="100%" alt="Tim & Robot ROBOTECH Tadulako 2025" />
    </td>
  </tr>
</table>

<div align="center">

# SCADA — KRSBI Beroda 2025

**Middle-Size Wheeled Soccer Robot System — Divisi KRSBI Beroda (SCADA) & Divisi Inovasi dan Riset (IRIS)**  
**UKM ROBOTECH Tadulako — Universitas Tadulako (2025)**

[![KRSBI Beroda 2025](https://img.shields.io/badge/Kompetisi-KRSBI%20Beroda%202025-blue.svg)](#tentang-proyek)
[![Controller](https://img.shields.io/badge/MCU-Arduino%20Mega%202560%20%2B%20Nano-00979D.svg)](#spesifikasi-hardware--pemetaan-pin)
[![Drive](https://img.shields.io/badge/Drive-3--Omni--Wheel%20BTS7960-orange.svg)](#spesifikasi-hardware--pemetaan-pin)
[![Vision](https://img.shields.io/badge/Vision-OpenCV%20%7C%20PID%20%7C%20YOLO-3776AB.svg?logo=python&logoColor=white)](requirements.txt)
[![BaseStation](https://img.shields.io/badge/BaseStation-C%23%20.NET%208%20WinForms-512BD4.svg)](#c-menjalankan-basestation-host--client)
[![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

</div>

---

## Daftar Isi

- [Tentang Proyek](#tentang-proyek)
- [Fitur Utama](#fitur-utama)
- [Arsitektur Sistem](#arsitektur-sistem)
- [Spesifikasi Hardware & Pemetaan Pin](#spesifikasi-hardware--pemetaan-pin)
- [Struktur Repositori](#struktur-repositori)
- [Prasyarat & Instalasi](#prasyarat--instalasi)
- [Panduan Penggunaan](#panduan-penggunaan)
- [Protokol Komunikasi](#protokol-komunikasi)
- [Keselamatan & Pemecahan Masalah](#keselamatan--pemecahan-masalah)
- [Kontribusi, Tim & Lisensi](#kontribusi-tim--lisensi)

---

## Tentang Proyek

**SCADA** adalah proyek pengembangan ekosistem robot sepak bola otonom beroda (**Middle-Size Wheeled Soccer Robot**) milik **UKM ROBOTECH Tadulako** (Universitas Tadulako) untuk ajang **Kontes Robot Sepak Bola Indonesia (KRSBI) Beroda 2025**, dikembangkan bersama **Divisi Inovasi dan Riset (IRIS)**.

Repositori ini menghimpun seluruh lapisan sistem secara terpadu:

1. **Firmware Robot Lapangan (Robot 1 & Robot 2)** pada **Arduino Mega 2560** dan **Arduino Nano** untuk kendali 3 motor roda *omni-directional* (driver BTS7960), odometri rotary encoder, stabilisasi arah **CMPS12 / MPU6050**, mekanisme *dribbler/handling* berbasis sensor proximity, serta **penendang solenoid 3-relay** (umpan pelan & tembakan keras).
2. **Computer Vision & Kendali PID Pelacakan Bola** berbasis **Python + OpenCV + `simple-pid`** (beserta eksperimen deteksi objek **YOLO** & **TensorFlow Hub**).
3. **BaseStation Host & Client Multi-Robot**: aplikasi **BaseStation Host (C# .NET 8 WinForms + WebView2)** yang terintegrasi dengan **MSL RefBox 2.2** dan melayani koneksi TCP hingga 2 robot (`port 28097`), serta klien Python (TCP & WebSocket).
4. **Model Mekanik CAD 3D** (*SolidWorks* `.SLDASM` & `.STEP`) dan arsip referensi pengembangan historis (`Program Lama/`).

---

## Fitur Utama

- **Lokomosi 3-Omni-Wheel (120°)**: Kendali omnidirectional penuh (maju, mundur, geser samping, putar di tempat, dan diferensial PID) melalui 3 kanal driver motor arus tinggi **BTS7960** (`X`, `Y`, `Z`).
- **Heading Lock PID & Odometri**: Stabilisasi arah gerak lurus menggunakan kompas **CMPS12** (I2C `0x60`) / **MPU6050** dengan normalisasi error sudut `-180°..+180°` dan pengukuran jarak berbasis **2× Rotary Encoder**.
- **Solenoid Kicker 2-Level & Auto-Handling**: Kontrol 3-relay untuk pengisian kapasitor pelan (umpan), pengisian keras (tembak), dan pelepasan tembakan (`tendang()`), dipadukan aktivasi *dribbler* otomatis via sensor **Proximity**.
- **Real-Time Ball Tracking + PID**: Segmentasi bola berbasis ruang warna HSV dengan trackbar kalibrasi real-time, ekstraksi centroid kontur (`minEnclosingCircle`), dan kontrol PID (`Kp=0.3, Ki=0.0, Kd=0.1`, output `±85`) yang mengirim perintah PWM biner langsung ke Arduino Mega.
- **BaseStation Host .NET 8 + MSL RefBox 2.2**: Server TCP multi-klien (`ROBOT_1` & `ROBOT_2` pada port `28097`), klien Telnet RefBox, pemantauan koneksi Wi-Fi, dan mode latihan (`Training1`, `Training2`).
- **Arsitektur Terdistribusi 2025 (`_Program 2025/`)**: Pemisahan beban komputasi antara **Onboard PC (Vision & PID)**, **Arduino Mega (Aktuator)**, dan **Arduino Nano (Akuisisi Sensor)**.

---

## Arsitektur Sistem

```mermaid
flowchart TD
    REF["MSL RefBox 2.2<br/>(Java / Processing Referee Box)"]
    BS_HOST["BaseStation Host 2025<br/>(C# .NET 8 WinForms + WebView2)<br/>TCP Server :28097 (Max 2 Robot)"]
    BS_CLIENT["BaseStation Client (Python)<br/>TCP :28097 / WebSocket :8080"]

    subgraph Onboard["Onboard PC / Laptop Robot"]
        CAM["Kamera USB<br/>(OpenCV HSV / YOLO)"]
        PID["Modul Vision & PID<br/>(_Program 2025/Python Proses 1)<br/>Kp=0.3, Ki=0.0, Kd=0.1"]
        CAM --> PID
    end

    subgraph LowLevel["Mikrokontroler Terdistribusi"]
        NANO["Arduino Nano (Sensor Node)<br/>2x Encoder, CMPS12/MPU6050,<br/>Proximity, Tombol Start"]
        MEGA["Arduino Mega 2560 (Aktuator Node)<br/>PWM 3x BTS7960, 3-Relay Solenoid,<br/>Handling Relay, 2x Servo"]
    end

    ACT["Aktuator Fisik Robot<br/>3 Roda Omni (X, Y, Z) · Penendang Solenoid · Dribbler"]

    REF -- "Telnet / LAN" --> BS_HOST
    BS_HOST -- "TCP Wi-Fi :28097" --> BS_CLIENT
    BS_CLIENT --> PID
    NANO -- "Serial CSV 115200 bps / I2C 0x08" --> PID
    PID -- "Serial Struct >hh 57600 bps" --> MEGA
    MEGA --> ACT
```

---

## Spesifikasi Hardware & Pemetaan Pin

### Pemetaan Pin Arduino Mega 2560 (Firmware Lapangan `Latihan_19` & `_Program 2025`)

| Subsistem | Komponen | Pin Arduino Mega 2560 | Keterangan |
| :--- | :--- | :--- | :--- |
| **Motor Kanan (Sumbu X)** | Driver BTS7960 #1 | `R_EN=35`, `L_EN=37`, `R_PWM=4`, `L_PWM=5` | Roda omni kanan |
| **Motor Kiri (Sumbu Y)** | Driver BTS7960 #2 | `R_EN=39`, `L_EN=41`, `R_PWM=6`, `L_PWM=7` | Roda omni kiri |
| **Motor Belakang (Sumbu Z)** | Driver BTS7960 #3 | `R_EN=43`, `L_EN=45`, `R_PWM=8`, `L_PWM=9` | Roda omni belakang (geser & rotasi) |
| **Odometri** | 2× Rotary Encoder | `EncoderX=(2, 3)`, `EncoderZ=(18, 19)` | Pin interrupt eksternal *(Robot 2 menukar pasangan X/Z)* |
| **Orientasi / Heading** | Kompas **CMPS12** / **MPU6050** | I2C (`SDA=20`, `SCL=21`) | Alamat I2C CMPS12 `0x60`, reg. `2` (`0–359°`) |
| **Penendang Solenoid** | Modul 3-Channel Relay | `Relay1=47` (Tendang), `Relay2=49` (Isi Pelan), `Relay3=51` (Isi Keras) | **Active-LOW** (`HIGH` = OFF / `berhenti_isi()`) |
| **Dribbler / Handling** | Sensor Proximity + Relay | `Proximity=40`, `Relay4=53` | Relay handling otomatis aktif saat bola terdeteksi |
| **Servo Mekanisme** | 2× Servo | `Pin 12`, `Pin 13` | Penahan / pengarah mekanisme tendangan |
| **Kontrol Fisik** | Tombol Start | `Pin 52` *(Robot 1)* / `Pin 50` *(Robot 2)* | `INPUT_PULLUP` |
| **Telemetri Nirkabel** | FPV Radio Telemetry *(opsional)* | `Serial1` (`TX1/RX1`, `57600 bps`) | Pengiriman CSV jarak jauh |

---

## Struktur Repositori

```text
SCADA (KRSBI)/
├── _Program 2025/                     # [REKOMENDASI] Arsitektur terdistribusi 2025
│   ├── Python Proses 1/               # Modul Vision HSV + simple-pid + parser Nano & pengirim Mega
│   ├── Python Proses 2/               # Kerangka pipeline Input / Main_Process / Output
│   ├── mega/                          # Firmware penerima Mega (mega.ino..mega5.ino, FPV, opencm3_ROS)
│   ├── nano/                          # Firmware pembaca sensor Nano (nano.ino, nano2.ino I2C Slave)
│   └── PID.py, kamera_video_bola #9 PID.py, main_robot_controller.py
│
├── Arduino/                           # Firmware lapangan lengkap (Robot 1 & Robot 2)
│   ├── Latihan_1/ ... Latihan_19/     # Evolusi firmware Robot 1 (CMPS12, Encoder, Solenoid, Handling)
│   ├── Latihan_1_Robot_2/ ... 7/      # Evolusi firmware Robot 2 (MPU6050/CMPS12, Operan)
│   ├── Latihan_6_Penendang/           # Uji khusus rangkaian penendang solenoid
│   └── Komunikasi Nano-Mega/          # Uji dasar komunikasi Mega ↔ Nano
│
├── Python/                            # Riset Vision, AI & Kendali Manual
│   ├── Kamera V1/                     # kamera_video_bola #1..#18 & Main (Dies Natalis 2025)
│   ├── Kamera V2/                     # Eksperimen optimasi FPS DirectShow (cv2.CAP_DSHOW)
│   ├── YOLO/                          # Bobot model deteksi objek terlatih (best.pt & best.onnx)
│   ├── FPV Radio Telemetry/           # Uji telemetri radio Python
│   ├── Stick USB.py                   # Kendali manual Gamepad USB (Pygame)
│   └── Tensorflow.py                  # Eksperimen SSD MobileNet v2 (TF Hub) & skrip YOLO
│
├── Basestation HOST/
│   ├── BaseStation/                   # [FINAL] Source code C# .NET 8 WinForms + WebView2 (:28097)
│   ├── RefBox-2.2/                    # MSL Referee Box 2.2 (Java / Processing)
│   └── BaseStation2025/, Basetation_Fix/
│
├── Basestation CLIENT/                # Klien komunikasi robot (TCP Base_station1..4.py & websocket_server.py)
├── 3d Design/                         # Model CAD 3D Wheeled Soccer Robot (.SLDASM & .STEP)
├── Program Lama/                      # Arsip historis SCADA 2019 (SCADART2019, RefBox2015) & 2024
├── .github/                           # Template Issue & Pull Request GitHub
├── .editorconfig                      # Standar format editor lintas stack
├── .gitattributes                     # Normalisasi line ending, binary, Git LFS & Linguist
├── .gitignore                         # Pengecualian .venv, tf_env, bin/obj .NET, java/, zip/exe
├── CHANGELOG.md                       # Riwayat evolusi pengembangan proyek
├── CONTRIBUTING.md                    # Panduan kontribusi & checklist keselamatan solenoid/motor
├── LICENSE                            # Lisensi MIT (ROBOTECH Tadulako 2025)
├── RISET.MD                           # Artikel riset untuk Portal Inovasi & Riset Robotech Tadulako
├── requirements.txt                   # Daftar dependensi Python
└── readme.md                          # Dokumentasi teknis utama proyek
```

### Direktori Aktif yang Direkomendasikan

| Kebutuhan | Direktori / File Utama |
| :--- | :--- |
| **Vision + PID Modular 2025 (PC)** | `_Program 2025/Python Proses 1/main.py` |
| **Vision PID Demo / Pameran** | `Python/Kamera V1/kamera_video_bola Main (Dies Natalis 2025).py` |
| **Firmware Penerima PWM Mega 2025** | `_Program 2025/mega/mega5.ino` |
| **Firmware Lapangan Lengkap Robot 1** | `Arduino/Latihan_19/Latihan_19.ino` |
| **Firmware Lapangan Lengkap Robot 2** | `Arduino/Latihan_7_Robot_2/Latihan_7_Robot_2.ino` |
| **BaseStation Host (C# .NET 8)** | `Basestation HOST/BaseStation/BaseStation.csproj` |
| **BaseStation Client (Python TCP)** | `Basestation CLIENT/Base_station4.py` |

---

## Prasyarat & Instalasi

### 1. Lingkungan Python (Vision, PID & BaseStation Client)

```powershell
# 1. Buat virtual environment (Python 3.10 – 3.12)
python -m venv .venv

# 2. Aktifkan virtual environment (Windows PowerShell)
.\.venv\Scripts\Activate.ps1

# 3. Pasang dependensi inti
python -m pip install --upgrade pip
pip install -r requirements.txt
```

*(Jika menjalankan eksperimen inferensi model `Python/YOLO/best.pt` atau `best.onnx`, aktifkan paket opsional `ultralytics` / `onnxruntime` di `requirements.txt`.)*

### 2. Lingkungan Firmware (Arduino IDE)

- **Arduino IDE 2.x** dengan board **Arduino Mega or Mega 2560** dan **Arduino Nano**.
- Pustaka yang diperlukan: `Encoder` (Paul Stoffregen), `Wire`, `Servo`, dan `SoftwareSerial`.

### 3. BaseStation Host (C# / .NET 8 Windows)

- **.NET 8.0 SDK (Windows)** atau **Visual Studio 2022** dengan workload *.NET Desktop Development*.
- Paket NuGet `Microsoft.Web.WebView2` (`1.0.2903.40`) akan otomatis dipulihkan saat build:
  ```powershell
  cd "Basestation HOST/BaseStation"
  dotnet restore
  dotnet build
  ```

### 4. MSL RefBox 2.2 (Opsional — Pertandingan)

- Membutuhkan **Processing / Java JDK** untuk menjalankan sketsa `Basestation HOST/RefBox-2.2/mslrb2015`.

---

## Panduan Penggunaan

### A. Menjalankan Pelacakan Bola Vision + PID (Arsitektur 2025)

1. Unggah [`_Program 2025/mega/mega5.ino`](_Program%202025/mega/mega5.ino) ke **Arduino Mega 2560** (baudrate `57600 bps`).
2. Sesuaikan port COM pada `_Program 2025/Python Proses 1/main.py` (default `COM6`), lalu jalankan:
   ```powershell
   cd "_Program 2025/Python Proses 1"
   python main.py
   ```
3. Gunakan jendela **Trackbars** (`H_min/H_max`, `S_min/S_max`, `V_min/V_max`) untuk mengkalibrasi warna bola oranye/merah terhadap pencahayaan lapangan.
4. PID otomatis menghitung koreksi roda kiri & kanan terhadap pusat frame (`x = 400`) dan mengirimkan paket 4 byte `>hh` ke Arduino Mega. Tekan **`Q`** untuk keluar.

### B. Menjalankan Firmware Lapangan Mandiri (Robot 1 & Robot 2)

1. Buka [`Arduino/Latihan_19/Latihan_19.ino`](Arduino/Latihan_19/Latihan_19.ino) (Robot 1) atau [`Arduino/Latihan_7_Robot_2/Latihan_7_Robot_2.ino`](Arduino/Latihan_7_Robot_2/Latihan_7_Robot_2.ino) (Robot 2) di Arduino IDE.
2. Pastikan kalibrasi kompas **CMPS12** (`0x60`) / **MPU6050** serta koneksi relay penendang dalam kondisi aman (`berhenti_isi()`).
3. Unggah ke Arduino Mega 2560, lalu tekan tombol fisik `tStart` untuk memulai urutan misi lapangan.

### C. Menjalankan BaseStation Host & Client

1. **BaseStation Host (.NET 8)**:
   ```powershell
   cd "Basestation HOST/BaseStation"
   dotnet run
   ```
   Server TCP otomatis mendengarkan pada `0.0.0.0:28097` untuk maksimal 2 koneksi robot (`ROBOT_1` & `ROBOT_2`).
2. **BaseStation Client (Python TCP)**:
   Sesuaikan `HOST` (IP PC BaseStation) pada [`Basestation CLIENT/Base_station4.py`](Basestation%20CLIENT/Base_station4.py), lalu jalankan:
   ```powershell
   python "Basestation CLIENT/Base_station4.py"
   ```
   *(Alternatif WebSocket asinkron tersedia di [`Basestation CLIENT/websocket_server.py`](Basestation%20CLIENT/websocket_server.py) pada port `8080`.)*

---

## Protokol Komunikasi

| Jalur Komunikasi | Protokol / Antarmuka | Port / Baudrate | Format Payload | Fungsi |
| :--- | :--- | :---: | :--- | :--- |
| **RefBox → BaseStation Host** | TCP Telnet (LAN) | Standar MSL RefBox | Karakter perintah wasit | Sinkronisasi status pertandingan (Start, Stop, Kickoff, dll.) |
| **BaseStation Host ↔ Robot** | TCP Socket (Wi-Fi) | Port `28097` (maks. 2 klien) | String UTF-8 / JSON | Distribusi perintah strategi ke `ROBOT_1` & `ROBOT_2` |
| **WebSocket Controller** | WebSocket (`websockets`) | Port `8080` | Teks (`play`, `pause`, `next`, `prev`) | Kendali remote asinkron alternatif |
| **Python Vision → Mega 2560** | Serial USB | `57600 bps` / `115200 bps` | 4-byte `struct.pack('>hh', kanan, kiri)` atau 2-byte `>BB` | Pengiriman PWM koreksi PID ke driver BTS7960 |
| **Nano Sensor → Python** | Serial USB | `115200 bps` | CSV 5 kolom: `E1,E2,angleZ,prox,btn\n` | Streaming odometri, kompas, proximity & tombol |
| **Mega ↔ Nano (Eksperimen)** | I2C Bus (`Wire`) | Alamat Slave `0x08` | 2-byte `int16_t` big-endian | Perintah langsung antar mikrokontroler |
| **FPV Radio Telemetry** | Serial UART (`Serial1`) | `57600 bps` | CSV `nilai_satu,nilai_dua\n` | Telemetri nirkabel jarak jauh |

---

## Keselamatan & Pemecahan Masalah

> **PERINGATAN KESELAMATAN — KAPASITOR PENENDANG SOLENOID**:  
> Rangkaian penendang solenoid menyimpan muatan listrik bertegangan tinggi pada kapasitor. Selalu pastikan fungsi `berhenti_isi()` aktif saat boot, dan **kosongkan muatan kapasitor** sebelum menyentuh rangkaian relay (`pin 47, 49, 51`) maupun solenoid fisik.

| Gejala | Penyebab Umum | Solusi |
| :--- | :--- | :--- |
| **Motor langsung berputar liar saat menyala** | Pin enable BTS7960 aktif sebelum PWM dinolkan | Pastikan `analogWrite(..., 0)` dijalankan untuk semua pin `4–9` *sebelum* `digitalWrite(en, HIGH)` (seperti pada `_Program 2025/mega/mega5.ino`). |
| **Robot berputar melingkar saat *heading lock*** | Arah baca CMPS12/MPU6050 terbalik atau belum dinormalisasi `-180°..+180°` | Cek logika normalisasi sudut di `Compas.ino` dan pastikan polaritas `speedX`/`speedY` sesuai pemasangan motor X/Y. |
| **Kamera gagal membuka atau FPS rendah** | Index kamera salah (`src=0/1/2`) atau backend lambat di Windows | Gunakan `cv2.VideoCapture(index, cv2.CAP_DSHOW)` dan pastikan pencahayaan sesuai rentang HSV pada trackbar. |
| **BaseStation Client ditolak (`ConnectionRefused`)** | Firewall Windows memblokir port `28097` atau sudah ada 2 klien aktif | Izinkan port TCP `28097` di Windows Firewall dan cek `maxConnections = 2` pada `Base_Station.cs`. |
| **Ukuran repositori membengkak saat commit** | Folder `.venv/`, `tf_env/`, `bin/`, `obj/`, atau `java/` ikut ter-stage | Pastikan `.gitignore` aktif; jalankan `git status` sebelum commit dan gunakan Git LFS untuk `*.pt`, `*.onnx`, `*.SLDASM`, `*.STEP`. |

---

## Kontribusi, Tim & Lisensi

- Panduan kontribusi & checklist keselamatan uji: [`CONTRIBUTING.md`](CONTRIBUTING.md)
- Riwayat versi & perubahan: [`CHANGELOG.md`](CHANGELOG.md)
- Artikel portal riset: [`RISET.MD`](RISET.MD)

**Tim Pengembang:**
- **Divisi KRSBI Beroda (SCADA)** — UKM ROBOTECH Tadulako
- **Divisi Inovasi dan Riset (IRIS)** — UKM ROBOTECH Tadulako 2025 *(Ketua Divisi IRIS 2025: Qhiran & Tim)*
- **Universitas Tadulako**, Palu, Sulawesi Tengah

Proyek ini dilisensikan di bawah **MIT License** — lihat [`LICENSE`](LICENSE) untuk detail lengkap.
