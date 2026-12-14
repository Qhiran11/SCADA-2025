#include <Encoder.h>
#include <SoftwareSerial.h>
#include <Wire.h>

#define CMPS12_ADDRESS 0x60 // Alamat I2C CMPS12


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

Encoder myEncoderX(2, 3);
Encoder myEncoderZ(19, 18);

//penendang
const int Relay_pin1 = 47;
const int Relay_pin2 = 49;
const int Relay_pin3 = 51;

//koordinat dari python
int16_t sumbuX = 0;
int16_t sumbuY = 0;

// handling
const int proximityPin = 52;
const int Relay_pin4 = 53; // Handling

unsigned long delayStart = 0;


void setup() {

  pinMode(tStart, INPUT_PULLUP);
  Serial.begin(9600);
  setup_compas();
  // setupmpu();
  pinMode(proximityPin, INPUT);
  

  setup_pin_relay();
}

bool ActivatedSystem = false;
int c = 100;

void loop() {
  int angleZ = bacaCMPS12(); // Baca sudut yaw dari CMPS12
  unsigned long currentMillis = millis();
  int proximityValue = digitalRead(proximityPin);


  if (digitalRead(tStart) == 0 && ActivatedSystem == false){
    ActivatedSystem = true;  
    c = -1; 
    delayStart = currentMillis;
  }

  digitalWrite(Relay_pin4, proximityValue == 1 ? HIGH : LOW);

  switch (c){
    case -1:
      
      if(angleZ > 90 && angleZ <= 270){
        putar_kiri();  
      }
      if(angleZ == 90 && currentMillis - delayStart >= 1500){
        delayStart = currentMillis;
        c = 0;
        stop();
      }
      if((angleZ >= 0 && angleZ < 90) || angleZ > 270){
        putar_kanan();
      }
    break;
    
    case 0:
      stop();
      if(proximityValue == 0){
        digitalWrite(Relay_pin1, HIGH);
        digitalWrite(Relay_pin2, LOW);
        digitalWrite(Relay_pin3, HIGH);
        delayStart = currentMillis;

        c = 1;
      }
      if ((proximityValue == 1) && (currentMillis - delayStart >= 3000)){
        digitalWrite(Relay_pin1, HIGH);
        digitalWrite(Relay_pin2, HIGH);
        digitalWrite(Relay_pin3, HIGH);
      }
    break;
    
    case 1:
      Serial.println(c);
      if((currentMillis - delayStart >= 3000) && (proximityValue == 0)){
        delayStart = currentMillis;
        stop();
        digitalWrite(Relay_pin1, HIGH);
        digitalWrite(Relay_pin2, HIGH);
        digitalWrite(Relay_pin3, HIGH);
        
         c = 2;
        
      }
    break;

    case 2:
      Serial.println(c);
      if((currentMillis - delayStart >= 1500) && (proximityValue == 0)){
        stop();
        delayStart = currentMillis;
        digitalWrite(Relay_pin1, LOW);
        digitalWrite(Relay_pin2, HIGH);
        digitalWrite(Relay_pin3, HIGH);
        
         c = 3;
      }
    break;

    case 3:
      if((currentMillis - delayStart >= 500) && (proximityValue == 1)){
        c = 4;
      }
    break;

    case 4:
      if(angleZ > 180){
        putar_kanan();  
      }
      if(angleZ == 0 && currentMillis - delayStart >= 3000){
        delayStart = currentMillis;
        digitalWrite(Relay_pin1, HIGH);
        digitalWrite(Relay_pin2, HIGH);
        digitalWrite(Relay_pin3, HIGH);
        stop();
        ActivatedSystem = false;
        c = 100;
      }
      if(angleZ > 0 && angleZ <= 180){
        putar_kiri();
      }
      break;
  }

}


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



// relay(47, 49, 51, 53);

void setup_pin_relay() {
  pinMode(Relay_pin1, OUTPUT);
  pinMode(Relay_pin2, OUTPUT);
  pinMode(Relay_pin3, OUTPUT);
  pinMode(Relay_pin4, OUTPUT);
 
  digitalWrite(Relay_pin1, HIGH);
  digitalWrite(Relay_pin2, HIGH);
  digitalWrite(Relay_pin3, HIGH);
  digitalWrite(Relay_pin4, HIGH); 
}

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
    digitalWrite(r_enz, HIGH);
    digitalWrite(l_enz, HIGH);

    pinMode(r_enz, OUTPUT);
    pinMode(l_enz, OUTPUT);
    pinMode(r_pwmz, OUTPUT);
    pinMode(l_pwmz, OUTPUT);
}

