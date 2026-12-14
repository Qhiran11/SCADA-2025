

int r_eny = 39;
int l_eny = 41;
int r_pwmy = 6;
int l_pwmy = 7;

int r_enx = 35;
int l_enx = 37;
int r_pwmx = 4;
int l_pwmx = 5;

int r_enz = 43;
int l_enz = 45;
int r_pwmz = 8;
int l_pwmz = 9;



int pwmX = 50;
int pwmY = 50;
  // Faktor koreksi kecepatan

bool sett = false;



void output(){
  pinMode(r_enx, OUTPUT);
  pinMode(l_enx, OUTPUT);
  pinMode(r_pwmx, OUTPUT);
  pinMode(l_pwmx, OUTPUT);

  pinMode(r_eny, OUTPUT);
  pinMode(l_eny, OUTPUT);
  pinMode(r_pwmy, OUTPUT);
  pinMode(l_pwmy, OUTPUT);

  pinMode(r_enz, OUTPUT);
  pinMode(l_enz, OUTPUT);
  pinMode(r_pwmz, OUTPUT);
  pinMode(l_pwmz, OUTPUT);


  digitalWrite(r_enx, HIGH);
  digitalWrite(l_enx, HIGH);
  digitalWrite(r_eny, HIGH);
  digitalWrite(l_eny, HIGH);
  digitalWrite(r_enz, LOW);
  digitalWrite(l_enz, LOW);
}

unsigned long previousMillis = 0;  // Waktu sebelumnya

void maju() {
  if (!sett) {
    output();
    sett = true;
  }

  mpu6050.update();  // Update sensor sebelum membaca nilai
  int angleZ = mpu6050.getAngleZ(); 

  int koreksiFactor = 1;  // Faktor koreksi untuk keseimbangan
  unsigned long currentMillis = millis(); // Ambil waktu sekarang

  // Koreksi setiap 500 ms
  if (currentMillis - previousMillis >= 500) {
    previousMillis = currentMillis;  // Reset timer

    mpu6050.update();
    angleZ = mpu6050.getAngleZ();  // Baca ulang sudut Z

    if (angleZ > 0) {
      pwmY += koreksiFactor;
      pwmX -= koreksiFactor;  // Kurangi kecepatan sisi berlawanan
    } else if (angleZ < 0) {
      pwmX += koreksiFactor;
      pwmY -= koreksiFactor;
    }

    // Pastikan nilai PWM tetap dalam batas 0 - 255
    pwmX = constrain(pwmX, 0, 255);
    pwmY = constrain(pwmY, 0, 255);

    // Aktifkan motor dengan nilai PWM yang telah dikoreksi
    analogWrite(l_pwmx, pwmX);
    analogWrite(r_pwmx, 0);
    analogWrite(r_pwmy, pwmY);
    analogWrite(l_pwmy, 0);
    analogWrite(l_pwmz, 0);
    analogWrite(r_pwmz, 0);

    // Debugging: Cetak nilai PWM ke Serial Monitor
    Serial.print("Angle Z: ");
    Serial.print(angleZ);
    Serial.print(" | Kecepatan X: ");
    Serial.print(pwmX);
    Serial.print(" | Kecepatan Y: ");
    Serial.println(pwmY);
  }
}



void stop (){
  analogWrite(r_pwmx, 0);
  analogWrite(l_pwmx, 0);
  analogWrite(l_pwmy, 0);
  analogWrite(r_pwmy, 0);
  analogWrite(r_pwmz, 0);
  analogWrite(r_pwmz, 0);
}


void putar_kanan(){
    analogWrite(r_pwmx, 30);  //roda kanan mundur
    analogWrite(l_pwmx, 0);   //roda kanan maju
    analogWrite(r_pwmy, 30);   //roda kiri maju
    analogWrite(l_pwmy, 0);  //roda kiri mundur
    analogWrite(r_pwmz, 30);   //roda belakang kiri
    analogWrite(l_pwmz, 0);   //roda belakang kanan
  }

void putar_kiri(){
    analogWrite(r_pwmx, 0);  //roda kanan mundur
    analogWrite(l_pwmx, 30);   //roda kanan maju
    analogWrite(r_pwmy, 0);   //roda kiri maju
    analogWrite(l_pwmy, 30);  //roda kiri mundur
    analogWrite(r_pwmz, 0);   //roda belakang kiri
    analogWrite(l_pwmz, 30);   //roda belakang kanan
  }
