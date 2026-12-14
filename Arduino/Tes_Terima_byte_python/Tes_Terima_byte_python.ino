#include <Servo.h>
Servo servoMotor;


int16_t sumbuX = 0;
int16_t sumbuY = 0;
int simpan;

void setup() {
    Serial.begin(9600);
    servoMotor.attach(12);
}

void loop() {
    if (Serial.available() >= 4) {  // 2 byte untuk X, 2 byte untuk Y
        sumbuX = (Serial.read() << 8) | Serial.read();  // Gabungkan 2 byte menjadi int16_t
        sumbuY = (Serial.read() << 8) | Serial.read();
    }

    if (sumbuX > 400){
      servoMotor.write(40); // Atur posisi servo
    }
    else if (sumbuX == 400){
      servoMotor.write(0); // Atur posisi servo
    }

    simpan = sumbuX
    Serial.println(simpan);
    
}


