import Kirim_Data as k
from simple_pid import PID  # <-- Menggunakan library simple-pid


target_pid = 400

# --- PERUBAHAN UTAMA: Inisialisasi PID menggunakan simple-pid ---
pid_x = PID(Kp=0.3, Ki=0.0, Kd=0.1, setpoint=target_pid)
# Atur batas output agar sesuai dengan kebutuhan kecepatan motor
# Misalkan, rentang koreksi yang wajar adalah -85 hingga 85
pid_x.output_limits = (-85, 85)
pid_x.sample_time = 0.01 # Atur waktu sampling untuk konsistensi


def PID_Maju(X, base_speed):
    # --- PERUBAHAN UTAMA: Hitung koreksi menggunakan simple-pid --- Cukup panggil objek pid dengan nilai saat ini
    # x = variabel target
    koreksi = pid_x(X)
    # Tanda minus pada koreksi mungkin perlu disesuaikan tergantung wiring motor
    roda_kiri = int(base_speed - koreksi)
    roda_kanan = int(base_speed + koreksi)
    # Batasi nilai PWM agar tetap dalam 0-255
    roda_kiri = max(0, min(255, roda_kiri))
    roda_kanan = max(0, min(255, roda_kanan))
    k.l_pwmx = roda_kiri
    k.l_pwmy = roda_kanan

def perbaikan(x):
    if x > 0:
        putar_kiri()
    elif x < 0:
        putar_kanan()
    elif x == 0:
        stop()





def putar_kanan():
    k.r_pwmx = 30
    k.l_pwmx = 0

    k.r_pwmy = 30
    k.l_pwmy = 0

    k.r_pwmz = 0
    k.l_pwmz = 30

def putar_kiri():
    k.r_pwmx = 0
    k.l_pwmx = 30

    k.r_pwmy = 0
    k.l_pwmy = 30

    k.r_pwmz = 30
    k.l_pwmz = 0

def stop():
    k.r_pwmx = 0
    k.l_pwmx = 0

    k.r_pwmy = 0
    k.l_pwmy = 0

    k.r_pwmz = 0
    k.l_pwmz = 0