String usbX;
String usbY;

int x;
int y;

void stick_usb(){
  int proximityValue = digitalRead(proximityPin);
  
  if (Serial.available() > 0) {
        String input = Serial.readStringUntil('\n');  // Membaca data sampai newline
        input.trim();  // Menghapus karakter whitespace yang tidak diinginkan
        
        int commaIndex = input.indexOf(',');
        if (commaIndex != -1) {  // Pastikan format data benar
            usbX = input.substring(0, commaIndex);
            usbY = input.substring(commaIndex + 1);
            
            Serial.print("Data Diterima -> X: ");
            Serial.print(usbX);
            Serial.print(" | Y: ");
            Serial.println(usbY);

            // Konversi ke integer untuk kondisi
            int x = usbX.toInt();
            int y = usbY.toInt();

            // Kondisi berdasarkan nilai X dan Y
            if (x == 0 && y == 0) {
                Serial.println("🎯 Joystick di posisi tengah");
                // analogWrite(l_pwmx, 100);
                // analogWrite(r_pwmy, 100);
                // analogWrite(r_pwmx, 0);
                // analogWrite(l_pwmy, 0);
                // analogWrite(l_pwmz, 0);
                // analogWrite(r_pwmz, 0);
                stop();
            } else if (x == 0 && y == 1) {
                Serial.println("⬇️ Mundur");
                analogWrite(l_pwmx, 0);
                analogWrite(l_pwmy, 0);
                analogWrite(r_pwmx, 120);
                analogWrite(r_pwmy, 100);
                analogWrite(l_pwmz, 0);
                analogWrite(r_pwmz, 0);
                
            } else if (x == 0 && y == 2) {
                Serial.println("⬆️ Maju");
                analogWrite(l_pwmx, 120);
                analogWrite(l_pwmy, 100);
                analogWrite(r_pwmx, 0);
                analogWrite(r_pwmy, 0);
                analogWrite(l_pwmz, 0);
                analogWrite(r_pwmz, 0);
                // mundur_compas();
            } else if (x == 1 && y == 0) {
                Serial.println("➡️ Kanan");
                _kanan2();
                // kanan_compas();
                
            } else if (x == 2 && y == 0) {
                Serial.println("⬅️ Kiri");
                _kiri2();
                // kiri_compas();
                
            }else if (x == 5 && y == 1) {
                Serial.println("➡️ putar Kanan");
                analogWrite(l_pwmx, 0);
                analogWrite(l_pwmy, 60); //roda kiri maju
                analogWrite(r_pwmx, 60); // roda kanan mundur
                analogWrite(r_pwmy, 0);
                analogWrite(l_pwmz, 60);
                analogWrite(r_pwmz, 0); // roda belakang kanan
                // kanan_compas();
            }else if (x == 4 && y == 1) {
                Serial.println("⬅️ putar Kiri");
                analogWrite(l_pwmx, 60);
                analogWrite(l_pwmy, 0);
                analogWrite(r_pwmx, 0);
                analogWrite(r_pwmy, 60);
                analogWrite(l_pwmz, 0);
                analogWrite(r_pwmz, 60);
                // kiri_compas();
                
            }else {
                Serial.println("❓ Arah tidak dikenali");
            }


            
            // if (x == 1 && y == 1){
            //   digitalWrite(Relay_pin3, LOW);
            // }
            // else if (x == 3 && y == 3){
            //   digitalWrite(Relay_pin3, HIGH);
            // }

          
        }
    }

    if (proximityValue == 1 || (x == 3 && y == 3)) {
      digitalWrite(Relay_pin3, HIGH);
    }

    else if (proximityValue == 0 || (x == 1 && y == 1)) {
      Serial.println("Proximity value: 0");
      digitalWrite(Relay_pin3, LOW);
    }
}