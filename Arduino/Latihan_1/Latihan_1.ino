#include <Encoder.h>
#include <Wire.h>
#include <MPU6050_tockn.h>

MPU6050 mpu6050(Wire);

Encoder myEncoder1(3, 2);
unsigned long delayStart = 0;








void setup() {
  Serial.begin(9600);
  mpu6050.begin();
  mpu6050.calcGyroOffsets(true);
  setupServo(13, 12);
  servo(2, 0);
  servo(1, 90);

}

void loop() {
  mpu6050.update();
  int angleZ = mpu6050.getAngleZ();
  long encoder1Pos = myEncoder1.read();

  Serial.print("anglez : ");
  Serial.println(angleZ);
  // cari_bola();
  

}


int derajat_servo = 0;
unsigned long start = 0;

int x = 0;
int y = 0;

String sumbuX = "";
String sumbuY = "";

void cari_bola(){
  
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n'); // Baca hingga karakter '\n' (newline)
    int commaIndex = input.indexOf(',');
    

    if (input.length() == 0) {
      return; // Abaikan jika input kosong
    }

    if (commaIndex > 0) {
            sumbuX = input.substring(0, commaIndex);
            sumbuY = input.substring(commaIndex + 1);

            x = sumbuX.toInt();
            y = sumbuY.toInt();

    }
    
    

    while (y == 1) { // Servo turun ke bawah
      unsigned long currentMillis = millis();
      if (currentMillis - delayStart >= 10 && derajat_servo < 40) {
          delayStart = currentMillis;
          derajat_servo += 1;
          servo(2, derajat_servo);
          
          Serial.println(derajat_servo);
      }

      // Cek jika ada input baru dari Serial
      if (Serial.available() > 0) {
          String newInput = Serial.readStringUntil('\n');
          newInput.trim();
          if (newInput.length() > 0) {
              int newAngle = newInput.toInt();
              if (newAngle != 6) { // Break jika angle = 4
                  break;
              }
          }
      }
    }


    while (y == 3) { // Servo turun ke bawah
      unsigned long currentMillis = millis();
      if (currentMillis - delayStart >= 10 && derajat_servo > 0) {
          delayStart = currentMillis;
          derajat_servo -= 1;
          servo(2, derajat_servo);
          
          Serial.println(derajat_servo);
      }

      // Cek jika ada input baru dari Serial
      if (Serial.available() > 0) {
          String newInput = Serial.readStringUntil('\n');
          newInput.trim();
          if (newInput.length() > 0) {
              int newAngle = newInput.toInt();
              if (newAngle != 5) { // Break jika angle = 4
                  break;
              }
          }
      }
    }
  }
  
}





