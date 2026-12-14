#include <Encoder.h>
#include <SoftwareSerial.h>
#include <Wire.h>

#define tStart 52 /// tombol start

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
const int proximityPin = 40;
const int Relay_pin4 = 53; // Handling

unsigned long delayStart = 0;


void setup() {
  Wire.begin();
  Serial.begin(9600);
  pinMode(tStart, INPUT_PULLUP);
  pinMode(proximityPin, INPUT);
  setup_pin_motor();
  setup_pin_relay();
  berhenti_isi();
  setupServo(13, 12);
  servo(1, 0);
  servo(2, 40);
  delay(300);
  servo(2, 10);
}


int c = -1;

int b = 100;

int d = 100;


bool oper = true;
bool ActivatedSystem = false;
int JumlahOperan;

int angleZ;

bool wireCMPS = true;

// void loop(){
//   unsigned long currentMillis = millis();
//   int proximityValue = digitalRead(proximityPin);
//   long encoderX = myEncoderX.read();
//   long encoderZ = myEncoderZ.read();
//   if (wireCMPS)angleZ = bacaCMPS12();
//   // shoot(80);
  
//   // perbaikan();
//   // KananKiriBola(compas, currentMillis);
//   Serial.println(angleZ);
//   // KananKiriBola();
//   // stick_usb();
//   // maju_kamera();
//   // kiri_compas(compas);
  
//   // long encoderX = 10;
  
  
//   if (digitalRead(tStart) == 0 && ActivatedSystem == false){
//     ActivatedSystem = true;  
//     myEncoderX.write(0);
//     // Serial.println("Start");
//     c = 0;
//     JumlahOperan = 0;
//     reset_nilai_compas();
//     delayStart = currentMillis;
//   }

//   // handling
  
//   digitalWrite(Relay_pin4, proximityValue == 1 ? HIGH : LOW);

//   switch (c){
//     case -1:
//       perbaikan();
//     break;
//     case 0:
//       if (JumlahOperan == 4 ){
//         if(currentMillis - delayStart >= 1000){
//           isi_keras(); servo(2, 100);
//         }
        
//       }

//       else {
//         if(currentMillis - delayStart >= 1000){
//           isi_pelan();
//         }
        
//       }
//       oper = true;
//       KananKiriBola(currentMillis);
//       if(proximityValue == 0){
//         c = -2;
//         delayStart = currentMillis;
//       }
//     break;

//     case -2:
//       perbaikan();
//       if(proximityValue == 0){
//         if(currentMillis - delayStart >= 500){
//           myEncoderZ.write(0);
//           if (JumlahOperan == 4 ){c = 11;delayStart = currentMillis;}
//           else {c = 1;}
//         }
//       }
//     break;

//     case 1:
//       if (encoderZ > -1000){
//         kiri_compas();
//         delayStart = currentMillis;
//       }
    
//       else if(encoderZ <= -1000 && proximityValue == 0){
//         // perbaikan();
//         stop();
//         berhenti_isi();
//         wireCMPS = false;
//         if ((proximityValue == 0) && (currentMillis - delayStart >= 1500)){
//             tendang();
//             // if (oper == true && JumlahOperan < 4){
//             //   JumlahOperan += 1;
//             //   oper = false;
//             // }
//             c = 2;
//             delayStart = currentMillis;
//         }
//       }
     
      
//     break;

//     case 2:
//       if(currentMillis - delayStart >= 700){
//         berhenti_isi();
//         delayStart = currentMillis;
//         c = 0;
//       }
//       else{
//         tendang();
//         wireCMPS = true;
//       }
//     break;
    
//     case 3:
//       perbaikan();
//       if((currentMillis - delayStart >= 300) && (proximityValue == 1)){
//         berhenti_isi();
//         delayStart = currentMillis;
//         c = 0;
//       }
//     break;
    
//     case 11:
//       stop();
//       if(proximityValue == 0){
//         tendang();
//         delayStart = currentMillis;
//       }
//       if((currentMillis - delayStart >= 300) && (proximityValue == 1)){
//         berhenti_isi();
//       }
//     break;
//     case 20:
//       if (proximityValue == 1){
//         maju_custom();
//         delayStart = currentMillis; 
//       }

//       else if(proximityValue == 0){
//         stop();
//         if (currentMillis - delayStart >= 5000){
//           c = 21;
//         }
        
//       }

//     case 21:
//       perbaikan();
//   }

// }

void loop(){
  unsigned long currentMillis = millis();
  int proximityValue = digitalRead(proximityPin);
  long encoderX = myEncoderX.read();
  long encoderZ = myEncoderZ.read();
  // if (wireCMPS)angleZ = bacaCMPS12();
  // shoot(80);
  
  // perbaikan();
  // KananKiriBola(compas, currentMillis);
  // Serial.println(encoderZ);
  // KananKiriBola();
  // stick_usb();
  // maju_kamera();
  // kiri_compas(compas);
  
  // long encoderX = 10;
  
  
  if (digitalRead(tStart) == 0 && ActivatedSystem == false){
    ActivatedSystem = true;  
    myEncoderX.write(0);
    // Serial.println("Start");
    c = 0;
    JumlahOperan = 0;
    reset_nilai_compas();
    delayStart = currentMillis;
  }

  // handling
  
  digitalWrite(Relay_pin4, proximityValue == 1 ? HIGH : LOW);

  // switch (c){
  //   case -1:
  //     perbaikan();
  //   break;
  //   case 0:
  //     if(proximityValue == 1 ){
  //         delayStart = currentMillis;
  //         // perbaikan();
  //     }
  //     else {
  //       if(currentMillis - delayStart >= 600){
  //         c = 1;
  //         myEncoderZ.write(0);
  //       } 
  //     }
  //     isi_pelan(); servo(1, 0);
        

  //   break;
  //   case 1:
  //     if (encoderZ > -1000){
  //       // kiri_compas();
  //       _kiri();
  //       delayStart = currentMillis;
  //     }
    
  //     else if(encoderZ <= -1000 && proximityValue == 0){
  //       // perbaikan();
  //       stop();
  //       berhenti_isi();
  //       wireCMPS = false;
        
  //       delayStart = currentMillis;
  //       c = 3;
        
  //     }
     
      
  //   break;

    
  //   case 2:
  //     if ((proximityValue == 0) && (currentMillis - delayStart >= 1000)){
  //           tendang();
  //           // if (oper == true && JumlahOperan < 4){
  //           //   JumlahOperan += 1;
  //           //   oper = false;
  //           // }
  //           myEncoderZ.write(0);
  //           c = 3;
  //           delayStart = currentMillis;
  //     }
  //   break;
    
    
  //   case 3:
  //     if (encoderZ < 1000){
  //       // wireCMPS = true;
  //       // kanan_compas();
  //       _kanan();
  //       delayStart = currentMillis;
  //     }
  //     else{
  //       stop();
  //       c = 0;
  //     }
  //   break;
  // }
  
  switch (c){
    case -1:
      perbaikan();
    break;
    
    case 0:
      if(proximityValue == 1 ){
          delayStart = currentMillis;
          // perbaikan();
      }
      else {
        isi_pelan(); servo(1, 0);
        if(currentMillis - delayStart >= 1000){
          c = 1;
          myEncoderZ.write(0);
          delayStart = currentMillis;
        } 
      }
    break;

    case 1:
      tendang();
      if(currentMillis - delayStart >= 1000){
          c = 0;
          myEncoderZ.write(0);
      }
    break;
  }
  
  
  // tendang();

  // servo(2, 0);
  // delay(300);
  // servo(2, 40);
  // delay(300);

}
















