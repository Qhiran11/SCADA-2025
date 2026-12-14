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

Encoder myEncoderZ(2, 3);
Encoder myEncoderX(19, 18);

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
  // setup_compas();
  // setupmpu();
  pinMode(proximityPin, INPUT);
  
  setupServo(13, 12);
  servo(2, 10);
  servo(1, 0);

  setup_pin_relay();
}


int c = 100;

int b = 100;

int d = 100;




bool ActivatedSystem = false;
int JumlahOperan;

void loop(){
  // KananKiriBola();
  // stick_usb();
  // maju_kamera();
  // kiri_compas();
  long encoderX = myEncoderX.read();
  // long encoderX = 10;
  // Serial.print("AngleZ: "); Serial.println(angleZ);
  unsigned long currentMillis = millis();
  // Serial.println(encoderX);
  
  if (digitalRead(tStart) == 0 && ActivatedSystem == false){
    ActivatedSystem = true;  
    myEncoderX.write(0);
    reset_nilai_compas();
    // c = -1;
    delayStart = currentMillis;
  }

  // handling
  int proximityValue = digitalRead(proximityPin);
  digitalWrite(Relay_pin4, proximityValue == 1 ? HIGH : LOW);

  switch (c){
    case -1:
      KananKiriBola();
      digitalWrite(Relay_pin1, HIGH);
      // digitalWrite(Relay_pin2, LOW);
      digitalWrite(Relay_pin3, HIGH);
      
      if(currentMillis - delayStart >= 3000){
        delayStart = currentMillis;
        digitalWrite(Relay_pin1, HIGH);
        digitalWrite(Relay_pin2, HIGH);
        digitalWrite(Relay_pin3, HIGH);
        c = 0;
        
      }
    break;
    
    case 0:
      if (proximityValue == 1){
        KananKiriBola();
      }

      else if(proximityValue == 0){
        stop();
        delayStart = currentMillis;
        myEncoderZ.write(0);
        c = 2;
      }
      if ((proximityValue == 1) && (currentMillis - delayStart >= 1500)){
        digitalWrite(Relay_pin1, HIGH);
        digitalWrite(Relay_pin2, HIGH);
        digitalWrite(Relay_pin3, HIGH);
      }

    break;
    
    case 1:
      if(encoderX < 3000 && (currentMillis - delayStart >= 700)){
        kanan_compas();
        delayStart = currentMillis;
      }
    
      else if(encoderX >= 3000 && (proximityValue == 0)){
        
        stop();
        if(currentMillis - delayStart >= 1500){        
          digitalWrite(Relay_pin1, LOW);
          digitalWrite(Relay_pin2, HIGH);
          digitalWrite(Relay_pin3, HIGH);
          delayStart = currentMillis;
          
        }
        
      }
      if (proximityValue == 1){

        KananKiriBola();
        digitalWrite(Relay_pin1, HIGH);
        digitalWrite(Relay_pin2, HIGH);
        digitalWrite(Relay_pin3, HIGH);
        if (currentMillis - delayStart >= 700){
          c = -1;
          }
          
      }
    break;

    case 2:
      if((currentMillis - delayStart >= 1000) && (proximityValue == 0)){  
        stop();
        digitalWrite(Relay_pin1, LOW);
        digitalWrite(Relay_pin2, HIGH);
        digitalWrite(Relay_pin3, HIGH);
      }
      if(proximityValue == 1){  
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
        c = -1;
        
      }
    break;
    case 4:
      JumlahOperan += 1;
      if (JumlahOperan == 4){
        digitalWrite(Relay_pin2, HIGH);
        digitalWrite(Relay_pin3, HIGH);
         c = 100;
         d = -1;
         delayStart = currentMillis;
      }
      else{
        c = -1;
      }
      break;
  }


  switch (b){
    case -1:
      int cek_perbaikan = perbaikan();
      if (cek_perbaikan == 1){
        b = 0;
      }
      break;
    
    case 0:
      cari_bola();
    
    

  }

  // switch (d) {
  //   case -1:
      
  //     if ((proximityValue == 0) && (currentMillis - delayStart >= 1000)) {
  //       digitalWrite(Relay_pin1, HIGH);
  //       digitalWrite(Relay_pin2, LOW);
  //       d = 0;
  //       delayStart = currentMillis;
  //     }
  //     break;
  //   case 0:
  //     if (currentMillis - delayStart >= 3000) {
  //       digitalWrite(Relay_pin2, HIGH);
  //       d = 1;
  //       delayStart = currentMillis;
  //     }
  //     break;

  //   case 1:
  //     digitalWrite(Relay_pin2, HIGH);
  //     digitalWrite(Relay_pin3, HIGH);

  //     if(angleZ > 90 && angleZ <= 270){
  //       putar_kiri();  
  //     }

  //     if(angleZ == 90 && currentMillis - delayStart >= 3000){
  //       delayStart = currentMillis;
  //       digitalWrite(Relay_pin1, LOW);
  //       digitalWrite(Relay_pin2, HIGH);
  //       digitalWrite(Relay_pin3, HIGH);

        
  //       // JumlahOperan = 0;
  //       d = 100;
  //       stop();
  //       ActivatedSystem = false;
  //       c = 100;
  //     }
  //     if((angleZ >= 0 && angleZ < 90) || angleZ > 270){
  //       putar_kanan();
  //     }
  //     break;
  // }



}
















