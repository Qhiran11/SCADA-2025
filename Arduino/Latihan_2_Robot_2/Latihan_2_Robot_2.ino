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

int16_t sumbuX = 0;
int16_t sumbuY = 0;


// handling
const int proximityPin = 52;
const int Relay_pin4 = 53;

unsigned long delayStart = 0;

void setup() {

  pinMode(tStart, INPUT_PULLUP);
  Serial.begin(9600);
  setup_compas();

  // setupmpu();

  pinMode(proximityPin, INPUT);
  
  setupServo(13, 12);
  servo(2, 20);
  servo(1, 0);

  setup_pin_relay();

}

int tes = -1;
int c = 100;
int d = 100;

// void loop() {
//   // unsigned long currentMillis = millis();
//   // bacaCMPS12();
//   long encoderX = myEncoderX.read(); // Baca nilai encoder
//   long encoderZ = myEncoderZ.read(); // Baca nilai encoder
//   // Serial.println(encoderZ);
//   // Serial.println(encoderX);
  

//   // if (encoderZ <= -5000)kanan_compas();
//   // if(encoderZ >= 5000)kiri_compas();
  
//   // cari_bola();
//   // cari_bola();
//   // Proximity();
//   // maju();
//   // maju_compas();
//   // mundur_compas();
//   // kanan_compas();
//   // kiri_compas();
//   // bacaCMPS12();
//   stick_usb();
    
  

// }
bool ActivatedSystem = false;
int JumlahOperan;
int q = 3000;

void loop(){
  
  // int angleZ = bacaCMPS12(); // Baca sudut yaw dari CMPS12
  // _kiri();
  unsigned long currentMillis = millis();
  int proximityValue = digitalRead(proximityPin);
  
  // cari_bola();
  // stick_usb();
  // KananKiriBola();

  if (digitalRead(tStart) == 0 && ActivatedSystem == false){
    ActivatedSystem = true;  
    Serial.println(c);
    c = -1; 
    delayStart = currentMillis;
  }

  digitalWrite(Relay_pin4, proximityValue == 1 ? HIGH : LOW);

  // switch (c){
  //   case -1:
  //     _kanan();
      
  //     if(currentMillis - delayStart >= q){
  //       delayStart = currentMillis;
  //       c = 0;
        
  //     }
  //   break;
    
  //   case 0:
  //     Serial.println(c);
  //     _maju();
  //     if(currentMillis - delayStart >= q){
  //       delayStart = currentMillis;
  //       c = 1;
        
  //     }
  //   break;
    
  //   case 1:
  //     Serial.println(c);
  //     _kiri();
  //     if(currentMillis - delayStart >= q){
  //       delayStart = currentMillis;
  //       c = 2;
        
  //     }
  //   break;

  //   case 2:
  //     Serial.println(c);
  //     _mundur();
  //     if(currentMillis - delayStart >= q){
  //       delayStart = currentMillis;
  //       c = -1;
        
  //     }
  //   break;
  // }

  switch (c){
    case -1:
      KananKiriBola();
      digitalWrite(Relay_pin1, HIGH);
      digitalWrite(Relay_pin2, HIGH);
      digitalWrite(Relay_pin3, LOW);
      
      if(currentMillis - delayStart >= 3000){
        delayStart = currentMillis;
        c = 0;
        
      }
    break;
    
    case 0:
      
      KananKiriBola();
      if((proximityValue == 0) && (currentMillis - delayStart >= 1500)){
        stop();
        digitalWrite(Relay_pin1, HIGH);
        digitalWrite(Relay_pin2, HIGH);
        digitalWrite(Relay_pin3, HIGH);
        delayStart = currentMillis;

        c = 1;
      }
      if ((proximityValue == 1) && (currentMillis - delayStart >= 1500)){
        KananKiriBola();
        digitalWrite(Relay_pin1, HIGH);
        digitalWrite(Relay_pin2, HIGH);
        digitalWrite(Relay_pin3, HIGH);
      }
    break;

    case 1:
      
      if((currentMillis - delayStart >= 1500) && (proximityValue == 0)){
        stop();
        digitalWrite(Relay_pin1, LOW);
        digitalWrite(Relay_pin2, HIGH);
        digitalWrite(Relay_pin3, HIGH);
        delayStart = currentMillis;
        c = 2;
      }

    break;
    case 2:

      if((currentMillis - delayStart >= 500) && (proximityValue == 1)){
        stop(); 
        digitalWrite(Relay_pin1, HIGH);
        digitalWrite(Relay_pin2, HIGH);
        digitalWrite(Relay_pin3, HIGH);
        delayStart = currentMillis;
         c = 3;
      }
    break;

    case 3:
      if((currentMillis - delayStart >= 500) && (proximityValue == 1)){
        digitalWrite(Relay_pin1, HIGH);
        digitalWrite(Relay_pin2, HIGH);
        digitalWrite(Relay_pin3, HIGH);
         c = -1;
      }
    break;


    case 4:
      JumlahOperan += 1;
      if (JumlahOperan == 4){
        digitalWrite(Relay_pin1, HIGH);
        digitalWrite(Relay_pin2, HIGH);
        digitalWrite(Relay_pin3, HIGH);
         c = 3;
        //  d = -1;
         delayStart = currentMillis;
         stop();
      }
      else{
        c = -1;
      }
      break;

      case 5:
      stop();
      digitalWrite(Relay_pin1, HIGH);
      digitalWrite(Relay_pin2, HIGH);
      digitalWrite(Relay_pin3, HIGH);
      c = 100;
      break;
  }





  // switch (d) {
  //   case -1:
  //     Serial.println(d);
  //     if ((proximityValue == 0) && (currentMillis - delayStart >= 1000)) {
  //       digitalWrite(Relay_pin1, HIGH);
  //       digitalWrite(Relay_pin2, LOW);
  //       d = 0;
  //       delayStart = currentMillis;
  //     }
  //     break;
  //   case 0:
  //     bacaCMPS12();
  //     if (currentMillis - delayStart >= 3000) {
  //       Serial.println(d);
  //       digitalWrite(Relay_pin2, HIGH);
  //       d = 1;
  //       delayStart = currentMillis;
  //     }
  //     break;

  //   case 1:
  //     digitalWrite(Relay_pin1, HIGH);
  //     digitalWrite(Relay_pin2, HIGH);
  //     digitalWrite(Relay_pin3, HIGH);

  //     if(angleZ > 90 && angleZ <= 270){
  //       putar_kiri();  
  //     }

  //     if(angleZ == 90 && currentMillis - delayStart >= 3000){
  //       delayStart = currentMillis;
  //       digitalWrite(Relay_pin1, HIGH);
  //       digitalWrite(Relay_pin2, HIGH);
  //       digitalWrite(Relay_pin3, HIGH);

  //       digitalWrite(Relay_pin1, LOW);
  //       JumlahOperan = 0;
  //       d = 100;
  //       stop();
  //       ActivatedSystem = false;
  //       c = 100;
  //     }
  //     if((angleZ >= 0 && angleZ < 90) || angleZ > 270){
  //       putar_kanan();
  //     }
  //     break;
  //   }
}


















