#include <stdint.h> 
#include <Servo.h>
Servo servoMotor1;

// Variabel untuk PWM (sudah diganti nama agar logis)
int16_t pwm_kanan; 
int16_t pwm_kiri;

// Pin Motor Kiri (Y) - Asumsi dari loop Anda
int l_eny = 41;
int l_pwmy = 7; // Menerima pwm_kanan dari Python

// Pin Motor Kanan (Y) - Asumsi dari setup Anda
int r_eny = 39;
int r_pwmy = 6;

// Pin Motor Kiri (X) - Asumsi dari loop Anda
int l_enx = 37;
int l_pwmx = 5; // Menerima pwm_kiri dari Python

// Pin Motor Kanan (X) - Asumsi dari setup Anda
int r_enx = 35;
int r_pwmx = 4;

// Pin Motor Belakang (Z)
int r_enz = 43;
int l_enz = 45;
int r_pwmz = 8;
int l_pwmz = 9;

void setup() {
  // --- PERBAIKAN #1 dan #2 ---
  // Gunakan Serial (USB) dan samakan Baud Rate dengan Python
  Serial.begin(57600); 
  // Serial1.begin(57600); // Hapus atau nonaktifkan jika tidak dipakai

  servoMotor1.attach(13);
  servoMotor1.write(0);

  pinMode(r_eny, OUTPUT);
  pinMode(l_eny, OUTPUT);
  pinMode(r_pwmy, OUTPUT);
  pinMode(l_pwmy, OUTPUT);
  
  pinMode(r_enx, OUTPUT);
  pinMode(l_enx, OUTPUT);
  pinMode(r_pwmx, OUTPUT);
  pinMode(l_pwmx, OUTPUT);

  pinMode(r_enz, OUTPUT);
  pinMode(l_enz, OUTPUT);
  pinMode(r_pwmz, OUTPUT);
  pinMode(l_pwmz, OUTPUT);

  // --- PERBAIKAN #3 ---
  // Set SEMUA pin PWM ke 0 SEBELUM mengaktifkan pin Enable
  analogWrite(r_pwmx, 0);
  analogWrite(l_pwmx, 0);
  analogWrite(r_pwmy, 0);
  analogWrite(l_pwmy, 0); // <-- INI YANG HILANG
  analogWrite(r_pwmz, 0);
  analogWrite(l_pwmz, 0);

  // Aktifkan Enable pin motor X dan Y
  digitalWrite(r_eny, HIGH);
  digitalWrite(l_eny, HIGH);
  digitalWrite(r_enx, HIGH);
  digitalWrite(l_enx, HIGH);
  
  // Matikan Enable pin motor Z
  digitalWrite(r_enz, LOW);
  digitalWrite(l_enz, LOW);
}

void loop() {
  // Cek jika ada 4 byte data (2 byte untuk kanan, 2 byte untuk kiri)
  if (Serial.available() >= 4) {
    
    // Python mengirim: struct.pack('>hh', roda_kanan, roda_kiri)
    
    // 1. Baca 'roda_kanan' (2 byte pertama)
    pwm_kanan = (Serial.read() << 8) | Serial.read();
    
    // 2. Baca 'roda_kiri' (2 byte berikutnya)
    pwm_kiri  = (Serial.read() << 8) | Serial.read(); 
    
    // Tulis ke pin yang sesuai
    // Asumsi l_pwmy (pin 7) adalah motor KANAN
    // Asumsi l_pwmx (pin 5) adalah motor KIRI
    // SESUAIKAN JIKA PERLU
    analogWrite(l_pwmy, pwm_kanan); // Dulu l_pwmY
    analogWrite(l_pwmx, pwm_kiri);  // Dulu l_pwmX

    // Debugging (opsional, nonaktifkan jika sudah benar)
    /*
    Serial.print("Data Diterima: Kanan=");
    Serial.print(pwm_kanan);
    Serial.print(" | Kiri=");
    Serial.println(pwm_kiri);
    */
  }


  // delay(50); // Delay ini tidak wajib, bisa di-nonaktifkan
  // atau diperkecil (misal 10) agar lebih responsif
  delay(10); 
}