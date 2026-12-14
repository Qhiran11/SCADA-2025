void setup_pin_motor() {
    // Set pin motor sebagai output
    pinMode(r_eny, OUTPUT);
    pinMode(l_eny, OUTPUT);
    pinMode(r_pwmy, OUTPUT);
    pinMode(l_pwmy, OUTPUT);
    
    pinMode(r_enx, OUTPUT);
    pinMode(l_enx, OUTPUT);
    pinMode(r_pwmx, OUTPUT);
    pinMode(l_pwmx, OUTPUT);    

    pinMode(r_enz, OUTPUT);
    pinMode(l_enz, OUTPUT);
    pinMode(r_pwmz, OUTPUT);
    pinMode(l_pwmz, OUTPUT);
    motor_HIGH();
}

void motor_HIGH(){
    digitalWrite(r_eny, HIGH);
    digitalWrite(l_eny, HIGH);
    digitalWrite(r_enx, HIGH);
    digitalWrite(l_enx, HIGH);
    digitalWrite(r_enz, HIGH);
    digitalWrite(l_enz, HIGH);
}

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