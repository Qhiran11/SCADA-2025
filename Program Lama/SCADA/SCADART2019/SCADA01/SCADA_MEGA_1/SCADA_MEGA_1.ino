#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#define center 473L
#define centery 135L

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo tilt;

int RK   = 51;

int error = 0;
int preferror = 0;

int a,b;
int bolaka = A2;
int bolaki = A0;
int gawangki = A1;
int gawangka = A3;

int command_pin = 46;
int cm_0 = 48;
int cm_1 = 50;
int cm_2 = 52;

int PWMX = 3;
int XA   = 43;
int XB   = 45;

int PWMY = 2;
int YA   = 39;
int YB   = 41;

void setup() {
  
  Serial.begin(9600);
  tilt.attach(5);

  lcd.begin();
  lcd.backlight();

  pinMode(PWMX, OUTPUT);
  pinMode(PWMY, OUTPUT);

  pinMode(XA, OUTPUT);
  pinMode(XB, OUTPUT);
  pinMode(YA, OUTPUT);
  pinMode(YB, OUTPUT);
 
  pinMode (RK, OUTPUT);
  pinMode(gawangka, INPUT);
  pinMode(gawangki, INPUT);
  pinMode(bolaka, INPUT);
  pinMode(bolaki, INPUT);
  pinMode(command_pin, INPUT);

  pinMode(cm_0, INPUT);
  pinMode(cm_1, INPUT);
  pinMode(cm_2, INPUT);

  digitalWrite(RK, HIGH);
}
 
