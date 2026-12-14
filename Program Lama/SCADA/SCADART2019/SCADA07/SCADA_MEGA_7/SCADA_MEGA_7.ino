
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#define center 512L
#define centery 120L

LiquidCrystal_I2C lcd(0x3F, 16, 2);
Servo tilta; //servo atas
Servo tiltb; //servo bawah

//nano && mega
int RBH  = 53;
int RK   = 51;
int goal = 52;
int command_pin = 50;
int team = 32;

//sj
int SJ = A0;
int SJ2 = A1;
int SJ1 = A2;


int cm_0 = 48;
int cm_1 = 46;
int cm_2 = 44;
int pinkanan = 24;
int pinkiri = 22;
int strategy1 = 28;
int chy = 0;
int mag = 0;
int atc = 10;

//variable PID
float kp = 0.16;
float ki = 0.00015;
float kd = 0.00015;
float t = 0.2;
int error =0;
int preferror=0;
float sum = 0;
int left = 0;
int right = 0;
float nilai_pid = 0;
int maxspeed = 100;
float outp = 0;
float outi = 0;
float outd = 0;

//waktu(millisekon)
unsigned long previousMillis = 0; 
//unsigned long previousMillis1 = 0; 
const long interval1 = 6000; 
//const long interval2 = 6000;
uint32_t LastBlockTime = 0;
//uint32_t LastBlockTime1 = 0;


int strategy2 = 0;
int count = 0;

int ax = 125;

//python to mega
int a,b,c,d;

//bebas
int kan = 0;
int kir = 0;

int x = 0;
int y = 0;
//motor
int RPWMX=3;
int LPWMX=7; 

int RPWMY=2;
int LPWMY=8;

int RPWMZ=4;
int LPWMZ=9;

int L_ENX=43;
int R_ENX=45;

int L_ENY=41;
int R_ENY=39;

int L_ENZ=47;
int R_ENZ=49;

void setup() {
  
  Serial.begin(9600);
  lcd.begin();
  lcd.backlight();

  tilta.attach(6);

  tilta.write(125);
  
  pinMode(RPWMX,OUTPUT);
  pinMode(LPWMX,OUTPUT);

  pinMode(RPWMY,OUTPUT);
  pinMode(LPWMY,OUTPUT);

  pinMode(RPWMZ,OUTPUT);
  pinMode(LPWMZ,OUTPUT);

  digitalWrite(R_ENX,HIGH);
  digitalWrite(L_ENX,HIGH);

  digitalWrite(R_ENY,HIGH);
  digitalWrite(L_ENY,HIGH);

  digitalWrite(R_ENZ,HIGH);
  digitalWrite(L_ENZ,HIGH);

  pinMode (SJ, INPUT);
  pinMode (SJ1,INPUT);
  pinMode (RBH, OUTPUT);
  pinMode (RK, OUTPUT);

  pinMode(cm_0, INPUT);
  pinMode(cm_1, INPUT);
  pinMode(cm_2, INPUT);

  pinMode(command_pin, INPUT);
  pinMode(goal,INPUT);
  pinMode(pinkanan, INPUT);
  pinMode(pinkiri, INPUT);
  pinMode(strategy1, INPUT);
  pinMode(team, INPUT);
  pinMode(atc, INPUT_PULLUP);

  digitalWrite(RK, HIGH);
  digitalWrite(RBH, HIGH);
}

