// const int relayPin1 = 47;
// const int relayPin2 = 49;
// const int relayPin3 = 51;
// const int relayPin4 = 53;
// const int proximityPin = 52;

// int JumlahOperan;

// void setup() {
  
//   Serial.begin(9600);
//   // setUP();

//   pinMode(proximityPin, INPUT);
  
// }

// unsigned long delayStart = 0;  // Stores the start time of a delay
// int c = -1;
// int d = 100;

// void loop() {
//   unsigned long currentMillis = millis();
  
//   int proximityValue = digitalRead(proximityPin);


//   switch (c) {
//     case -1:
//       if (currentMillis - delayStart >= 1500) {
//         Serial.println(c);
//         c = 0;
//         delayStart = currentMillis;
//       }
//       break;

//     case 0:
//       if (currentMillis - delayStart >= 3000) {
//         Serial.println(c);  
//         c = 1;
//         delayStart = currentMillis;
//       }
//       break;

//     case 1:
//       if (currentMillis - delayStart >= 1500) {
//         Serial.println(c);
//         c = 2;
//         delayStart = currentMillis;
        
//       }
//       break;

//     case 2:
//       Serial.println(c);
//       JumlahOperan += 1;
//       Serial.print("JumlahOperan : ");
//       Serial.println(JumlahOperan);
//       if (JumlahOperan == 4){
//          c = 100;
//          d = -1;
         
//       }
//       else{
//         c = -1;
//       }
      
//       break;
      
    
//   }
         
// }

