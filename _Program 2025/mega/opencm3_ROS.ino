// #include <Arduino.h>
// // Menyertakan pustaka untuk motor servo Dynamixel
// #include <Dynamixel.h>

// // Mendefinisikan bus serial yang digunakan (asumsi sama dengan program asli)
// #define DXL_BUS_SERIAL1 1

// // Tentukan ID servo yang ingin dikontrol
// int servoID = 21;

// int16_t r_pwmy; 
// int16_t l_pwmy;

// // Pin Motor Kanan (X)
// int16_t r_pwmx;
// int16_t l_pwmx;

// // Pin Motor Belakang (Z)
// int16_t r_pwmz;
// int16_t l_pwmz;


// int16_t servo_1;
// int16_t servo_2;

// int helper_pin;

// // Buat objek Dynamixel. Kita hanya butuh satu karena targetnya spesifik.
// Dynamixel Dxl(DXL_BUS_SERIAL1);

// void setup() {
//   Serial.begin(115200);
//   // Memulai komunikasi Dynamixel dengan baudrate 1Mbps (pilihan 3)
//   Dxl.begin(3);
  
//   // PENTING: Atur protokol komunikasi ke Tipe 2 untuk servo ID 22 (XL-320)
//   Dxl.setPacketType(DXL_PACKET_TYPE2);

//   // Atur mode servo ke mode posisi (joint mode)
//   Dxl.jointMode(servoID);
//   Dxl.writeWord(servoID, 104, 0); 
  
// }

// void loop() {
// //  // Perintahkan servo ID 22 untuk bergerak ke posisi 400
// //  // Ini adalah padanan dari "servo.write()"
// //  Dxl.goalPosition(servoID, 0);
// //  delay(1500); // Tunggu 1.5 detik
// //
// //  // Perintahkan servo ID 22 untuk bergerak ke posisi 600
//   Dxl.goalPosition(servoID, 310); /// minimal tangan turun 
// //  Dxl.goalPosition(servoID, 800);  // maximal tangan naik 
// //  delay(1500); // Tunggu 1.5 detik
// }