void loop() {

  read_int();

  int pan = a;
  int tiltpos = b;
  int gawang = c;
  int gawangup = d;

  if(digitalRead(team) == 0){
    tiltb.write(0);
    chy = 1;
    mag = 0;
  }
  if(digitalRead(team) == 1){
    tiltb.write(180);
    chy = 0;
    mag = 1;
  }
  
  if ((digitalRead(command_pin) == 1 && digitalRead(strategy1) == 1) && digitalRead(atc) == 1){
     unsigned long currentMillis = millis();
     if (strategy2 == 0){
        analogWrite(RPWMX, 80);
        analogWrite(LPWMX, 0);
        analogWrite(RPWMY, 0);
        analogWrite(LPWMY, 97);
        analogWrite(RPWMZ, 20);
        analogWrite(LPWMZ, 0);
        if (currentMillis - previousMillis >= interval1) {
           previousMillis = millis(); 
           strategy2 = 1;
        }
     }
   
     if (strategy2 == 1){
        analogWrite(RPWMX, 0);
        analogWrite(LPWMX, 0);
        analogWrite(RPWMY, 0);
        analogWrite(LPWMY, 0);
        analogWrite(RPWMZ, 0);
        analogWrite(LPWMZ, 0);
        strategy2 = 2;
     }
  }

  if ((digitalRead(command_pin) == 1 && digitalRead(atc) == 1) && (strategy2 == 2 || digitalRead(strategy1) == 0)) {
     if (pan != 0 && digitalRead (SJ) == 1) {
        
        if (digitalRead(goal)== 1 && count == 0){       
        
        LastBlockTime = millis();
       
        digitalWrite (RBH, LOW);
        digitalWrite(RK, HIGH);

        int pos = map(tiltpos, 0, 96, 80, 160);
        int32_t errory = centery - pos;
        int KP = ax;
        int32_t KD = (errory + (errory * KP))>>10;
        int upy = constrain(KP + KD, 95, 160);
        int downy = constrain(KP - KD, 95, 160);
        ax = upy;
        tilta.write(upy); 

        int32_t pan1 = map(pan, 0, 128, 0, 1024); 
        int32_t errorx = center - pan1; 

           if ((pan1 >= center-50 && pan1 <= center+50) && (tiltpos <= 70)){
//            pid();
              digitalWrite(RBH, HIGH);
              analogWrite(RPWMX, 0);
              analogWrite(LPWMX, 0);
              analogWrite(LPWMY, 0);
              analogWrite(RPWMY, 0);
              analogWrite(LPWMZ, 0);
              analogWrite(RPWMZ, 0);       
           }
           if (pan1 < center-50 && tiltpos <= 70){
//            pid();
              digitalWrite(RBH, HIGH);
              analogWrite(RPWMX, 0);
              analogWrite(LPWMX, 47);
              analogWrite(LPWMY, 40);
              analogWrite(RPWMY, 0);
              analogWrite(LPWMZ, 0);
              analogWrite(RPWMZ, 80);       
           }
           if (pan1 > center+50 && tiltpos <= 70){
//            pid();
              digitalWrite(RBH, HIGH);
              analogWrite(RPWMX, 40);
              analogWrite(LPWMX, 0);
              analogWrite(LPWMY, 0);
              analogWrite(RPWMY, 47);
              analogWrite(LPWMZ, 80);
              analogWrite(RPWMZ, 0);       
           }
        }
           if (tiltpos > 70){
              pid();
              digitalWrite(RBH, LOW);
              analogWrite(RPWMX, left);
              analogWrite(LPWMX, 0);
              analogWrite(LPWMY, right);
              analogWrite(RPWMY, 0);
              analogWrite(LPWMZ, 0);
              analogWrite(RPWMZ, 0);       
           }
     }
           if (digitalRead(SJ1) == 0){
              analogWrite(RPWMX, 0);
              analogWrite(LPWMX, 47);
              analogWrite(LPWMY, 40);
              analogWrite(RPWMY, 0);
              analogWrite(LPWMZ, 0);
              analogWrite(RPWMZ, 80);  
           }
           if (digitalRead(SJ2) == 0){
              analogWrite(RPWMX, 40);
              analogWrite(LPWMX, 0);
              analogWrite(LPWMY, 0);
              analogWrite(RPWMY, 47);
              analogWrite(LPWMZ, 80);
              analogWrite(RPWMZ, 0);  
           }
 }

 if (digitalRead(command_pin) == 1 && (digitalRead(atc) == 0  || digitalRead(goal) == 0)) {
    if (pan != 0 && digitalRead (SJ) == 1) {
       
       LastBlockTime = millis();
       
       digitalWrite (RBH, LOW);
       digitalWrite(RK, HIGH);

       int pos = map(tiltpos, 0, 96, 80, 160);
       int32_t errory = centery - pos;
       int KP = ax;
       int32_t KD = (errory + (errory * KP))>>10;
       int upy = constrain(KP + KD, 95, 160);
       int downy = constrain(KP - KD, 95, 160);
       ax = upy;
       tilta.write(upy);
       pid();
       digitalWrite(RBH, LOW);
       analogWrite(RPWMX, left);
       analogWrite(LPWMX, 0);
       analogWrite(LPWMY, right);
       analogWrite(RPWMY, 0);
       analogWrite(LPWMZ, 0);
       analogWrite(RPWMZ, 0);

       if (digitalRead(SJ1) == 0){
          analogWrite(RPWMX, 0);
          analogWrite(LPWMX, 47);
          analogWrite(LPWMY, 40);
          analogWrite(RPWMY, 0);
          analogWrite(LPWMZ, 0);
          analogWrite(RPWMZ, 80);  
       }
       if (digitalRead(SJ2) == 0){
          analogWrite(RPWMX, 40);
          analogWrite(LPWMX, 0);
          analogWrite(LPWMY, 0);
          analogWrite(RPWMY, 47);
          analogWrite(LPWMZ, 80);
          analogWrite(RPWMZ, 0);  
      }
    }
    if (digitalRead (SJ) == 0){
       tilta.write(125);
       ax = 125;
       digitalWrite(RBH, LOW); 
       analogWrite(RPWMX, 0);
       analogWrite(LPWMX, 0);
       analogWrite(LPWMY, 0);
       analogWrite(RPWMY, 0);
       analogWrite(LPWMZ, 0);
       analogWrite(RPWMZ, 0);
       count = 1; 
      
       if (millis() - LastBlockTime > 1500){
          digitalWrite(RBH, LOW);
          if (digitalRead(pinkanan)==1 && digitalRead(pinkiri)==0 ){
             kan = 1;
             kir = 0;
//           pwm(20,0,10,0,0,60);
             digitalWrite(R_ENZ,LOW);
             digitalWrite(L_ENZ,LOW);
             analogWrite(RPWMX, 40);
             analogWrite(LPWMX, 0);
             analogWrite(LPWMY, 0);
             analogWrite(RPWMY, 25);
             analogWrite(LPWMZ, 0);
             analogWrite(RPWMZ, 0); 
          }
          if (digitalRead(pinkiri)==1 && digitalRead(pinkanan)==0 ){
             kir = 1;
             kan = 0;
//           pwm(10,0,20,0,60,0);
             digitalWrite(R_ENZ,LOW);
             digitalWrite(L_ENZ,LOW);
             analogWrite(RPWMX, 0);
             analogWrite(LPWMX, 25);
             analogWrite(LPWMY, 40);
             analogWrite(RPWMY, 0);
             analogWrite(LPWMZ, 0);
             analogWrite(RPWMZ, 0); 
          }
          if (digitalRead(SJ1) == 0){
             analogWrite(RPWMX, 0);
             analogWrite(LPWMX, 47);
             analogWrite(LPWMY, 40);
             analogWrite(RPWMY, 0);
             analogWrite(LPWMZ, 0);
             analogWrite(RPWMZ, 80);  
          }
          if (digitalRead(SJ2) == 0){
             analogWrite(RPWMX, 40);
             analogWrite(LPWMX, 0);
             analogWrite(LPWMY, 0);
             analogWrite(RPWMY, 47);
             analogWrite(LPWMZ, 80);
             analogWrite(RPWMZ, 0);  
          }
          if (digitalRead(goal) == 1 && kan == 1){
             digitalWrite(R_ENZ,LOW);
             digitalWrite(L_ENZ,LOW);
             analogWrite(RPWMX, 40);
             analogWrite(LPWMX, 0);
             analogWrite(LPWMY, 0);
             analogWrite(RPWMY, 25);
             analogWrite(LPWMZ, 0);
             analogWrite(RPWMZ, 0); 
          }          
          if (digitalRead(goal) == 1 && kir == 1){
             digitalWrite(R_ENZ,LOW);
             digitalWrite(L_ENZ,LOW);
             analogWrite(RPWMX, 0);
             analogWrite(LPWMX, 25);
             analogWrite(LPWMY, 40);
             analogWrite(RPWMY, 0);
             analogWrite(LPWMZ, 0);
             analogWrite(RPWMZ, 0); 
          }
          if (digitalRead(goal) == 1 && gawang != 0){
             if (gawang < 64){
             digitalWrite(R_ENZ,HIGH);
             digitalWrite(L_ENZ,HIGH);
//                analogWrite(RPWMX, 30);
//                analogWrite(LPWMY, 20);
                analogWrite(LPWMZ, 50);
             }
          
            if (gawang > 64){
             digitalWrite(R_ENZ,HIGH);
             digitalWrite(L_ENZ,HIGH);
//               analogWrite(RPWMX, 20);
//               analogWrite(LPWMY, 30);
               analogWrite(RPWMZ, 50); 
            }
          
            if (gawang > 60 && gawang < 68 ){
               digitalWrite(RBH, HIGH);
               digitalWrite(RK, LOW);
            }                    
          }
       }
     }
   }
     
   if (pan == 0 && digitalRead (SJ) == 1){
      tilta.write(125);
      ax = 125;
      if (preferror < 0){
  //     pwm(30,0,30,0,30,0);
         analogWrite(RPWMX, 0);
         analogWrite(LPWMX, 27);
         analogWrite(RPWMY, 0);
         analogWrite(LPWMY, 27);
         analogWrite(RPWMZ, 0);
         analogWrite(LPWMZ, 27);
      }
      else if (preferror > 0){
  //     pwm(0,30,0,30,0,30);
         analogWrite(RPWMX, 27);
         analogWrite(LPWMX, 0);
         analogWrite(RPWMY, 27);
         analogWrite(LPWMY, 0);
         analogWrite(RPWMZ, 27);
         analogWrite(LPWMZ, 0);
      }
   } 

if (digitalRead(command_pin) == 0){
   digitalWrite(RBH, HIGH);
   digitalWrite(RK, HIGH);
   tilta.write(125);
// pwm(0,0,0,0,0,0);
   analogWrite(RPWMX, 0);
   analogWrite(LPWMX, 0);
   analogWrite(LPWMY, 0);
   analogWrite(RPWMY, 0);
   analogWrite(LPWMZ, 0);
   analogWrite(RPWMZ, 0);
   strategy2 = 0;
   count = 0;
   ax = 125;
   kan = 0;
   kir = 0;

//SERONG  
  if(digitalRead(cm_2) == 1 && digitalRead(cm_1) == 1 && digitalRead(cm_0) == 1){

      analogWrite(RPWMX, 80);
      analogWrite(LPWMX, 0);
      analogWrite(RPWMY, 0);
      analogWrite(LPWMY, 107);
      analogWrite(RPWMZ, 30);
      analogWrite(LPWMZ, 0);
   }

  //BERHENTI
  if(digitalRead(cm_2) == 0 && digitalRead(cm_1) == 0 && digitalRead(cm_0) == 0){
//    pwm(0,0,0,0,0,0);
    analogWrite(RPWMX, 0);
    analogWrite(LPWMX, 0);
    analogWrite(LPWMY, 0);
    analogWrite(RPWMY, 0);
    analogWrite(LPWMZ, 0);
    analogWrite(RPWMZ, 0);
  }

  //MAJU
  if(digitalRead(cm_2) == 0 && digitalRead(cm_1) == 0 && digitalRead(cm_0) == 1){
  //  pwm(80,0,80,0,0,0);
    analogWrite(RPWMX, 120);
    analogWrite(LPWMX, 0);
    analogWrite(LPWMY, 120);
    analogWrite(RPWMY, 0);
    analogWrite(LPWMZ, 0);
    analogWrite(RPWMZ, 0);
  }

  //MUNDUR
  if(digitalRead(cm_2) == 0 && digitalRead(cm_1) == 1 && digitalRead(cm_0) == 0){
   // pwm(0,80,0,80,0,0);
    analogWrite(RPWMX, 0);
    analogWrite(LPWMX, 100);
    analogWrite(LPWMY, 0);
    analogWrite(RPWMY, 100);
    analogWrite(LPWMZ, 0);
    analogWrite(RPWMZ, 0);   
   }

  //KIRI
  if(digitalRead(cm_2) == 1 && digitalRead(cm_1) == 0 && digitalRead(cm_0) == 1){
  //  pwm(0,50,0,50,100,0);
    analogWrite(RPWMX, 0);
    analogWrite(LPWMX, 47);
    analogWrite(LPWMY, 40);
    analogWrite(RPWMY, 0);
    analogWrite(LPWMZ, 0);
    analogWrite(RPWMZ, 80);   

  }

  //KANAN
  if(digitalRead(cm_2) == 1 && digitalRead(cm_1) == 1 && digitalRead(cm_0) == 0){
   // pwm(50,0,50,0,0,100);
          analogWrite(RPWMX, 40);
          analogWrite(LPWMX, 0);
          analogWrite(LPWMY, 0);
          analogWrite(RPWMY, 47);
          analogWrite(LPWMZ, 80);
          analogWrite(RPWMZ, 0); 
  }

  //PUTAR_KIRI
  if(digitalRead(cm_2) == 0 && digitalRead(cm_1) == 1 && digitalRead(cm_0) == 1){
  //  pwm(0,30,0,30,0,30);
    analogWrite(LPWMX, 30);
    analogWrite(LPWMY, 30);
    analogWrite(LPWMZ, 30);  
  }

  //PUTAR_KANAN
  if(digitalRead(cm_2) == 1 && digitalRead(cm_1) == 0 && digitalRead(cm_0) == 0){
   // pwm(30,0,30,0,30,0);
    analogWrite(RPWMX, 30);
    analogWrite(RPWMY, 30);
    analogWrite(RPWMZ, 30);
  }
 }
  lcd.setCursor(0,0);
  lcd.print(digitalRead(command_pin));
  lcd.setCursor(2,0);
  lcd.print(digitalRead(goal));
  lcd.setCursor(4,0);
  lcd.print(digitalRead(pinkanan));
  lcd.setCursor(6,0);
  lcd.print(digitalRead(pinkiri));
  lcd.setCursor(14,0);
  lcd.print(pan);

  lcd.setCursor(0,1);
  lcd.print("C:");
  lcd.setCursor(1,1);
  lcd.print(chy);
  lcd.setCursor(3,1);
  lcd.print("M:");
  lcd.setCursor(4,1);
  lcd.print(mag);
  
  lcd.setCursor(6,1);
  lcd.print(digitalRead(strategy1)); 
  lcd.setCursor(8,1);
  lcd.print(strategy2);
  lcd.setCursor(10,1);
  lcd.print(digitalRead(atc));
  lcd.setCursor(12,1);
  lcd.print(kir);
  lcd.setCursor(14,1);
  lcd.print(kan);  
  }

