const int relayPin1 = 47;
const int relayPin2 = 49;
const int relayPin3 = 51;
const int relayPin4 = 53;
const int proximityPin = 52;

int JumlahOperan;

void setup() {
  
  Serial.begin(9600);
  setUP();

  pinMode(proximityPin, INPUT);
  
}

unsigned long delayStart = 0;  // Stores the start time of a delay
int c = -1;
int d = 100;

// void loop() {
//   unsigned long currentMillis = millis();
  
//   int proximityValue = digitalRead(proximityPin);

//    switch (c) {
//     case -1:
//       if ((proximityValue == 0) && (currentMillis - delayStart >= 1500)) {
//         Serial.println(c);
//         digitalWrite(relayPin1, HIGH);
//         digitalWrite(relayPin4, LOW);
//         digitalWrite(relayPin2, LOW);
        
//         c = 0;
//         delayStart = currentMillis;
//       }
//       break;
//     case 0:
//       if (currentMillis - delayStart >= 3000) {
//         Serial.println(c);
//         digitalWrite(relayPin2, HIGH);
//         c = 1;
//         delayStart = currentMillis;
//       }
//       break;

//     case 1:
//       if (currentMillis - delayStart >= 1500) {
//         Serial.println(c);
//         digitalWrite(relayPin4, HIGH);
//         digitalWrite(relayPin1, LOW);
//         c = -1;
//         delayStart = currentMillis;
//       }
//       break;
    
    
//     }
  



//   // if (proximityValue == 0) {
//   //   Serial.println("Proximity value: 0");
//   //   digitalWrite(relayPin4, LOW);
//   // }

//   // if (proximityValue == 1) {
//   //   Serial.println("Proximity value: 1");
//   //   digitalWrite(relayPin4, HIGH);
//   // }
    
         
// }

void loop() {
  unsigned long currentMillis = millis();
  
  int proximityValue = digitalRead(proximityPin);



  // if (JumlahOperan == 4){ c = 100; d = -1;}

  digitalWrite(relayPin4, proximityValue == 1 ? HIGH : LOW);

  switch (c) {
    case -1:
      digitalWrite(relayPin1, HIGH);
      digitalWrite(relayPin2, HIGH);
      Serial.println(c);
      if ((proximityValue == 0) && (currentMillis - delayStart >= 1500)) {
        digitalWrite(relayPin1, HIGH);
        digitalWrite(relayPin2, LOW);
        
        c = 0;
        delayStart = currentMillis;
      }
      break;
    case 0:
      Serial.println(c);
      if (currentMillis - delayStart >= 3000) {
        digitalWrite(relayPin2, HIGH);
        c = 1;
        delayStart = currentMillis;
      }
      break;

    case 1:
      Serial.println(c);
      if (currentMillis - delayStart >= 1500) {
        
        digitalWrite(relayPin1, LOW);
        
        c = 2;
        delayStart = currentMillis;
        
      }
      break;

    case 2:
      Serial.println(c);
      JumlahOperan += 1;
      Serial.print("JumlahOperan : ");
      Serial.println(JumlahOperan);
      if (JumlahOperan == 4){
         c = 100;
         d = -1;
      }
      else{
        c = -1;
      }
      break;
  }


    switch (d) {
    case -1:
      digitalWrite(relayPin1, HIGH);
      digitalWrite(relayPin2, HIGH);
      digitalWrite(relayPin3, HIGH);
      if ((proximityValue == 0) && (currentMillis - delayStart >= 1000)) {
        Serial.println(d);
        digitalWrite(relayPin3, LOW);
        
        d = 0;
        delayStart = currentMillis;
      }
      break;
    case 0:
      if (currentMillis - delayStart >= 3000) {
        Serial.println(d);
        digitalWrite(relayPin3, HIGH);
        d = 1;
        delayStart = currentMillis;
      }
      break;

    case 1:
      digitalWrite(relayPin1, HIGH);
      digitalWrite(relayPin2, HIGH);
      digitalWrite(relayPin3, HIGH);
      if (currentMillis - delayStart >= 1500) {
        Serial.println(c);
        digitalWrite(relayPin1, LOW);
        JumlahOperan = 0;
        c = -1;
        d = 100;
        delayStart = currentMillis;
      }
      break;
    }
    
    
         
}

