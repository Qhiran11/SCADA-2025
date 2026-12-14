#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#define center 534L //496L
#define centerx 541L
#define centery 50L

LiquidCrystal_I2C lcd(0x3F, 16, 2);
Servo tilta; //servo atas
Servo tiltb; //servo kompas

//nano && mega //28 //30
int RBH  = 53;
int RK   = 51;
int RKL  = 9;
int db   = 22;
int kof = 0;
int chyan = 30;
int magenta = 28;

int count = 0;
int count1 = 0;
int count2 = 0;
int count3 = 0;

int command_pin = 36;
int goal = 38;

int cm_0 = 46;
int cm_1 = 48;
int cm_2 = 50;

int pinkanan = 42;
int pinkiri = 44;

//variable PID motor
float kp = 0.2;
float ki = 0.0011; //0.0011
float kd = 0.035;
float t = 0.3;
int error =0;
int preferror=0;
float sum = 0;
int left = 0;
int right = 0;
float nilai_pid = 0;
int maxspeed = 80;
float outp = 0;
float outi = 0;
float outd = 0;

//variable PID gawang
int errorg =0;
int preferrorg=0;
float sumg = 0;
int leftg = 0;
int rightg = 0;
float nilai_pidg = 0;
int maxspeedg = 50;
float outpg = 0;
float outig = 0;
float outdg = 0;

//waktu(millisekon)
unsigned long previousMillis = 0; 
const long interval1 = 1500; 
const long interval2 = 1000;
uint32_t LastBlockTime = 0;
uint32_t LastBlockTime1 = 0;


//python to mega
int a,b,c,d;

//sensor jarak
int kan = A0;
int kir = A1;
int SJ  = A2;
int kir1 = A3;
int kan1 = A4;
int bel  = 12;

//motor
int PWMX = 3;
int XA   = 43;
int XB   = 45;

int PWMZ1 = 4;
int PWMZ2 = 10;
int ZA   = 47;
int ZB   = 49;

int PWMY = 2;
int YA   = 41;
int YB   = 39;

void setup() {
  
  Serial.begin(9600);

  lcd.begin();
  lcd.backlight();

  tiltb.attach(11);
  tiltb.write(0);

  tilta.attach(6);
  tilta.write(95);

  pinMode(PWMX, OUTPUT);
  pinMode(PWMY, OUTPUT);
  pinMode(PWMZ1, OUTPUT);
  pinMode(PWMZ2, OUTPUT);

  pinMode(XA, OUTPUT);
  pinMode(XB, OUTPUT);
  pinMode(YA, OUTPUT);
  pinMode(YB, OUTPUT);
  pinMode(ZA, OUTPUT);
  pinMode(ZB, OUTPUT);
 
  pinMode (SJ, INPUT);
  pinMode (kan, INPUT);
  pinMode (kir, INPUT);
  pinMode (kan1, INPUT);
  pinMode (kir1, INPUT);
  pinMode (bel, INPUT);
  pinMode (RBH, OUTPUT);
  pinMode (RK, OUTPUT);
  pinMode (RKL, OUTPUT);
  pinMode (db, INPUT);

  pinMode(cm_0, INPUT);
  pinMode(cm_1, INPUT);
  pinMode(cm_2, INPUT);

  pinMode(command_pin, INPUT);
  pinMode(goal,INPUT);
  pinMode(pinkanan, INPUT);
  pinMode(pinkiri, INPUT);

  digitalWrite(ZA, LOW);
  digitalWrite(ZB, LOW);
  
  digitalWrite(RK, HIGH);
  digitalWrite(RBH,HIGH );
  digitalWrite(RKL, HIGH);
}

