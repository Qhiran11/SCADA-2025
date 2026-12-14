#include <Wire.h>

int command_pin = 10;
int t_start = 4;
int t_stop = 5;
char bs;
int bs_start = 0;
int bs_stop = 0;
int timer = 3000;

char bs_kanan = 'x';
char bs_kiri = 'w';
char bs_putar_kanan = '0';
char bs_berhenti = '/';

int cm_0 = 11;
int cm_1 = 12;
int cm_2 = 13;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  
  pinMode (t_start, INPUT_PULLUP);
  pinMode (t_stop, INPUT_PULLUP);
  pinMode (command_pin, OUTPUT);

  pinMode(cm_0, OUTPUT);
  pinMode(cm_1, OUTPUT);
  pinMode(cm_2, OUTPUT);

}

void loop()
{
if(Serial.available()>0){
    bs = Serial.read();
  if(bs == 'S'){
    bs_stop = 1;
    bs_start = 0;
  }
   if (bs == 's'){
    bs_stop = 0;
    bs_start = 1;
  }
  
  if (bs == bs_kiri){
    digitalWrite(cm_0, HIGH);
    digitalWrite(cm_1, HIGH);    
    digitalWrite(cm_2, LOW);
  }

   else if (bs == bs_kanan){
    digitalWrite(cm_0, LOW);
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

  if (digitalRead(t_start) == 0 || bs_start == 1){
    digitalWrite(command_pin,HIGH);
   }
    if (digitalRead(t_stop) == 0 || bs_stop == 1 ){
    digitalWrite(command_pin,LOW);
  }
 }

  if (digitalRead(t_start) == 0){
      digitalWrite(command_pin,HIGH);
    }
    if (digitalRead(t_stop) == 0){
    digitalWrite(command_pin,LOW);
    }
Output();
}

void Output()
{
   Serial.println(digitalRead(t_start));
   Serial.print(digitalRead(t_stop));
   Serial.print(" ,");
   
}