void loop() {
  read_int();

  int pan = a;
  int tiltpos = b;

  if(digitalRead(command_pin) == 1 ){
  digitalWrite(RK, HIGH);  
  int32_t pan1 = map(pan, 0, 128, 0, 1024); 
  int pwm_kiri = map (pan1, 0, 462, 130, 110);
  int pwm_kanan = map (pan1, 562, 1024, 110, 130); 
              
  int pos = map(tiltpos, 0, 96, 80, 100);
  int32_t errory = 100 - pos;
  int KP = 90;
  int32_t KD = (errory + (errory * KP))>>9;
  int upy = constrain(KP + KD, 80, 100);
  int downy = constrain(KP - KD, 80, 100);
       
   tilt.write(KP);
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
   if((pan1 >= center-17 && pan1 <= center+17) && (digitalRead(gawangki) == 1 && digitalRead(gawangka) == 1)){
    digitalWrite(RK, HIGH);
    berhenti();
    pwm(0,0);
   }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

   if((pan !=0 && pan1 < center-17) && (digitalRead(gawangki) == 1 && digitalRead(gawangka) == 1)){
    digitalWrite(RK, HIGH);
    kiri();
    pwm(pwm_kiri,pwm_kiri);
   }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    if((pan !=0 && pan1 < center-17) && (digitalRead(gawangki) == 0 && digitalRead(gawangka) == 1)){
    digitalWrite(RK, HIGH);
    kanan();
    pwm(10,10);
   }

   if(pan == 0 && (digitalRead(gawangki) == 0 && digitalRead(gawangka) == 1)){
    digitalWrite(RK, HIGH);
    kanan();
    pwm(200,200);
   }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

   if((pan !=0 && pan1 > center+17) && (digitalRead(gawangka) == 1 && digitalRead(gawangki) == 1)){
    digitalWrite(RK, HIGH);
    kanan();
    pwm(pwm_kanan,pwm_kanan);
   }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    if((pan !=0 && pan1 > center+17) && (digitalRead(gawangka) == 0 && digitalRead(gawangki) == 1)){
    digitalWrite(RK, HIGH);
    kiri();
    pwm(10,10);
   }
   
   if(pan == 0 && (digitalRead(gawangka) == 0 && digitalRead(gawangki) == 1)){
    digitalWrite(RK, HIGH);
    kiri();
    pwm(200,200);
   }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
   if((pan !=0 && pan1 < center-17) && (digitalRead(gawangki) == 1 && digitalRead(gawangka) == 0)){
    digitalWrite(RK, HIGH);
    kiri();
    pwm(100,100);
   }
     if((pan !=0 && pan1 > center+17) && (digitalRead(gawangka) == 1 && digitalRead(gawangki) == 0)){
    digitalWrite(RK, HIGH);
    kanan();
    pwm(100,100);
   }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
   if (pan == 0 && (digitalRead(gawangki) == 1 && digitalRead(gawangka) == 1)){
    digitalWrite(RK, HIGH);
    berhenti();
    pwm(0,0);
   }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    if (pan1 > 0 && (digitalRead(bolaka) == 0 || digitalRead(bolaki) == 0)){
    digitalWrite(RK,LOW);
    }
  }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    Serial.print(digitalRead(gawang_kiri));
    Serial.println(digitalRead(gawang_kanan));
*/

if(digitalRead(command_pin) == LOW){
  digitalWrite(RK, HIGH);
  berhenti();
  pwm(0,0);
}
  //STOP
  if(digitalRead(cm_2) == 0 && digitalRead(cm_1) == 0 && digitalRead(cm_0) == 1){
    berhenti();
    pwm(0,0);
  }
  //KIRI
  else if(digitalRead(cm_2) == 0 && digitalRead(cm_1) == 1 && digitalRead(cm_0) == 1){
    kiri();
    pwm(120,120);
  }

  //KANAN
  else if(digitalRead(cm_2) == 1 && digitalRead(cm_1) == 0 && digitalRead(cm_0) == 0){
    kanan();
    pwm(120,120);
  }

  //PUTAR_KIRI
  else if(digitalRead(cm_2) == 1 && digitalRead(cm_1) == 0 && digitalRead(cm_0) == 1){
    kiri();
    pwm(150,0);
  }

  //PUTAR_KANAN
  else if(digitalRead(cm_2) == 1 && digitalRead(cm_1) == 1 && digitalRead(cm_0) == 0){
    kanan();
    pwm(150,0);
  }
  lcd.setCursor(0,0);
  lcd.print("Start:");
  lcd.setCursor(6,0);
  lcd.print(digitalRead(command_pin));
  lcd.setCursor(12,0);
  lcd.print(digitalRead(gawangka));
  lcd.setCursor(14,0);
  lcd.print(digitalRead(gawangki));
  lcd.setCursor(0,1);
  lcd.print("C0:");
  lcd.setCursor(1,1);
  lcd.print(digitalRead(cm_0)); 
  lcd.setCursor(3,1);
  lcd.print("C1:");
  lcd.setCursor(4,1);
  lcd.print(digitalRead(cm_1));
  lcd.setCursor(6,1);
  lcd.print("C2:");
  lcd.setCursor(7,1);
  lcd.print(digitalRead(cm_2));
  lcd.setCursor(12,1);
  lcd.print(preferror);
}

void kiri()
{
  digitalWrite(XA, HIGH);
  digitalWrite(XB, LOW);

  digitalWrite(YA, HIGH);
  digitalWrite(YB, LOW);

}

void kanan()
{
  digitalWrite(XA, LOW);
  digitalWrite(XB, HIGH);
  
  digitalWrite(YA, LOW);
  digitalWrite(YB, HIGH);

}

void berhenti()
{
  digitalWrite(XA, LOW);
  digitalWrite(XB, LOW);

  digitalWrite(YA, LOW);
  digitalWrite(YB, LOW);

}


void pwm(int X, int Y)
{
  analogWrite(PWMX, X);
  analogWrite(PWMY, Y);
  
}

int32_t read_int()
{
  uint32_t data[2];
  for (int i = 0; i < 2; i++) {
    while (!Serial.available());
    data[i] = Serial.read();
  }
  
  a = data[0];
  b = data[1];
}