void pid() {
  read_int();
  int pan = a;
  int32_t pan1 = map(pan, 0, 128, 0, 1024); //1024
  error = center - pan1;
  //if (error <= 5 && error >= -5){
    //error = 0;
  //}
  outp = kp*error;
  sum = sum+error;
  if (error == 0){
    sum = 0;
  }

  outi = ki*t*sum;
  outd = kd*(error-preferror)*(1/t);
  preferror = error;
  nilai_pid = outp+outi+outd;
  left = maxspeed-nilai_pid;
  right = maxspeed+nilai_pid;
  
  if (left > maxspeed ) {
    left = maxspeed;
  }
  
  if (left < 0 ) {
    left = 0 ;
  }

  if (right > maxspeed) {
    right = maxspeed;
  }

    if (right < 0 ) {
    right = 0;
   }
//analogWrite(RPWMX,left);
//analogWrite(LPWMX, 0);
//analogWrite(LPWMY,right);
//analogWrite(RPWMY, 0);
//analogWrite(LPWMZ, 0);
//analogWrite(RPWMZ, 0);
}

void pwm(int XA, int XB, int YA, int YB, int ZA, int ZB)
{
  analogWrite(LPWMX, XA);
  analogWrite(RPWMX, XB);

  analogWrite(LPWMY, YA);
  analogWrite(RPWMY, YB);

  analogWrite(LPWMZ, ZA);
  analogWrite(RPWMZ, ZB);
}


int32_t read_int()
{
  uint32_t data[4];
  for (int i = 0; i < 4; i++) {
    while (!Serial.available());
    data[i] = Serial.read();
  }
  
  a = data[0];
  b = data[1];
  c = data[2];
  d = data[3];
}
