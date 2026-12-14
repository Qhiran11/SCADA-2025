// int d;
// void tendang(){
//   switch (d){
//       case -1:
//         KananKiriBola();
//         Serial.println(c);
//         digitalWrite(Relay_pin1, HIGH);
//         digitalWrite(Relay_pin2, LOW);
//         digitalWrite(Relay_pin3, HIGH);
//         digitalWrite(Relay_pin4, HIGH);
        
//         if(currentMillis - delayStart >= 1500){
//           delayStart = currentMillis;
//           c = 0;
          
//         }
//       break;
      
//       case 0:
//         Serial.println(c);
//         KananKiriBola();
//         if(proximityValue == 0){
//           digitalWrite(Relay_pin1, HIGH);
//           digitalWrite(Relay_pin2, LOW);
//           digitalWrite(Relay_pin3, HIGH);
//           digitalWrite(Relay_pin4, LOW);
//           delayStart = currentMillis;

//           c = 1;
          
//         }
//       break;
      
//       case 1:
//         Serial.println(c);
//         if((currentMillis - delayStart >= 1500) && (proximityValue == 0)){
//           delayStart = currentMillis;
//           stop();
//           digitalWrite(Relay_pin1, HIGH);
//           digitalWrite(Relay_pin2, HIGH);
//           digitalWrite(Relay_pin3, HIGH);
//           digitalWrite(Relay_pin4, LOW);
          
//           c = 2;
          
//         }
//         else if (proximityValue == 1){
//           KananKiriBola();
//         }
//       break;

//       case 2:
//         Serial.println(c);
//         if((currentMillis - delayStart >= 1500) && (proximityValue == 0)){
//           stop();
//           digitalWrite(Relay_pin1, LOW);
//           digitalWrite(Relay_pin2, HIGH);
//           digitalWrite(Relay_pin3, HIGH);
//           digitalWrite(Relay_pin4, LOW);
          
//           c = 3;
//         }
//       break;

//       case 3:
//         Serial.println(c);
//         KananKiriBola();
//         if((currentMillis - delayStart >= 500) && (proximityValue == 1)){
//           c = -1;
          
//         }
//       break;  
//     }
//   }