#include <Encoder.h>
#include <MPU6050_tockn.h>
#include <Wire.h>
#include <Servo.h>

#define t_start A0  //tombol start merah
#define t_stop A1   //tombol stop hijau

MPU6050 mpu6050(Wire);
Encoder myEncoder1(19, 18);
Servo servoMotor;

int servoPin = 12;

int command_pin1 = 40;
int command_pin2 = 30;
int command_pin3 = 28;

int r_enx = 39;
int l_enx = 41;
int r_pwmx = 6;
int l_pwmx = 7;

int r_eny = 35;
int l_eny = 37;
int r_pwmy = 4;
int l_pwmy = 5;

int r_enz = 43;
int l_enz = 45;
int r_pwmz = 8;
int l_pwmz = 9;
int c;


// Variables for debouncing and button state
// bool t_start_state = false;
// bool t_stop_state = false;
// bool t_start_last_state = HIGH;
// bool t_stop_last_state = HIGH;
// unsigned long lastDebounceTimeStart = 0;
// unsigned long lastDebounceTimeStop = 0;
// unsigned long debounceDelay = 50;  // 50ms debounce delay

const int relayPin1 = 47;
const int relayPin2 = 49;
const int proximityPin = 42;

unsigned long previousMillis = 0;
const unsigned long delayDuration = 2000;  // General delay duration
unsigned long relayOffMillis = 0;
unsigned long stateStartMillis = 0;

bool systemActive = false;

void setup() {
  mpu6050.begin();
  mpu6050.calcGyroOffsets(true);

  Serial.begin(9600);

  servoMotor.attach(servoPin);

  pinMode(command_pin1, INPUT);
  pinMode(command_pin2, INPUT);
  pinMode(command_pin3, INPUT);
  pinMode(t_start, INPUT_PULLUP);
    pinMode(t_stop, INPUT_PULLUP);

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

  analogWrite(r_pwmx, 255);
  analogWrite(l_pwmx, 255);
  analogWrite(r_pwmy, 255);
  analogWrite(l_pwmy, 255);
  analogWrite(r_pwmz, 255);
  analogWrite(l_pwmz, 255);

  pinMode(relayPin1, OUTPUT);
  pinMode(relayPin2, OUTPUT);
  pinMode(proximityPin, INPUT);

  digitalWrite(r_enx, HIGH);
  digitalWrite(l_enx, HIGH);
  digitalWrite(r_eny, HIGH);
  digitalWrite(l_eny, HIGH);
  digitalWrite(r_enz, HIGH);
  digitalWrite(l_enz, HIGH);

  digitalWrite(relayPin1, HIGH);
  digitalWrite(relayPin2, HIGH);

  servoMotor.write(85);
  c = 1;
}

