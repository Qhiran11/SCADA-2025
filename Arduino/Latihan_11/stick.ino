String usbX;
String usbY;

void stick_usb(){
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
                stop();
            } else if (x == 0 && y == 1) {
                Serial.println("⬇️ Mundur");
                _mundur();
            } else if (x == 0 && y == 2) {
                Serial.println("⬆️ Maju");
                _maju();
                
            } else if (x == 1 && y == 0) {
                Serial.println("➡️ Kanan");
                _kanan();
                
            } else if (x == 2 && y == 0) {
                Serial.println("⬅️ Kiri");
                _kiri();
                
            } else {
                Serial.println("❓ Arah tidak dikenali");
            }

            if (x == 1 && y == 1) {
                Serial.println("🎯 Joystick di posisi tengah");
                belakang_1();
            }

            if (x == 2 && y == 2) {
                Serial.println("🎯 Joystick di posisi tengah");
                belakang_2();
            }

            if (x == 3 && y == 3) {
                Serial.println("🎯 Joystick di posisi tengah");
                stop();
            }
            
        }
    }
}