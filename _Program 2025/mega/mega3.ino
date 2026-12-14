

// #include <stdint.h> 
// #include <Servo.h>
// Servo servoMotor1;

// int16_t r_pwmY; 
// int16_t l_pwmY;

// // Pin Motor Kanan (X)
// int16_t r_pwmX;
// int16_t l_pwmX;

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
//   setup_pin_relay();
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

//   // if (Serial1.read() == '~') {
  
//   // 2. Setelah Start Byte ditemukan, tunggu sampai 4 byte data berikutnya tiba.
//   // Kita beri batas waktu (timeout) untuk mencegah program macet selamanya.
//   // unsigned long startTime = millis();
//   // while (Serial1.available() < 4) {
//   //   if (millis() - startTime > 100) { // Timeout 100 milidetik
//   //     Serial.println("Timeout: Data tidak lengkap setelah Start Byte.");
//   //     return; // Keluar dari loop jika data tidak kunjung datang
//   //   }
//   // }
//   if (Serial1.available() >= 4) {  // 2 byte untuk X, 2 byte untuk Y
//       l_pwmX = (Serial1.read() << 8) | Serial1.read();  // Gabungkan 2 byte menjadi int16_t
//       l_pwmY = (Serial1.read() << 8) | Serial1.read();   
//       analogWrite(l_pwmx, l_pwmY);
//       analogWrite(l_pwmy, l_pwmX);
//       digitalWrite(Relay_pin3, HIGH);
//       digitalWrite(Relay_pin2, HIGH);
      
      
//       Serial.print("Data : l_pwmX : ");
//       Serial.print(l_pwmX);
//       Serial.print("  ||  l_pwmX : ");
//       Serial.println(l_pwmY);
      

//       // ganti = false;
//       // myservo.write(l_pwmX);
//   }
  

//   // if (proximityValue == 1){
//   //   ganti = false;
//   // }
//   // else {ganti = true;}


//   // if (proximityValue == 0){
//   //   // ganti = true;
//   //   analogWrite(l_pwmx, 0);
//   //   analogWrite(l_pwmy, 0); 
//   // }

//   // if (ganti == true){
//   //   analogWrite(l_pwmx, 0);
//   //   analogWrite(l_pwmy, 0); 
//   //   digitalWrite(Relay_pin3, LOW);
//   //   delay(1000);
//   //   digitalWrite(Relay_pin3, HIGH);
//   //   delay(300);
//   //   digitalWrite(Relay_pin2, LOW);
//   // }

//   // Serial.println(proximityValue);
//   // analogWrite(l_pwmx, 100);
//   // analogWrite(l_pwmy, 100);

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


