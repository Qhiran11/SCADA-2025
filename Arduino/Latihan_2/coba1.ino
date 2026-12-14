void cari_bola() {
    baca_serial();

        // Contoh respon berdasarkan data
        if (sumbuY == "1") {  
            maju_kamera();
        }
        if (sumbuY == "3") {  
            mundur_kamera();  
        }
        
        if (sumbuY == "2") {  
            // if (sumbuX == "1") {  
            //   putar_kiri();
            // }
            // if (sumbuX == "3") {  
            //     putar_kanan();
            // }
            
            // if (sumbuX == "2") {  
                stop();
            // }
        }
}



void Proximity(){
  int proximityValue = digitalRead(proximityPin);
  if (proximityValue == 1) {
    Serial.println("Proximity value: 1");
    digitalWrite(Relay_pin4, HIGH);
  }

  if (proximityValue == 0) {
    Serial.println("Proximity value: 0");
    digitalWrite(Relay_pin4, LOW);
  }
}