void loop() {

  read_int();

  int pan = a;
  int tiltpos = b;
  int gawang = c;
  int gawangup = d;

  if(digitalRead(chyan) == 1){
    tiltb.write(0);
  }
  if(digitalRead(magenta) == 1){
    tiltb.write(180);
  }
  
  if (digitalRead(command_pin) == 1){

     kof = 1;
               
     if (digitalRead(db) == 1){
        count2 = 1;
     }
     
     if (pan != 0 && digitalRead (SJ) == 1) {
      
        LastBlockTime = millis();
     
        digitalWrite(RK, HIGH);
        digitalWrite(RBH, LOW);

        digitalWrite(ZA, LOW);
        digitalWrite(ZB, LOW);
     
        int pos = map(tiltpos, 0, 96, 0, 100);
        int32_t errory = centery - pos;
        int KP = 90;
        int32_t KD = (errory + (errory * KP))>>9;
        int upy = constrain(KP - KD, 0, 100);
        int downy = constrain(KP + KD, 0, 100);
       
        tilta.write(downy - 5);
       
        lcd.setCursor(13,1);
        lcd.print(gawang); 

        pid();
        pid2();
        pid3();
     } 
    
     if (digitalRead (SJ) == 0){
        digitalWrite(RBH, LOW);
//      digitalWrite(RKL, HIGH);
        mundur();
        pwm(15,15,0,0);
        tilta.write(87);

        if (digitalRead(kan) == 0 || digitalRead(kir) == 0 ){
           mundur();
           pwm(60,60,0,0);
        }

        if (millis() - LastBlockTime > 1500){

           if (count == 0){
              digitalWrite(RBH, HIGH);
           } 
       
           if ((count == 0 && kof == 1) && digitalRead(db) == 0){
              tilta.write(90);
              digitalWrite(RBH, HIGH);
              digitalWrite(RK, HIGH);
              digitalWrite(RKL, LOW);
              count2 = 1;
           }
      
           count = 2;
      
//           digitalWrite(RBH, LOW);          
           if (digitalRead(pinkanan)==1 && digitalRead(pinkiri)==0 ){
              digitalWrite(RBH, LOW); 
              count3 = 2;
           }
           if (digitalRead(pinkiri)==1 && digitalRead(pinkanan)==0 ){
              digitalWrite(RBH, LOW); 
              count3 = 1;
           }
           if (digitalRead(pinkiri)==0 && digitalRead(pinkanan)==0 ){
              digitalWrite(RBH, LOW); 
             count3 = count3;
           }
//           if ((gawang != 0 && count1 == 0) && digitalRead(pinkanan)==1){
//              maju();
//              digitalWrite(ZA, HIGH);
//              digitalWrite(ZB, HIGH);
//              pwm(30,40,80,0);
//           }
//           if ((gawang != 0 && count1 == 0) && digitalRead(pinkiri)==1){
//              maju();
//              digitalWrite(ZA, HIGH);
//              digitalWrite(ZB, HIGH);          
//              pwm(40,30,0,80);
//           } 
           if (digitalRead(pinkanan)==1){
              mundur();
              digitalWrite(ZA, LOW);
              digitalWrite(ZB, LOW);
              pwm(55,40,0,0);
           }
           if (digitalRead(pinkiri)==1){
              mundur();
              digitalWrite(ZA, LOW);
              digitalWrite(ZB, LOW);          
              pwm(40,55,0,0);
           }
          if (digitalRead(pinkanan)==1 && digitalRead(bel) == 0){
              maju();
              digitalWrite(ZA, HIGH);
              digitalWrite(ZB, HIGH);
              pwm(40,50,80,0);
           }
           if (digitalRead(pinkiri)==1 && digitalRead(bel) == 0){
              maju();
              digitalWrite(ZA, HIGH);
              digitalWrite(ZB, HIGH);          
              pwm(50,40,0,80);
           }
           if (count3 == 2 && digitalRead(goal)==1){
              mundur();
              digitalWrite(ZA, LOW);
              digitalWrite(ZB, LOW);
              pwm(55,40,0,0);
           }
           if (count3 == 1 && digitalRead(goal)==1){
              mundur();
              digitalWrite(ZA, LOW);
              digitalWrite(ZB, LOW);          
              pwm(40,55,0,0);
           }
           if (digitalRead(goal)==1){
              mundur();
              digitalWrite(ZA, LOW);
              digitalWrite(ZB, LOW);
              pwm(50,50,0,0);
           }
           if (digitalRead(goal)== 1 && (gawang != 0 && gawang > 64)){
              digitalWrite(RBH, LOW);
              maju1();
              digitalWrite(ZA, HIGH);
              digitalWrite(ZB, HIGH);
              pwm(0,0,0,38);
           }
           if (digitalRead(goal)== 1 && (gawang != 0 && gawang < 64)){
              digitalWrite(RBH, LOW);
              maju();           
              digitalWrite(ZA, HIGH);
              digitalWrite(ZB, HIGH);                     
              pwm(0,0,38,0);
           }                 
           if ((gawang > 56 && gawang < 72) && (digitalRead(goal)== 1 && (count > 1 || count2 == 1))){
              digitalWrite(RBH, LOW);
              digitalWrite(RKL, HIGH);
              digitalWrite(RK, LOW);        
           }
        }
     }
     
//     if (gawang != 0 && digitalRead(goal) == 1){
//         preferrorg = errorg;
//         if (preferrorg < 0){
//            count1 = 1;
//         }
//         if (preferrorg > 0){
//            count1 = 2;
//         }  
//     }
//     if (gawang != 0 && digitalRead(goal) == 0){
//        count1 == 0;    
//     }
     
     if (pan == 0 && digitalRead (SJ) == 1){
        if (preferror > 0){
           tilta.write(95);
           kiri();
           digitalWrite(ZA, HIGH);
           digitalWrite(ZB, HIGH);
           pwm(26,26,26,0);
        }
        else if (preferror < 0){
           tilta.write(85);
           kanan();
           digitalWrite(ZA, HIGH);
           digitalWrite(ZB, HIGH);
           pwm(26,26,0,26);
        }
        if ((digitalRead(kan) == 1 && digitalRead(kan1) == 0) && (digitalRead(kir) == 1 && digitalRead(kir1)== 1)){
            kkiri();
            digitalWrite(ZA, HIGH);
            digitalWrite(ZB, HIGH);
            pwm(50,57,0,100);
        }
        if ((digitalRead(kan) == 1 && digitalRead(kan1) == 1) && (digitalRead(kir) == 1 && digitalRead(kir1)== 0)){
            kkanan();
            digitalWrite(ZA, HIGH);
            digitalWrite(ZB, HIGH);
            pwm(57,50,100,0);
        }
        if(digitalRead(kan) == 0 || digitalRead(kir) == 0){
           mundur();
           digitalWrite(ZA, LOW);
           digitalWrite(ZB, LOW);
           pwm(55,55,0,0);
        }    
     }
  }
  
  if (digitalRead(command_pin) == 0){
     digitalWrite(RBH, HIGH);
     digitalWrite(RK, HIGH);
     digitalWrite(RKL, HIGH);
     count = 0;
     count1 = 0;
     count2 = 0;
     kof = 0;
     tilta.write(90);
     berhenti();
     digitalWrite(ZA, LOW);
     digitalWrite(ZB, LOW);
     pwm(0,0,0,0);



     //BERHENTI
     if (digitalRead(cm_2) == 0 && digitalRead(cm_1) == 0 && digitalRead(cm_0) == 0){
        berhenti();
        digitalWrite(ZA, LOW);
        digitalWrite(ZB, LOW);
        pwm(0,0,0,0);
     }
    
     //MAJU
     else if (digitalRead(cm_2) == 0 && digitalRead(cm_1) == 0 && digitalRead(cm_0) == 1){
        maju();
        digitalWrite(ZA, LOW);
        digitalWrite(ZB, LOW);
        pwm(80,80,0,0);
      }
    
     //MUNDUR
     else if(digitalRead(cm_2) == 0 && digitalRead(cm_1) == 1 && digitalRead(cm_0) == 0){
        mundur();
        digitalWrite(ZA, LOW);
        digitalWrite(ZB, LOW);
        pwm(80,80,0,0);
       }
    
     //KIRI
     else if(digitalRead(cm_2) == 0 && digitalRead(cm_1) == 1 && digitalRead(cm_0) == 1){
        kkiri();
        digitalWrite(ZA, HIGH);
        digitalWrite(ZB, HIGH);
        pwm(50,57,0,100);
      }
    
     //KANAN
     else if(digitalRead(cm_2) == 1 && digitalRead(cm_1) == 0 && digitalRead(cm_0) == 0){
        kkanan();
        digitalWrite(ZA, HIGH);
        digitalWrite(ZB, HIGH);
        pwm(57,50,100,0);
      }
    
     //PUTAR_KIRI
     else if(digitalRead(cm_2) == 1 && digitalRead(cm_1) == 0 && digitalRead(cm_0) == 1){
        kiri();
        digitalWrite(ZA, HIGH);
        digitalWrite(ZB, HIGH);
        pwm(37,37,37,0);
      }
    
     //PUTAR_KANAN
     else if(digitalRead(cm_2) == 1 && digitalRead(cm_1) == 1 && digitalRead(cm_0) == 0){
        kanan();
        digitalWrite(ZA, HIGH);
        digitalWrite(ZB, HIGH);
        pwm(37,37,0,37);
     }
   }
  //lcd atas
  lcd.setCursor(0,0);
  lcd.print(digitalRead(command_pin));
  lcd.setCursor(2,0);  
  lcd.print(digitalRead(goal));
  lcd.setCursor(4,0);
  lcd.print(digitalRead(pinkiri));
  lcd.setCursor(6,0);
  lcd.print(digitalRead(pinkanan));
  lcd.setCursor(8,0);
  lcd.print(digitalRead(SJ));
  lcd.setCursor(14,0);
  lcd.print(kof);  
  lcd.setCursor(10,0);
  lcd.print(count);
  lcd.setCursor(12,0);
  lcd.print(count1);  
  lcd.setCursor(14,0);
  lcd.print(count2);
  
  //lcd bawah
  lcd.setCursor(0,1);
  lcd.print("C");
  lcd.setCursor(1,1);
  lcd.print(digitalRead(chyan)); 
  lcd.setCursor(3,1);
  lcd.print("M");
  lcd.setCursor(4,1);
  lcd.print(digitalRead(magenta));
  lcd.setCursor(7,1);
  lcd.print(digitalRead(db));
  lcd.setCursor(9,1);
  lcd.print(count3);
  lcd.setCursor(11,1);
  lcd.print(digitalRead(bel));  
}

