// Faktor koreksi kecepatan
int KamerabaseSpeed = 50; // Sesuaikan dengan kecepatan awal

// Variabel PID
float KameraKp = 5.0;   // Gain Proportional
float KameraKi = 0.1;   // Gain Integral
float KameraKd = 1.0;   // Gain Derivative

float Kameraerror = 0, KameralastError = 0;
float Kameraintegral = 0;
float Kameraderivative = 0;
float KamerapidOutput = 0;

void maju_kamera() {
    if (Serial.available() >= 4) {  // 2 byte untuk X, 2 byte untuk Y
        sumbuX = (Serial.read() << 8) | Serial.read();  // Gabungkan 2 byte menjadi int16_t
        sumbuY = (Serial.read() << 8) | Serial.read();
    }
    
    int targetX = 400; // Posisi tengah layar
    int errorX = sumbuX - targetX; // Hitung error berdasarkan posisi bola

    // Hitung PID
    Kameraintegral += errorX;
    Kameraderivative = errorX - KameralastError;
    KamerapidOutput = (KameraKp * errorX) + (KameraKi * Kameraintegral) + (KameraKd * Kameraderivative);
    KameralastError = errorX;

    // Sesuaikan kecepatan motor berdasarkan PID
    int speedX = KamerabaseSpeed - KamerapidOutput; // Motor kanan
    int speedY = KamerabaseSpeed + KamerapidOutput; // Motor kiri

    // Pastikan nilai PWM dalam rentang 0 - 255
    speedX = constrain(speedX, 0, 100);
    speedY = constrain(speedY, 0, 100);

    // Set kecepatan motor
    analogWrite(r_pwmx, speedX);
    analogWrite(l_pwmy, speedY);

    // Tampilkan data di Serial Monitor
    Serial.print("Bola X: "); Serial.print(sumbuX);
    Serial.print(" | Error: "); Serial.print(errorX);
    Serial.print(" | PID Output: "); Serial.print(KamerapidOutput);
    Serial.print(" | SpeedX: "); Serial.print(speedX);
    Serial.print(" | SpeedY: "); Serial.println(speedY);

    delay(50); // Delay untuk stabilitas PID
}


// void setup_pinMotor(){
//   pinMode(r_enx, OUTPUT);
//   pinMode(l_enx, OUTPUT);
//   pinMode(r_pwmx, OUTPUT);
//   pinMode(l_pwmx, OUTPUT);

//   pinMode(r_eny, OUTPUT);
//   pinMode(l_eny, OUTPUT);
//   pinMode(r_pwmy, OUTPUT);
//   pinMode(l_pwmy, OUTPUT);

//   pinMode(r_enz, OUTPUT);
//   pinMode(l_enz, OUTPUT);
//   pinMode(r_pwmz, OUTPUT);
//   pinMode(l_pwmz, OUTPUT);


//   digitalWrite(r_enx, HIGH);
//   digitalWrite(l_enx, HIGH);
//   digitalWrite(r_eny, HIGH);
//   digitalWrite(l_eny, HIGH);
//   digitalWrite(r_enz, HIGH);
//   digitalWrite(l_enz, HIGH);
// }

unsigned long previousMillis = 0;  // Waktu sebelumnya

// void maju_MPU() {
//   mpu6050.update();
//   int angleZ = mpu6050.getAngleZ(); // Baca nilai kemiringan (yaw)

//     // Hitung error
//     error = angleZ - 0; // Target adalah 0 derajat

//     // Hitung PID
//     integral += error;
//     derivative = error - lastError;
//     pidOutput = (Kp * error) + (Ki * integral) + (Kd * derivative);
//     lastError = error;

//     // Sesuaikan kecepatan motor berdasarkan PID
//     int speedX = baseSpeed - pidOutput; // Motor kanan
//     int speedY = baseSpeed + pidOutput; // Motor kiri

//     // Pastikan nilai PWM dalam rentang 0 - 255
//     speedX = constrain(speedX, 0, 100);
//     speedY = constrain(speedY, 0, 100);

//     // Set kecepatan motor
//     analogWrite(l_pwmx, speedX);
//     analogWrite(r_pwmy, speedY);

//     // Tampilkan data di Serial Monitor
//     Serial.print("AngleZ: "); Serial.print(angleZ);
//     Serial.print(" | PID Output: "); Serial.print(pidOutput);
//     Serial.print(" | SpeedX: "); Serial.print(speedX);
//     Serial.print(" | SpeedY: "); Serial.println(speedY);

//     delay(50); // Delay untuk stabilitas PID
// }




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



// void kanan() {
//   int angleZ = mpu6050.getAngleZ();
//   mpu6050.update();
//   if (angleZ > 0) {
//     analogWrite(r_pwmx, 45);   //roda kiri mundur
//     analogWrite(l_pwmx, 0);    //roda kiri maju
//     analogWrite(r_pwmy, 75);   //roda kanan maju
//     analogWrite(l_pwmy, 0);    //roda kanan mundur
//     analogWrite(r_pwmz, 0);    //Maju
//     analogWrite(l_pwmz, 100);  //Mundur
//   }

//   if (angleZ < 0) {
//     analogWrite(r_pwmx, 60);  //roda kanan mundur
//     analogWrite(l_pwmx, 0);   //roda kanan maju
//     analogWrite(r_pwmy, 50);   //roda kiri maju
//     analogWrite(l_pwmy, 0);    //roda kiri mundur
//     analogWrite(r_pwmz, 0);    //Maju
//     analogWrite(l_pwmz, 125);  //Mundur
//   }

//   if (angleZ == 0) {
//     analogWrite(r_pwmx, 50);   //roda kanan mundur
//     analogWrite(l_pwmx, 0);    //roda kanan maju
//     analogWrite(r_pwmy, 70);   //roda kiri maju
//     analogWrite(l_pwmy, 0);    //roda kiri mundur
//     analogWrite(r_pwmz, 0);    //Maju
//     analogWrite(l_pwmz, 115);  //Mundur
//   }
// }

// void kiri() {
    
//     int angleZ = mpu6050.getAngleZ();
//     mpu6050.update();
//     if (angleZ > 0) {
//         analogWrite(r_pwmx, 0);//roda kanan mundur
//         analogWrite(l_pwmx, 60);//roda kanan maju 
//         analogWrite(r_pwmy, 0);//roda  kiri maju
//         analogWrite(l_pwmy, 50);//roda kiri mundur
//         analogWrite(r_pwmz, 140);//roda belakang kiri 
//         analogWrite(l_pwmz, 0);//roda belakang kanan 
//         }

//     if (angleZ < 0){
//         analogWrite(r_pwmx, 0);//roda kanan mundur
//         analogWrite(l_pwmx, 65);//roda kanan maju 
//         analogWrite(r_pwmy, 0);//roda  kiri maju
//         analogWrite(l_pwmy, 60);//roda kiri mundur
//         analogWrite(r_pwmz, 100);//roda belakang kiri
//         analogWrite(l_pwmz, 0);//roda belakang kanan+
//         }


//     if (angleZ ==0 ){
//         analogWrite(r_pwmx, 0);//roda kanan mundur
//         analogWrite(l_pwmx, 70);//roda kanan maju 
//         analogWrite(r_pwmy, 0);//roda  kiri maju
//         analogWrite(l_pwmy, 65);//roda kiri mundur
//         analogWrite(r_pwmz, 120);//roda belakang kiri 
//         analogWrite(l_pwmz, 0);//roda belakang kanan
//         }
//  }