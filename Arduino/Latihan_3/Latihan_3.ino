#include <Encoder.h>
#include <SoftwareSerial.h>
String receivedData = "";  // Menyimpan data yang diterima

// Pin Motor Kiri (Y)
int r_eny = 39;
int l_eny = 41;
int r_pwmy = 6;
int l_pwmy = 7;

// Pin Motor Kanan (X)
int r_enx = 35;
int l_enx = 37;
int r_pwmx = 4;
int l_pwmx = 5;

int r_enz = 43;
int l_enz = 45;
int r_pwmz = 8;
int l_pwmz = 9;

Encoder myEncoder1(3, 2);
unsigned long delayStart = 0;

//penendang
const int Relay_pin1 = 47;
const int Relay_pin2 = 49;
const int Relay_pin3 = 51;


// handling
const int proximityPin = 52;
const int Relay_pin4 = 53;

//servo
int derajat_servo = 0;

unsigned long start = 0;


//koordinat dari python
int x = 0;
int y = 0;

String sumbuX = "";
String sumbuY = "";

void setup() {

  
  Serial.begin(9600);
  setup_compas();

  // setupmpu();

  pinMode(proximityPin, INPUT);
  
  setupServo(13, 12);
  servo(2, 20);
  servo(1, 90);

  setup_pin_relay();

  // setup_pinMotor();

}

void loop() {
  
  cari_bola();
  // Proximity();
  // maju();
    
  // putar_kanan();
  // putar_kiri();


}


void baca_serial(){
  if (Serial.available() > 0) {
        String input = Serial.readStringUntil('\n');  // Membaca data sampai newline
        input.trim();  // Menghapus karakter whitespace yang tidak diinginkan
        int commaIndex = input.indexOf(',');

        sumbuX = input.substring(0, commaIndex);
        sumbuY = input.substring(commaIndex + 1);  
  }
}




// void cari_bola(){
  
//   baca_serial();
    
    

//     while (y == 3) { // Servo turun ke bawah
//       unsigned long currentMillis = millis();
//       if (currentMillis - delayStart >= 10 && derajat_servo < 40) {
//           delayStart = currentMillis;
//           derajat_servo += 1;
//           servo(2, derajat_servo);
          
//           Serial.println(derajat_servo);
//       }

//       baca_serial();

//       // Cek jika ada input baru dari Serial
//       if ( y == 2) {
//         break;  
//       }
//     }


//     while (y == 1) { // Servo turun ke bawah
//       unsigned long currentMillis = millis();
//       if (currentMillis - delayStart >= 10 && derajat_servo > 0) {
//           delayStart = currentMillis;
//           derajat_servo -= 1;
//           servo(2, derajat_servo);
          
//           Serial.println(derajat_servo);
//       }
//       baca_serial();

//       // Cek jika ada input baru dari Serial
//       if ( y == 2) {
//         break;  
//       }
//     }
  
  
// }





