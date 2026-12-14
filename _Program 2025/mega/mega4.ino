
// #include <Servo.h>
// Servo servoMotor1;

// int16_t r_pwmY; 
// int l_pwmY;

// // Pin Motor Kanan (X)
// int16_t r_pwmX;
// int l_pwmX;

// // Pin Motor Belakang (Z)
// int16_t r_pwmZ;
// int16_t l_pwmZ;


// int servo_1;
// int servo_2;

// int helper_pin;

// int r_eny = 39;
// int l_eny = 41;
// int r_pwmy = 6;
// int l_pwmy = 7;

// // Pin Motor Kanan (X)
// int r_enx = 35;
// int l_enx = 37;
// int r_pwmx = 4;
// int l_pwmx = 5;

// int r_enz = 43;
// int l_enz = 45;
// int r_pwmz = 8;
// int l_pwmz = 9;


// const int Relay_pin1 = 47;
// const int Relay_pin2 = 49;
// const int Relay_pin3 = 51;
// const int proximityPin = 52;
// const int Relay_pin4 = 53;

// void setup() {
//   Serial.begin(9600);
//   Serial1.begin(57600); 
//   // setup_pin_relay();
//   pinMode(proximityPin, INPUT); 

//   servoMotor1.attach(13);
//   servoMotor1.write(0);
//     // Inisialisasi I2C sebagai Maste
//   pinMode(r_eny, OUTPUT);
//   pinMode(l_eny, OUTPUT);
//   pinMode(r_pwmy, OUTPUT);
//   pinMode(l_pwmy, OUTPUT);
  
//   pinMode(r_enx, OUTPUT);
//   pinMode(l_enx, OUTPUT);
//   pinMode(r_pwmx, OUTPUT);
//   pinMode(l_pwmx, OUTPUT);


//   pinMode(r_enz, OUTPUT);
//   pinMode(l_enz, OUTPUT);
//   pinMode(r_pwmz, OUTPUT);
//   pinMode(l_pwmz, OUTPUT);

//   digitalWrite(r_eny, HIGH);
//   digitalWrite(l_eny, HIGH);
//   digitalWrite(r_enx, HIGH);
//   digitalWrite(l_enx, HIGH);
//   digitalWrite(r_enz, LOW);
//   digitalWrite(l_enz, LOW);
//   Serial.println("Monitoring data dari Modul Telemetri...");
// }

// bool ganti = false;
// unsigned long delayStart = 0;
// void loop() {
  
//   // unsigned long currentMillis = millis();
//   int proximityValue = digitalRead(proximityPin);
//   if (Serial1.available()) {
//     // ================== PERUBAHAN DIMULAI DI SINI ==================

//     // 1. Baca seluruh string sampai menemukan karakter newline ('\n')
//     String dataMasuk = Serial1.readStringUntil('\n');
    
//     // 2. Cari posisi karakter koma (',')
//     int posisiKoma = dataMasuk.indexOf(',');
    
//     // 3. Pastikan koma ditemukan untuk menghindari error
//     if (posisiKoma > 0) {
//       // Ambil bagian string sebelum koma
//       String string_satu = dataMasuk.substring(0, posisiKoma);
      
//       // Ambil bagian string setelah koma
//       String string_dua = dataMasuk.substring(posisiKoma + 1);
      
//       // 4. Ubah string menjadi integer dan simpan ke variabel
//       l_pwmX = string_satu.toInt();
//       l_pwmY = string_dua.toInt();
      

//       analogWrite(l_pwmx, l_pwmY);
//       analogWrite(l_pwmy, l_pwmX);
//       // 5. Tampilkan hasilnya di Serial Monitor untuk verifikasi
//       Serial.print("Data berhasil dipisah -> Nilai 1: ");
//       Serial.print(l_pwmX);
//       Serial.print(", Nilai 2: ");
//       Serial.println(l_pwmY);


//       // Sekarang Anda bisa menggunakan variabel nilai_satu dan nilai_dua
//       // untuk mengontrol motor atau komponen lainnya.
//       // Contoh:
//       // analogWrite(pinMotorKiri, nilai_satu);
//       // analogWrite(pinMotorKanan, nilai_dua);
//     }
//     // =================== PERUBAHAN SELESAI DI SINI ===================
//   }

//   analogWrite(r_pwmx, 0);
//   analogWrite(r_pwmy, 0);
  
//   // myservo.write(0);
//   // delay(500);
//   // myservo.write(180);
//   // delay(500);

// }




// void setup_pin_relay() {
  
//   pinMode(Relay_pin1, OUTPUT);
//   pinMode(Relay_pin2, OUTPUT);
//   pinMode(Relay_pin3, OUTPUT);
//   pinMode(Relay_pin4, OUTPUT);
 
//   digitalWrite(Relay_pin1, HIGH);
//   digitalWrite(Relay_pin2, HIGH);
//   digitalWrite(Relay_pin3, HIGH);
//   digitalWrite(Relay_pin4, HIGH); 
// }


