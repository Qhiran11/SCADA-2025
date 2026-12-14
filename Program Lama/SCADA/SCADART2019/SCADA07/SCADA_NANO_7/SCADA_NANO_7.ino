#include <Wire.h>
//#include <HMC5883L.h>
#include <MechaQMC5883.h>

//HMC5883L compass;
MechaQMC5883 qmc;
int x, y, z;
int azimuth;

int goal = 13; //pin goal di mega
int command_pin = 12; //pin perintah jalan/stop
int pinkanan = 8;
int pinkiri = 7;
int strategy1 = A0;
int team_cm = A3;

int cm_0 = 11;
int cm_1 = 10;
int cm_2 = 9;

int set_goal = 3; //button compas
int derajat;
int t_start = 5;
int t_stop = 4;
//int kickoff = 11;
char bs;
int bs_start = 0;
int bs_stop = 0;
int team_pin = 2; //ciyan magenta
char team;
char team_now;
int timer = 6000;

char bs_maju = 'I';
char bs_mundur = 'M';
char bs_kiri = '5';
char bs_kanan = '6';
char bs_putar_kiri = 'Q';
char bs_putar_kanan = 'V';
char bs_berhenti = '/';
char bs_strategy = '9';


void setup()
{
  Serial.begin(9600);
  Wire.begin();
  qmc.init();
  
  pinMode (goal,OUTPUT);
  pinMode (set_goal,INPUT_PULLUP);
  pinMode (t_start, INPUT_PULLUP);
  pinMode (t_stop, INPUT_PULLUP);
  pinMode (command_pin, OUTPUT);
  pinMode (team_pin, INPUT_PULLUP);
  pinMode (strategy1, OUTPUT);
  pinMode (pinkanan, OUTPUT);
  pinMode (pinkiri, OUTPUT);
  pinMode (team_cm, OUTPUT);
  
  pinMode(cm_0, OUTPUT);
  pinMode(cm_1, OUTPUT);
  pinMode(cm_2, OUTPUT);

}

void loop()
{
  //MagnetometerRaw raw = compass.ReadRawAxis();
  //MagnetometerScaled scaled = compass.ReadScaledAxis();
  //int MilliGauss_OnThe_XAxis = scaled.XAxis;// (or YAxis, or ZAxis)
  //float heading = atan2(scaled.YAxis, scaled.XAxis);

  //float declinationAngle = 0.0457;
  //heading += declinationAngle;
  
  //if(heading < 0)
    //heading += 2*PI;
  //if(heading > 2*PI)
    //heading -= 2*PI;

  //float headingDegrees = heading * 180/M_PI; 
  qmc.read(&x, &y, &z,&azimuth);
  azimuth = qmc.azimuth(&y,&x);//you can get custom azimuth

  if(digitalRead (team_pin) == HIGH){
    team_now = 'K';
    digitalWrite(team_cm, LOW);
  }
  if (digitalRead (team_pin) == LOW){
    team_now = 'k';
    digitalWrite(team_cm, HIGH);
  }

if(Serial.available()>0){
    bs = Serial.read();
   if(bs == 'K'){
    team = 'K';
  }

  if(bs == 'k'){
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

  if (bs == bs_strategy){
    digitalWrite(cm_0, HIGH);
    digitalWrite(cm_1, HIGH);
    digitalWrite(cm_2, HIGH);  
  }

  if (bs == bs_maju){
    digitalWrite(cm_0, HIGH);
    digitalWrite(cm_1, LOW);
    digitalWrite(cm_2, LOW);    
  }
  
   if (bs == bs_mundur){
    digitalWrite(cm_0, LOW);
    digitalWrite(cm_1, HIGH);    
    digitalWrite(cm_2, LOW);
  }

  if (bs == bs_kiri){
    digitalWrite(cm_0, HIGH);
    digitalWrite(cm_1, HIGH);    
    digitalWrite(cm_2, LOW);
  }

  if (bs == bs_kanan){
    digitalWrite(cm_0, LOW);
    digitalWrite(cm_1, LOW);    
    digitalWrite(cm_2, HIGH);
  }

  if (bs == bs_putar_kiri){
    digitalWrite(cm_0, HIGH);
    digitalWrite(cm_1, LOW);    
    digitalWrite(cm_2, HIGH);
  }

  if (bs == bs_putar_kanan){
    digitalWrite(cm_0, LOW);
    digitalWrite(cm_1, HIGH);    
    digitalWrite(cm_2, HIGH);
  }

  if (bs == bs_berhenti){
    digitalWrite(cm_0, LOW);
    digitalWrite(cm_1, LOW);
    digitalWrite(cm_2, LOW);       
  }

  if (bs_start == 1){
    digitalWrite(command_pin,HIGH);
     }
     
  if (bs_stop == 1 ){
    digitalWrite(command_pin,LOW);
  }
 }
    
  if (digitalRead(t_start) == 0){
      digitalWrite(command_pin,HIGH);
      digitalWrite(strategy1, HIGH);
    }
    
 if (digitalRead(t_stop) == 0){
    digitalWrite(command_pin,LOW);
    digitalWrite(strategy1, LOW);
    }

  if (digitalRead(set_goal) == 0){    
    derajat = azimuth;
  }

  if (azimuth >= derajat - 40 && azimuth <= derajat + 40) {
    digitalWrite(pinkiri,LOW);
    digitalWrite(pinkanan,LOW);
    digitalWrite(goal,HIGH);
  }
  
  if (azimuth < derajat - 40 ) { //Kiri
    digitalWrite(pinkiri,LOW);
    digitalWrite(pinkanan,HIGH);
    digitalWrite(goal,LOW);
  }

  if (azimuth > derajat + 40 ) { //Kanan
    digitalWrite(pinkiri,HIGH);
    digitalWrite(pinkanan,LOW);
    digitalWrite(goal,LOW);
  }


  // Output the data via the serial port.
  Output(azimuth);
  delay(66);
}

// Output the data down the serial port.
void Output(int azimuth)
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
   Serial.print(azimuth);
   Serial.println(" Degrees   \t");
}
