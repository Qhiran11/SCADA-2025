// relay(47, 49, 51, 53);



bool set_relay = false;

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

