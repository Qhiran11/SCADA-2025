# Panduan Kontribusi — SCADA (KRSBI Beroda) ROBOTECH Tadulako

Terima kasih telah berkontribusi pada pengembangan **SCADA (Robot Sepak Bola Indonesia Beroda — KRSBI)**, kolaborasi **Divisi KRSBI Beroda (SCADA)** dan **Divisi Inovasi dan Riset (IRIS), UKM Robotech Tadulako** (Universitas Tadulako).

---

## 1. Alur Kerja Git

1. Pastikan berada pada branch terbaru:
   ```bash
   git pull origin main
   ```
2. Buat branch sesuai jenis pekerjaan:
   - `feat/<nama-fitur>` — fitur baru (misal `feat/pid-ball-tracking`)
   - `fix/<nama-perbaikan>` — perbaikan bug (misal `fix/cmps12-heading-wrap`)
   - `docs/<nama-dok>` — pembaruan dokumentasi
   - `chore/<nama-tugas>` — pembersihan build/config repositori
3. Gunakan pesan commit yang jelas dan terstruktur:
   ```text
   feat(vision): tambah kalibrasi HSV interaktif dan PID pelacakan bola
   fix(mega): nolkan seluruh pin PWM sebelum mengaktifkan enable BTS7960
   feat(basestation): tambah monitor koneksi Wi-Fi dan batas 2 klien TCP
   ```
4. Buat Pull Request dengan mengisi checklist pada `.github/PULL_REQUEST_TEMPLATE.md`.

---

## 2. Kebersihan Repositori & Keamanan

- **JANGAN** mem-commit artefak hasil kompilasi maupun environment lokal:
  - Python: `.venv/`, `tf_env/`, `__pycache__/`, `tempCodeRunnerFile.py`
  - C# / .NET 8: `bin/`, `obj/`, `.vs/`, `*.pdb`, `*.dll`, `*.exe`, `*.user`
  - Java / RefBox: `build/`, `**/java/`, `mslrb2015/data/logs/`, `*.jar`, `*.zip`, `*.rar`
- **JANGAN** menyimpan password, token, atau kredensial jaringan di dalam file teks/source code (gunakan `.env` lokal yang di-ignore).
- Gunakan **Git LFS** untuk berkas model AI (`*.pt`, `*.onnx`) dan model CAD 3D (`*.SLDASM`, `*.STEP`).

---

## 3. Checklist Keselamatan Uji Robot Fisik (WAJIB)

Robot KRSBI Beroda memiliki **motor DC torsi tinggi (3× BTS7960)** dan **rangkaian penendang solenoid berkapasitor tegangan tinggi**. Sebelum menguji kode pada robot fisik:

- [ ] **Keselamatan Penendang Solenoid**: Pastikan state awal memanggil `berhenti_isi()` (seluruh pin relay `47, 49, 51` berlogika `HIGH` / active-LOW off) dan **kosongkan (discharge) muatan kapasitor** sebelum menyentuh solenoid atau modul relay.
- [ ] **Inisialisasi Motor Aman**: Pastikan seluruh pin PWM (`4–9`) diset ke `0` *sebelum* mengaktifkan pin `R_EN` / `L_EN` driver BTS7960 (seperti pada `_Program 2025/mega/mega5.ino`).
- [ ] **Angkat Roda Saat Uji Awal**: Letakkan robot di atas penyangga (*jack stand*) saat menguji tuning PID baru (`Kp, Ki, Kd`) atau perubahan protokol serial agar robot tidak melaju tak terkendali.
- [ ] **Verifikasi Baudrate & Format Paket**:
  - Mega ↔ Python Vision: `57600 bps` (`struct.pack('>hh', ...)`) atau `115200 bps` (`>BB`).
  - Nano ↔ Python Sensor: `115200 bps` CSV 5 kolom (`E1,E2,angleZ,prox,btn`).
  - BaseStation Host ↔ Robot Client: TCP port `28097` (atau WebSocket `8080`).
- [ ] **Pastikan Tombol Emergency / Power Cut-Off Berfungsi** sebelum robot diletakkan di lapangan.
