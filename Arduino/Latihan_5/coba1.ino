
void cari_bola() {
    unsigned long currentMillis = millis();
    int proximityValue = digitalRead(proximityPin);
    baca_serial();

    if (proximityValue == 1) {
      digitalWrite(Relay_pin1, HIGH);
      digitalWrite(Relay_pin2, HIGH);
      digitalWrite(Relay_pin3, HIGH);
      digitalWrite(Relay_pin4, HIGH);
      d = false;
    }

    if (proximityValue == 0) {
      digitalWrite(Relay_pin4, LOW);
      d = true;
    }

    if (d){
      switch (c) {
      case -1:
        
        digitalWrite(Relay_pin3, LOW);
        delayStart = currentMillis;
        c = 1;
        Serial.println(c);
        break;
      
      case 1:
        if (currentMillis - delayStart >= 5000) {
          digitalWrite(Relay_pin3, HIGH);  
          delayStart = currentMillis;
          c = 2;
          Serial.println(c);
        }
        
        break;
      case 2:
        
        if (currentMillis - delayStart >= 500) {
          digitalWrite(Relay_pin1, LOW);
          delayStart = currentMillis;
          c = 3;
          Serial.println(c);
        }
        
        break;
      case 3:
        if (currentMillis - delayStart >= 500) {
          digitalWrite(Relay_pin1, HIGH);
          c = -1;
          Serial.println(c);
        }
        
        break;
    }

    }
    

    

        // Contoh respon berdasarkan data
        if (sumbuX >= 350 && sumbuX <=450) {  
            stop();
        }
        if (sumbuX > 0 && sumbuX < 350) {  
            putar_kiri();
        }
        
        if (sumbuX > 450 && sumbuX < 800) {  
            putar_kanan();
        }
}


void cari_bola1(){
  baca_serial();
  if (sumbuX >= 350 && sumbuX <=450) {  
            stop();
        }
        if (sumbuX > 0 && sumbuX < 350) {  
            putar_kiri();
        }
        
        if (sumbuX > 450 && sumbuX < 800) {  
            putar_kanan();
        }
}

// void cari_bola2(){
//   baca_serial();
//   if (sumbuX >= 350 && sumbuX <=450) {  
//       stop();
//     }
//   else if (sumbuX > 0 && sumbuX < 350) {  
//       putar_kiri();
//     }
        
//   else if (sumbuX > 450 && sumbuX < 800) {  
//       putar_kanan();
//     }

//   else if{

//     }
//   else if{

//     }
//   else if{

//     }
//   else if{

//     }
//   else if{

//     }
//   else if{

//     }
  
// }

// void Proximity(){
  
//   if (proximityValue == 1) {
//     Serial.println("Proximity value: 1");
//     digitalWrite(Relay_pin4, HIGH);
//   }

//   if (proximityValue == 0) {
//     Serial.println("Proximity value: 0");
//     digitalWrite(Relay_pin4, LOW);
//   }
// }
