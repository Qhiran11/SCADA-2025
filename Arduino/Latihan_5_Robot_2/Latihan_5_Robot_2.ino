#include <Encoder.h>
#include <SoftwareSerial.h>
#include <Wire.h>

#define tStart 50 /// tombol start


// Pin Motor Kiri (Y)
int r_eny = 39;
int l_eny = 41;
int r_pwmy = 6;
int l_pwmy = 7;

// Pin Motor Kanan (X)
int r_enx = 35;
int l_enx = 37;
int r_pwmx = 4;
int l_pwmx = 5;

int r_enz = 43;
int l_enz = 45;
int r_pwmz = 8;
int l_pwmz = 9;

Encoder myEncoderX(18, 19);
Encoder myEncoderZ(2, 3);



//penendang
const int Relay_pin1 = 47;
const int Relay_pin2 = 49;
const int Relay_pin3 = 51;

int16_t sumbuX = 0;
int16_t sumbuY = 0;


// handling
const int proximityPin = 52;
const int Relay_pin4 = 53;

unsigned long delayStart = 0;

void setup() {
  Wire.begin();

  pinMode(tStart, INPUT_PULLUP);
  Serial.begin(9600);
  // setup_motor();

  setup_mpu();

  pinMode(proximityPin, INPUT);
  setup_pin_relay();
  berhenti_isi();
  
  setupServo(13, 12);
  
  servo(2, 0);
  delay(300);
  servo(2, 20);
  servo(1, 0);
}


int c = 100;
int d = 100;  

int angleZ_Mpu;

bool ActivatedSystem = false;
bool oper = true;
int JumlahOperan;
int q = 3000;

void loop(){
  // KananKiriBola();
  // cari_bola();
  unsigned long currentMillis = millis();
  int proximityValue = digitalRead(proximityPin);

  // long encoderX = myEncoderX.read();
  long encoderZ = myEncoderZ.read();
  // long encoderZ = 3000;
  // loop_mpu();
  // cari_bola();
  

  if (digitalRead(tStart) == 0 && ActivatedSystem == false){
    ActivatedSystem = true;
    // Serial.println("Start");
    c = -1; 
    JumlahOperan = 0;
    reset_nilai_PidMpu();
    delayStart = currentMillis; 
  }

  if (digitalRead(tStart) == 0 && ActivatedSystem == true && currentMillis - delayStart >= 300){
    delayStart = currentMillis;
    // Serial.println("Stop");
    c = 200; 
    stop();
  }

  digitalWrite(Relay_pin4, proximityValue == 1 ? HIGH : LOW);

  switch (c){
    case -1:
      KananKiriBola();
      if (JumlahOperan == 4 ){isi_keras(); }
      else {isi_pelan();}
      
      oper = true;
      if(proximityValue == 0){stop();}

      if(currentMillis - delayStart >= 3500){
        delayStart = currentMillis;
        berhenti_isi();
        if (JumlahOperan == 4 ){c = 11;}
        else {c = 0;}
          
      }
    break;
    
    case 0:
      if(proximityValue == 1){
        KananKiriBola();
        berhenti_isi();
        delayStart = currentMillis;
      }
      if(proximityValue == 0){
        stop();
        if (currentMillis - delayStart >= 1500){
          myEncoderZ.write(2000);
          c = 1;
        }
      }
    break;

    case 1:
      if (encoderZ < 1500){
        kanan_mpu();
        delayStart = currentMillis;
      }
      
      else if(encoderZ >= 1500 && proximityValue == 0){
          stop();
          if ((proximityValue == 0) && (currentMillis - delayStart >= 1500)){
            tendang();
            if (oper == true && JumlahOperan < 4){
              JumlahOperan += 1;
              oper = false;
              delayStart = currentMillis;
              c = 2;
            }
            
          }   
      }

    break;
    case 2:
      stop();
      if((currentMillis - delayStart >= 300) && (proximityValue == 1)){
        berhenti_isi();
        delayStart = currentMillis;
        c = -1;
      }
    break;

    case 11:
      stop();
      if(proximityValue == 0){
        tendang();
        delayStart = currentMillis;
      }
      if((currentMillis - delayStart >= 300) && (proximityValue == 1)){
        berhenti_isi();
      }
    break;
  }

  if (c == 200){
    emergency();
  }
}


















