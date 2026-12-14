

void encoder_(int pin1, int pin2){
  

  
  Encoder myEncoder1(pin1, pin2);
  long encoder1Pos = myEncoder1.read();
  Serial.println(encoder1Pos);
  delay(100);



}