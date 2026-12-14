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

Encoder myEncoderX(2, 3);
Encoder myEncoderZ(19, 18);
unsigned long delayStart = 0;

//penendang
const int Relay_pin1 = 47;
const int Relay_pin2 = 49;
const int Relay_pin3 = 51;

int16_t sumbuX = 0;
int16_t sumbuY = 0;


// handling
const int proximityPin = 52;
const int Relay_pin4 = 53;

//servo
int derajat_servo = 0;

unsigned long start = 0;


//koordinat dari python
int x = 0;
int y = 0;

int angleZ;

void setup() {

  
  Serial.begin(9600);
  setup_compas();

  // setupmpu();

  pinMode(proximityPin, INPUT);
  
  setupServo(13, 12);
  servo(2, 30);
  servo(1, 0);

  setup_pin_relay();

  // setup_pinMotor();
  // kanan_compas();

}

int tes = -1;
int c = -1;
bool d = false;

void loop() {
  
  long encoderX = myEncoderX.read(); // Baca nilai encoder
  long encoderZ = myEncoderZ.read(); // Baca nilai encoder
  int proximityValue = digitalRead(proximityPin);
  // Serial.println(encoderZ);
  // Serial.println(encoderX);
  // cari_bola();

  // if (encoderZ <= -5000)kanan_compas();
  // if(encoderZ >= 5000)kiri_compas();
  
  cari_bola();
  // Proximity();
  // maju();
  // maju_compas();
  // mundur_compas();
  // kanan_compas();
  // maju_kamera();
  
  // if (proximityValue == 0){
  //    digitalWrite(Relay_pin4, LOW);
  //   //  delay(500);
  //   //  kiri_compas();
  // }
  // if (proximityValue == 1){
  //   digitalWrite(Relay_pin4, HIGH);
  // } 
  // kiri_compas();
  
  // bacaCMPS12();
  // stick_usb();
    
  // putar_kanan();
  // putar_kiri();

  // switch (tes){
  //   case -1:
  //   kiri_compas();
  //     if (encoderZ <= -4000){
  //       kanan_compas();
  //       tes = 0;
  //     }
  //   break;

  //   case 0:
  //     kanan_compas();
  //     if (encoderZ >= 40){
  //       kiri_compas();
  //       tes = -1;
  //     }
  //   break;

  // }
  



}


void baca_serial(){
  if (Serial.available() >= 4) {  // 2 byte untuk X, 2 byte untuk Y
        sumbuX = (Serial.read() << 8) | Serial.read();  // Gabungkan 2 byte menjadi int16_t
        sumbuY = (Serial.read() << 8) | Serial.read();

    }
}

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