void maju() //putar bola kiri
{
  digitalWrite(XA, HIGH);
  digitalWrite(XB, LOW);

  digitalWrite(YA, LOW);
  digitalWrite(YB, HIGH);

//  digitalWrite(ZA, HIGH);
//  digitalWrite(ZB, HIGH); 

}

void maju1() //putar bola kanan
{
  digitalWrite(XA, HIGH);
  digitalWrite(XB, LOW);

  digitalWrite(YA, LOW);
  digitalWrite(YB, HIGH);
//
//  digitalWrite(ZA, HIGH);
//  digitalWrite(ZB, LOW); 

}

void kanan()
{
  digitalWrite(XA, HIGH);
  digitalWrite(XB, LOW);

  digitalWrite(YA, HIGH);
  digitalWrite(YB, LOW);

//  digitalWrite(ZA, HIGH);
//  digitalWrite(ZB, LOW); 

}

void kiri() //ke arah kiri
{
  digitalWrite(XA, LOW);
  digitalWrite(XB, HIGH);

  digitalWrite(YA, LOW);
  digitalWrite(YB, HIGH);
//
//  digitalWrite(ZA, LOW);
//  digitalWrite(ZB, HIGH);
}

void kkanan()
{
  digitalWrite(XA, HIGH);
  digitalWrite(XB, LOW);

  digitalWrite(YA, HIGH);
  digitalWrite(YB, LOW);
//
//  digitalWrite(ZA, LOW);
//  digitalWrite(ZB, HIGH); 
}

