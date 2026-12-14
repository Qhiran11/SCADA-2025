void setup_pin_relay() {
  
  pinMode(Relay_pin1, OUTPUT);
  pinMode(Relay_pin2, OUTPUT);
  pinMode(Relay_pin3, OUTPUT);
  pinMode(Relay_pin4, OUTPUT);
 
  digitalWrite(Relay_pin1, HIGH);
  digitalWrite(Relay_pin2, HIGH);
  digitalWrite(Relay_pin3, HIGH);
  digitalWrite(Relay_pin4, HIGH); 
}



void Isi_keras(int isi, unsigned long currentMillis){
  switch (isi){
    case 1:
      digitalWrite(Relay_pin1, HIGH);
      digitalWrite(Relay_pin2, HIGH);
      digitalWrite(Relay_pin3, HIGH);
      delayStart = currentMillis; 
      isi = 2;
    
    break;

    case 2:
      if (currentMillis - delayStart >= 2000){ 
        digitalWrite(Relay_pin1, HIGH);
        digitalWrite(Relay_pin2, LOW);
        digitalWrite(Relay_pin3, HIGH);
        isi = 3;
        delayStart = currentMillis;
      }
    break;

    case 3:
      digitalWrite(Relay_pin1, HIGH);
      digitalWrite(Relay_pin2, LOW);
      digitalWrite(Relay_pin3, HIGH);
      if (currentMillis - delayStart >= 2000){ 
        digitalWrite(Relay_pin1, HIGH);
        digitalWrite(Relay_pin2, HIGH);
        digitalWrite(Relay_pin3, HIGH);
        isi = 0;
      }
    break;
  }

}

