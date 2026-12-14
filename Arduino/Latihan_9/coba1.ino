void KananKiriBola(){
  baca_serial();
  if (sumbuX >= 350 && sumbuX <=450) {  
    stop();
  }
  if (sumbuX > 0 && sumbuX < 350) {  
    // putar_kiri();
    kiri_compas();

  }
        
  if (sumbuX > 450 && sumbuX < 800) {  
    // putar_kanan();
    
    kanan_compas();
  }
  if (sumbuX == 0) {  
    // putar_kanan();
    
    stop();
  }
}





void cari_bola() {
    unsigned long currentMillis = millis();
    int proximityValue = digitalRead(proximityPin);
    baca_serial();
    // switch (c) {
    //   case -1:
        
    //     digitalWrite(Relay_pin3, LOW);
    //     delayStart = currentMillis;
    //     c = 1;
    //     Serial.println(c);
    //     break;
      
    //   case 1:
    //     if (currentMillis - delayStart >= 5000) {
    //       digitalWrite(Relay_pin3, HIGH);  
    //       delayStart = currentMillis;
    //       c = 2;
    //       Serial.println(c);
    //     }
        
    //     break;
    //   case 2:
        
    //     if (currentMillis - delayStart >= 500) {
    //       digitalWrite(Relay_pin1, LOW);
    //       delayStart = currentMillis;
    //       c = 3;
    //       Serial.println(c);
    //     }
        
    //     break;
    //   case 3:
    //     if (currentMillis - delayStart >= 500) {
    //       digitalWrite(Relay_pin1, HIGH);
    //       c = -1;
    //       Serial.println(c);
    //     }
        
    //     break;
    // }

  if (sumbuX >= 350 && sumbuX <=450) {  
    stop();
  }
  if (sumbuX > 0 && sumbuX < 350) {  
    putar_kiri();
    // kiri_compas();

  }
        
  if (sumbuX > 450 && sumbuX < 800) {  
    putar_kanan();
    
    // kanan_compas();
  }
}



