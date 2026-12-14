#include <Encoder.h>
#include <SoftwareSerial.h>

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
  
  setupServo(13, 12);
  servo(2, 10);
  servo(1, 0);

  setup_pin_relay();
}

int tes = -1;
int c = 100;
bool d = false;

// void loop() {
  
//   long encoderX = myEncoderX.read(); // Baca nilai encoder
//   long encoderZ = myEncoderZ.read(); // Baca nilai encoder
//   int proximityValue = digitalRead(proximityPin);
//   // Serial.println(encoderZ);
//   // Serial.println(encoderX);
//   // KananKiriBola();
//   // cari_bola();
//   // Proximity();
//   // maju();
//   // maju_compas();
//   // mundur_compas();
//   // kanan_compas();
//   // maju_kamera();
  
//   // if (proximityValue == 0){
//   //    digitalWrite(Relay_pin4, LOW);
//   //   //  delay(500);
//   //   //  kiri_compas();
//   // }
//   // if (proximityValue == 1){
//   //   digitalWrite(Relay_pin4, HIGH);
//   // } 
//   // kiri_compas();
  
//   // bacaCMPS12();
//   // stick_usb();
    
//   // putar_kanan();
//   // putar_kiri();

//   // switch (tes){
//   //   case -1:
//   //   kiri_compas();
//   //     if (encoderZ <= -4000){
//   //       kanan_compas();
//   //       tes = 0;
//   //     }
//   //   break;

//   //   case 0:
//   //     kanan_compas();
//   //     if (encoderZ >= 40){
//   //       kiri_compas();
//   //       tes = -1;
//   //     }
//   //   break;

//   // }

// }

bool ActivatedSystem = false;

void loop(){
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
      KananKiriBola();
      Serial.println(c);
      digitalWrite(Relay_pin1, HIGH);
      digitalWrite(Relay_pin2, LOW);
      digitalWrite(Relay_pin3, HIGH);
      
      if(currentMillis - delayStart >= 1500){
        delayStart = currentMillis;
        c = 0;
        
      }
    break;
    
    case 0:
      Serial.println(c);
      KananKiriBola();
      if(proximityValue == 0){
        digitalWrite(Relay_pin1, HIGH);
        digitalWrite(Relay_pin2, LOW);
        digitalWrite(Relay_pin3, HIGH);
        delayStart = currentMillis;

        c = 1;
      }
      if ((proximityValue == 1) && (currentMillis - delayStart >= 1500)){
        digitalWrite(Relay_pin1, HIGH);
        digitalWrite(Relay_pin2, HIGH);
        digitalWrite(Relay_pin3, HIGH);
      }
    break;
    
    case 1:
      Serial.println(c);
      if((currentMillis - delayStart >= 1500) && (proximityValue == 0)){
        delayStart = currentMillis;
        stop();
        digitalWrite(Relay_pin1, HIGH);
        digitalWrite(Relay_pin2, HIGH);
        digitalWrite(Relay_pin3, HIGH);
        
         c = 2;
        
      }
      else if (proximityValue == 1){
        KananKiriBola();
      }
    break;

    case 2:
      Serial.println(c);
      if((currentMillis - delayStart >= 1500) && (proximityValue == 0)){
        stop();
        digitalWrite(Relay_pin1, LOW);
        digitalWrite(Relay_pin2, HIGH);
        digitalWrite(Relay_pin3, HIGH);
        
         c = 3;
      }
    break;

    case 3:
      Serial.println(c);
      KananKiriBola();
      if((currentMillis - delayStart >= 500) && (proximityValue == 1)){
        c = -1;
        
      }
    break;  
  }
}
















