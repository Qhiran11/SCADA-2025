// Faktor koreksi kecepatan
 // Sesuaikan dengan kecepatan awal

// Variabel PID
float KameraKp = 5.0;   // Gain Proportional
float KameraKi = 0.1;   // Gain Integral
float KameraKd = 1.0;   // Gain Derivative

float Kameraerror = 0, KameralastError = 0;
float Kameraintegral = 0;
float Kameraderivative = 0;
float KamerapidOutput = 0;

void maju_kamera() {
    // if (Serial.available() >= 4) {  // 2 byte untuk X, 2 byte untuk Y
    //     sumbuX = (Serial.read() << 8) | Serial.read();  // Gabungkan 2 byte menjadi int16_t
    //     sumbuY = (Serial.read() << 8) | Serial.read();
    // }
    baca_serial();
    
    int targetX = 400; // Posisi tengah layar
    int errorX = sumbuX - targetX; // Hitung error berdasarkan posisi bola

    int KamerabaseSpeedx = 50;
    int KamerabaseSpeedy = 80;
    // Hitung PID
    Kameraintegral += errorX;
    Kameraderivative = errorX - KameralastError;
    KamerapidOutput = (KameraKp * errorX) + (KameraKi * Kameraintegral) + (KameraKd * Kameraderivative);
    KameralastError = errorX;

    // Sesuaikan kecepatan motor berdasarkan PID
    int speedX = KamerabaseSpeedx - KamerapidOutput; // Motor kanan
    int speedY = KamerabaseSpeedy + KamerapidOutput; // Motor kiri

    // Pastikan nilai PWM dalam rentang 0 - 255
    speedX = constrain(speedX, 0, 100);
    speedY = constrain(speedY, 0, 100);

    // Set kecepatan motor
    analogWrite(l_pwmx, speedX);
    analogWrite(r_pwmy, speedY);

    // Tampilkan data di Serial Monitor
    Serial.print("Bola X: "); Serial.print(sumbuX);
    Serial.print(" | Error: "); Serial.print(errorX);
    Serial.print(" | PID Output: "); Serial.print(KamerapidOutput);
    Serial.print(" | SpeedX: "); Serial.print(speedX);
    Serial.print(" | SpeedY: "); Serial.println(speedY);

    delay(50); // Delay untuk stabilitas PID
}



void mundur_kamera(){
  analogWrite(r_pwmx, 30);
  analogWrite(l_pwmy, 30);

  digitalWrite(r_enz, LOW);
  digitalWrite(l_enz, LOW);
}


void stop (){
  analogWrite(r_pwmx, 0);
  analogWrite(l_pwmx, 0);
  analogWrite(r_pwmy, 0);
  analogWrite(l_pwmy, 0);
  analogWrite(r_pwmz, 0);
  analogWrite(l_pwmz, 0);
}


void putar_kanan(){
    analogWrite(l_pwmx, 0);
    analogWrite(r_pwmx, 30);
    analogWrite(l_pwmy, 0);
    analogWrite(r_pwmy, 30);
    analogWrite(l_pwmz, 0);
    analogWrite(r_pwmz, 30);
}

void putar_kiri(){
    analogWrite(r_pwmx, 0);
    analogWrite(l_pwmx, 30);
    analogWrite(r_pwmy, 0);
    analogWrite(l_pwmy, 30);
    analogWrite(r_pwmz, 0);
    analogWrite(l_pwmz, 30);
}

