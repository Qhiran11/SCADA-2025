
// #include <stdint.h> 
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

// void setup() {
//   Serial.begin(9600);
//   Serial1.begin(57600);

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
//   Serial.print("mulai");


// }

// void loop() {
//   // PENGECEKAN YANG BENAR: Tunggu sampai ada 18 byte data
//   if (Serial1.available() >= 6) {
//     // Logika unpacking Anda sudah benar, tidak perlu diubah
//     l_pwmY = (Serial1.read() << 8) | Serial1.read();
//     l_pwmX = (Serial1.read() << 8) | Serial1.read();
    
//     l_pwmZ = (Serial1.read() << 8) | Serial1.read();
//     analogWrite(l_pwmx, l_pwmX);
//     analogWrite(l_pwmy, l_pwmY);    // === KIRIM DATA KE NANO ===
//     // servoMotor1.write(r_pwmY);
//     // Teruskan nilai helper_pin ke Nano melalui Serial1
//     // myservo.write(servo_1);
//     Serial.print("Data : l_pwmX : ");
//     Serial.print(l_pwmX);
//     Serial.print("  ||  l_pwmY : ");
//     Serial.println(l_pwmY);
    
//     // printReceivedData();
//   }
//   // if (Serial.available() >= 4) {  // 2 byte untuk X, 2 byte untuk Y
//   //     l_pwmX = (Serial.read() << 8) | Serial.read();  // Gabungkan 2 byte menjadi int16_t
//   //     l_pwmY = (Serial.read() << 8) | Serial.read();   
//   //     analogWrite(l_pwmx, l_pwmY);
//   //     analogWrite(l_pwmy, l_pwmX);
//   //     // myservo.write(l_pwmX);
//   // }
//   // analogWrite(l_pwmx, 100);
//   // analogWrite(l_pwmy, 100);

//   analogWrite(r_pwmx, 0);
//   analogWrite(r_pwmy, 0);
  
//   // myservo.write(0);
//   // delay(500);
//   // myservo.write(180);
//   // delay(500);
// }


