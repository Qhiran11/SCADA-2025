#include <Wire.h>
#include <HMC5883L.h>

HMC5883L compass;
int error = 0;

int ka = 0;
int ki = 0;

int goal = 13; //pin goal di mega
int pinkanan = 12;
int pinkiri = 11;
int set_goal = 3; //button compas
int derajat;
int t_start = 5;
int t_stop = 4;
int command_pin = 6; //pin perintah jalan/stop
int db = A0;
int chyan = A1;
int magenta = A2;

char bs;
int bs_start = 0;
int bs_stop = 0;
int team_pin = 2; //ciyan magenta
char team;
char team_now;
int timer = 7000;

char bs_maju = 'i';
char bs_mundur = 'm';
char bs_kanan = 'v';
char bs_kiri = 'q';
char bs_putar_kiri = '7';
char bs_putar_kanan = '8';
char bs_berhenti = '/';
char bs_cyan     = 'k';
char bs_mage     = 'K';
char bs_maju2 = '9';

int cm_0 = 7;
int cm_1 = 8;
int cm_2 = 9;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  Wire.begin();

  compass = HMC5883L();
  pinMode (goal,OUTPUT);
  pinMode (set_goal,INPUT_PULLUP);
  pinMode (t_start, INPUT_PULLUP);
  pinMode (t_stop, INPUT_PULLUP);
  pinMode (command_pin, OUTPUT);
  pinMode (team_pin, INPUT_PULLUP);
  pinMode (pinkanan, OUTPUT);
  pinMode (pinkiri, OUTPUT);
  pinMode (db, OUTPUT);
  pinMode (chyan, OUTPUT);
  pinMode (magenta, OUTPUT);

  pinMode(cm_0, OUTPUT);
  pinMode(cm_1, OUTPUT);
  pinMode(cm_2, OUTPUT);

  error = compass.SetScale(1.3);  
  error = compass.SetMeasurementMode(Measurement_Continuous);
}

void loop() {
  MagnetometerRaw raw = compass.ReadRawAxis();
  MagnetometerScaled scaled = compass.ReadScaledAxis();
  int MilliGauss_OnThe_XAxis = scaled.XAxis;// (or YAxis, or ZAxis)
  float heading = atan2(scaled.YAxis, scaled.XAxis);

  float declinationAngle = 0.0457;
  heading += declinationAngle;
  
  if(heading < 0)
    heading += 2*PI;
  if(heading > 2*PI)
    heading -= 2*PI;

  int headingDegrees = heading * 180/M_PI; 

  if(digitalRead (team_pin) == HIGH){
    team_now = 'K';
    digitalWrite(chyan, HIGH);
    digitalWrite(magenta, LOW); 
  }
  if (digitalRead (team_pin) == LOW){
    team_now = 'k';
    digitalWrite(chyan, LOW);
    digitalWrite(magenta, HIGH); 
  }
  
  if(Serial.available()>0){
    bs = Serial.read();
    
    if(bs == 'K' || bs == 'G' || bs == 'F' || bs == 'C'){
      team = 'K';
    }

    if(bs == 'k' || bs == 'g' || bs == 'f' || bs == 'c'){
      team = 'k';
    }

    if(bs == 'S'){
      bs_stop = 1;
      bs_start = 0;
      team = team_now;
    }
   
    if (bs == 's'){
      bs_stop = 0;
      bs_start = 1;
    }

    if (bs == bs_maju){
      digitalWrite(cm_0, HIGH);
      digitalWrite(cm_1, LOW);
      digitalWrite(cm_2, LOW);    
    }

    else if (bs == bs_maju2){
      digitalWrite(cm_0, HIGH);
      digitalWrite(cm_1, LOW);
      digitalWrite(cm_2, LOW);    
    }
  
    else if (bs == bs_mundur){
      digitalWrite(cm_0, LOW);
      digitalWrite(cm_1, HIGH);    
      digitalWrite(cm_2, LOW);
    }

    else if (bs == bs_kiri){
      digitalWrite(cm_0, HIGH);
      digitalWrite(cm_1, HIGH);    
      digitalWrite(cm_2, LOW);
    }

    else if (bs == bs_kanan){
      digitalWrite(cm_0, LOW);
      digitalWrite(cm_1, LOW);    
      digitalWrite(cm_2, HIGH);
    }

    else if (bs == bs_putar_kiri){
      digitalWrite(cm_0, HIGH);
      digitalWrite(cm_1, LOW);    
      digitalWrite(cm_2, HIGH);
    }

    else if (bs == bs_putar_kanan){
      digitalWrite(cm_0, LOW);
      digitalWrite(cm_1, HIGH);    
      digitalWrite(cm_2, HIGH);
    }

    else{
      digitalWrite(cm_0, LOW);
      digitalWrite(cm_1, LOW);
      digitalWrite(cm_2, LOW);    
    }

    if (bs_start == 1){
      if(team_now == team){
        digitalWrite(command_pin, HIGH);
      }
    
      else{
      unsigned long millis();
      long startTime = millis();
      while(millis() < startTime + timer) {}
        digitalWrite(command_pin,HIGH);
        digitalWrite(db, HIGH);
      }
    }
    
  if (bs_stop == 1 ){
     digitalWrite(command_pin,LOW);
     digitalWrite(db, LOW);
    }
  }

  if (digitalRead(t_start) == 0){
    digitalWrite(command_pin,HIGH);
  }
  
  if (digitalRead(t_stop) == 0){
     digitalWrite(command_pin,LOW);
  }

  if (digitalRead(set_goal) == 0){    
    derajat = headingDegrees;
  }

  if (headingDegrees > derajat - 40 && headingDegrees < derajat + 60) {
    digitalWrite(pinkiri,LOW);
    digitalWrite(pinkanan,LOW);
    digitalWrite(goal,HIGH);
  }
  
  if (headingDegrees < derajat - 40 ) { //Kiri
    digitalWrite(pinkiri,LOW);
    digitalWrite(pinkanan,HIGH);
    digitalWrite(goal,LOW);
  }

  if (headingDegrees > derajat + 60 ) { //Kanan
    digitalWrite(pinkiri,HIGH);
    digitalWrite(pinkanan,LOW);
    digitalWrite(goal,LOW);
  }

  Output(headingDegrees);
  delay(50);
}

void Output(int headingDegrees)
{
   Serial.print(team_now);
   Serial.print(" ,");
   Serial.print(derajat);
   Serial.print(" ,");
   Serial.print(digitalRead(set_goal));
   Serial.print(" ,");
   Serial.print(digitalRead(t_start));
   Serial.print(" ,");
   Serial.print(digitalRead(t_stop));
   Serial.print(" ,");
   Serial.print(headingDegrees);
   Serial.println(" Degrees   \t");
}
