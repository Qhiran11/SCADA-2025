#include <Wire.h>

#define CMPS12_ADDRESS 0x60 // Alamat I2C CMPS12

// Pin Motor Kiri (Y)
// int r_eny = 39;
// int l_eny = 41;
// int r_pwmy = 6;
// int l_pwmy = 7;

// // Pin Motor Kanan (X)
// int r_enx = 35;
// int l_enx = 37;
// int r_pwmx = 4;
// int l_pwmx = 5;

// Kecepatan dasar motor
int baseSpeed = 100;
int baseSpeedY = 60; // Sesuaikan dengan kebutuhan

// PID Variables
float Kp = 3.0;
float Ki = 0.1;
float Kd = 1.0;

float error = 0, lastError = 0;
float integral = 0;
float derivative = 0;
float pidOutput = 0;
int targetAngle = 0; // Sudut target untuk bergerak lurus

void setup_compas() {
    
    Wire.begin();

    // Set pin motor sebagai output
    pinMode(r_eny, OUTPUT);
    pinMode(l_eny, OUTPUT);
    pinMode(r_pwmy, OUTPUT);
    pinMode(l_pwmy, OUTPUT);
    
    pinMode(r_enx, OUTPUT);
    pinMode(l_enx, OUTPUT);
    pinMode(r_pwmx, OUTPUT);
    pinMode(l_pwmx, OUTPUT);

    // Aktifkan motor maju
    digitalWrite(r_eny, HIGH);
    digitalWrite(l_eny, HIGH);
    digitalWrite(r_enx, HIGH);
    digitalWrite(l_enx, HIGH);
}

void maju_compas() {
    int angleZ = bacaCMPS12(); // Baca sudut yaw dari CMPS12

    // Hitung error dan normalisasi agar dalam rentang -180° sampai 180°
    error = angleZ - targetAngle;
    if (error > 180)  error -= 360;
    if (error < -180) error += 360;

    // Hitung PID
    integral += error;
    derivative = error - lastError;
    pidOutput = (Kp * error) + (Ki * integral) + (Kd * derivative);
    lastError = error;

    // Sesuaikan kecepatan motor berdasarkan PID
    int speedY = baseSpeed - pidOutput; // Motor kanan
    int speedX = baseSpeed + pidOutput; // Motor kiri

    // Pastikan nilai PWM dalam rentang 0 - 255
    speedX = constrain(speedX, 0, 120);
    speedY = constrain(speedY, 0, 120);

    // Set kecepatan motor
    analogWrite(l_pwmx, speedX);
    analogWrite(r_pwmy, speedY);

    // Tampilkan data di Serial Monitor
    Serial.print("AngleZ: "); Serial.print(angleZ);
    Serial.print(" | Error: "); Serial.print(error);
    Serial.print(" | PID Output: "); Serial.print(pidOutput);
    Serial.print(" | SpeedX: "); Serial.print(speedX);
    Serial.print(" | SpeedY: "); Serial.println(speedY);

    delay(50); // Delay untuk stabilitas PID
}

// Fungsi untuk membaca sudut yaw dari CMPS12
int bacaCMPS12() {
    Wire.beginTransmission(CMPS12_ADDRESS);
    Wire.write(2); // Register untuk yaw angle (high byte)
    Wire.endTransmission();
    Wire.requestFrom(CMPS12_ADDRESS, 2);

    if (Wire.available() >= 2) {
        int highByte = Wire.read();
        int lowByte = Wire.read();
        int angle = (highByte << 8) + lowByte; // Gabungkan high dan low byte
        return angle / 10; // Konversi ke derajat (0 - 359)
    }
    return 0; // Jika gagal membaca, kembalikan 0
}

void mundur_compas() {
    int angleZ = bacaCMPS12(); // Baca sudut yaw dari CMPS12

    // Hitung error dan normalisasi agar dalam rentang -180° sampai 180°
    error = angleZ - targetAngle;
    if (error > 180)  error -= 360;
    if (error < -180) error += 360;

    // Hitung PID
    integral += error;
    derivative = error - lastError;
    pidOutput = (Kp * error) + (Ki * integral) + (Kd * derivative);
    lastError = error;

    // Sesuaikan kecepatan motor berdasarkan PID
    int speedY = baseSpeedY + pidOutput; // Motor kanan
    int speedX = baseSpeedY - pidOutput; // Motor kiri

    // Pastikan nilai PWM dalam rentang 0 - 255
    speedX = constrain(speedX, 0, 120);
    speedY = constrain(speedY, 0, 120);

    // Set kecepatan motor
    analogWrite(r_pwmx, speedX);
    analogWrite(l_pwmy, speedY);

    // Tampilkan data di Serial Monitor
    Serial.print("AngleZ: "); Serial.print(angleZ);
    Serial.print(" | Error: "); Serial.print(error);
    Serial.print(" | PID Output: "); Serial.print(pidOutput);
    Serial.print(" | SpeedX: "); Serial.print(speedX);
    Serial.print(" | SpeedY: "); Serial.println(speedY);

    delay(50); // Delay untuk stabilitas PID
}