void kkiri() //ke arah kiri
{
  digitalWrite(XA, LOW);
  digitalWrite(XB, HIGH);

  digitalWrite(YA, LOW);
  digitalWrite(YB, HIGH);
//
//  digitalWrite(ZA, HIGH);
//  digitalWrite(ZB, LOW);
}


void mundur()
{
  digitalWrite(XA, LOW);
  digitalWrite(XB, HIGH);

  digitalWrite(YA, HIGH);
  digitalWrite(YB, LOW);

//  digitalWrite(ZA, LOW);
//  digitalWrite(ZB, HIGH); 
}

void mundur1()
{
  digitalWrite(XA, LOW);
  digitalWrite(XB, HIGH);

  digitalWrite(YA, HIGH);
  digitalWrite(YB, LOW);

//  digitalWrite(ZA, HIGH);
//  digitalWrite(ZB, LOW); 
}

void berhenti()
{
  digitalWrite(XA, LOW);
  digitalWrite(XB, LOW);

  digitalWrite(YA, LOW);
  digitalWrite(YB, LOW);

//  digitalWrite(ZA, LOW);
//  digitalWrite(ZB, LOW); 

}

void pid() {
  read_int();
  int pan = a;
  int tiltpos = b;
  maxspeed= maxspeed;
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
  maju();
  pwm(left,right,0,0);
}

void pid2() {
  read_int();
  int gawang = c;
  int gawangup = d;
  maxspeedg = maxspeedg;
  int32_t pan2 = map(gawang, 0, 128, 0, 1024); //1024
  errorg = centerx - pan2;
  //if (error <= 5 && error >= -5){
    //error = 0;
  //}
  outpg = kp*errorg;
  sumg = sumg+errorg;
  if (errorg == 0){
    sumg = 0;
  }

  outig = ki*t*sumg;
  outdg = kd*(errorg-preferrorg)*(1/t);
  preferrorg = errorg;
  nilai_pidg = outpg+outig+outdg;
  leftg = maxspeedg-nilai_pidg;
  rightg = maxspeedg+nilai_pidg;
  
  if (leftg > maxspeedg ) {
    leftg = maxspeedg;
  }
  
  if (leftg < 0 ) {
    leftg = 0 ;
  }

  if (rightg > maxspeedg) {
    rightg = maxspeedg;
  }

    if (rightg < 0 ) {
    rightg = 0;
   }
}

void pid3(){
 read_int();
 int pan = a;
 
 int32_t pan1 = map(pan, 0, 128, 0, 1024);
 int32_t error = center - pan1;
 int Speed = 100;
 int32_t diff = (error + (error * Speed))>>11;
 int left3 = constrain(Speed - diff, 0, 180);
 int right3= constrain(Speed + diff, 0, 180);  

  maju();
  digitalWrite(ZA, LOW);
  digitalWrite(ZB, LOW);
  pwm(left3,right3,0,0);
}
  
void pwm(int X, int Y, int Z1, int Z2)
{
  analogWrite(PWMX, X);
  analogWrite(PWMY, Y);
  analogWrite(PWMZ1, Z1);
  analogWrite(PWMZ2, Z2);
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