void loop() {
  mpu6050.update();
  long encoder1Pos = myEncoder1.read();
  int proximityValue = digitalRead(proximityPin);
  int angleZ = mpu6050.getAngleZ();
  unsigned long currentMillis = millis();

  //////////////////////////////////////////////////////////////////

  if (digitalRead(t_start) == 0 && !systemActive) {
    systemActive = true;
        c = 1;
    Serial.println("System started.");
  }

  if (digitalRead(t_stop) == 0) {
    systemActive = false;
    stop();
    myEncoder1.write(0);
    servoMotor.write(75);
    digitalWrite(relayPin1, HIGH);
    digitalWrite(relayPin2, HIGH);
    proximityValue == 1;
    mpu6050.begin();
    mpu6050.calcGyroOffsets(true);
    Serial.println("System has been reset.");
  }
  // //////////////////////////////////////////////////////////////////////

  if (systemActive) {
    switch (c) {
      case 1:
        if (encoder1Pos >= 0) {
          Serial.println("mode1");
          kiri();
        }
        if (encoder1Pos >= 8000) {
          myEncoder1.write(0);
          stop();
          c = 2;
        }
        break;

      case 2:
        Serial.println("perbaikan");
        Perbaikan();
        if (angleZ == 0) {
          stop();
          reset();
          c = 3;
        }
        break;

      case 3:
        if (digitalRead(command_pin1) == 1) {
          maju_1();
        } else if (digitalRead(command_pin2) == 1) {
          maju_3();
        } else if (digitalRead(command_pin3) == 1) {
          maju_2();
        } else {
          maju_1();
        }

        if (encoder1Pos >= 17300) {
          servoMotor.write(70);
          stop();
          c = 19;
        }
        break;

      case 19:
        Perbaikan();
        if (angleZ == 0) {
          stop();
          c = 4;
        }
        break;

      case 4:
      digitalWrite(relayPin1, LOW);
        if (digitalRead(command_pin1) == 1) {
          stop();
          if (proximityValue == 0) {
            stop();
            myEncoder1.write(0);
            c = 51;
          }
        } else if (digitalRead(command_pin2) == 1) {
          kiri_2();
          if (proximityValue == 0) {
            stop();
            myEncoder1.write(0);
            c = 51;
          }
        } else if (digitalRead(command_pin3) == 1) {
          kanan_2();
          if (proximityValue == 0) {
            stop();
            myEncoder1.write(0);
            c = 51;
          }
        } else {
          stop();
          if (proximityValue == 0) {
            stop();
            myEncoder1.write(0);
            c = 51;
          }
        }
        break;

      case 51:
        Perbaikan();
        if (angleZ == 0) {
          stop();
          c = 5;
        }
        break;

      case 5:
        servoMotor.write(80);
        stateStartMillis = currentMillis;
        c = 6;
        break;

      case 6:
        if (currentMillis - stateStartMillis >= 2000) {
          Serial.println("mode4");
          kanan();
          if (encoder1Pos <= -4200) {
            reset();
            stop();
            c = 7;
          }
        }
        break;

      case 7:
        Serial.println("perbaikan");
        Perbaikan_2();
        if (angleZ == -3) {
          stop();
          stateStartMillis = currentMillis;
          c = 40;
        }
        break;

      case 40:
        if (currentMillis - stateStartMillis >= 1500) {
          digitalWrite(relayPin2, LOW);
          relayOffMillis = currentMillis;
          c = 41;
        }
        break;

      case 41:
        if (currentMillis - relayOffMillis >= 600) {
          digitalWrite(relayPin2, HIGH);
          if (encoder1Pos != 0) {
            stop();
            c = 8;
          }
        }
        break;

      case 8:
        if (digitalRead(command_pin1) == 1) {
          stop();
          if (proximityValue == 0) {
            stop();
            digitalWrite(relayPin1, LOW);
            myEncoder1.write(0);
            c = 91;
          }
        } else if (digitalRead(command_pin2) == 1) {
          kiri_2();
          if (proximityValue == 0) {
            stop();
            digitalWrite(relayPin1, LOW);
            myEncoder1.write(0);
            c = 91;
          }
        } else if (digitalRead(command_pin3) == 1) {
          kanan_2();
          if (proximityValue == 0) {
            stop();
            digitalWrite(relayPin1, LOW);
            myEncoder1.write(0);
            c = 91;
          }
        } else {
          stop();
          if (proximityValue == 0) {
            stop();
            digitalWrite(relayPin1, LOW);
            myEncoder1.write(0);
            c = 91;
          }
        }
        break;

      case 91:
        stateStartMillis = currentMillis;
        c = 9;
        break;

      case 9:
        if (currentMillis - stateStartMillis >= delayDuration) {
          Serial.println("perbaikan");
          Perbaikan();
          if (angleZ == 0) {
            stop();
            c = 11;
          }
        }
        break;

      case 11:
        kanan_2();
        if (encoder1Pos <= -5100) {
          stop();
          stateStartMillis = currentMillis;
          c = 33;
        }
        break;

      case 33:
        if (currentMillis - stateStartMillis >= 2000) {
          c = 12;
        }
        break;

      case 12:
        Perbaikan();
        if (angleZ == 0) {
          stop();
          digitalWrite(relayPin2, LOW);
          relayOffMillis = currentMillis;
          c = 13;
        }
        break;
    }
  }

  Serial.print("Proximity sensor value: ");
  Serial.println(proximityValue);
  Serial.print("Encoder1 Position: ");
  Serial.println(encoder1Pos);
  Serial.print("Angle Z : ");
  Serial.println(angleZ);
}