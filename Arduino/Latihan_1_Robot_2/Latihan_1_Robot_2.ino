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
  servo(2, 20);
  servo(1, 0);

  setup_pin_relay();

  // setup_pinMotor();
  // kanan_compas();

}

int tes = -1;
int c = -1;
bool d = false;

void loop() {
  // unsigned long currentMillis = millis();
  // bacaCMPS12();
  long encoderX = myEncoderX.read(); // Baca nilai encoder
  long encoderZ = myEncoderZ.read(); // Baca nilai encoder
  // Serial.println(encoderZ);
  // Serial.println(encoderX);
  

  // if (encoderZ <= -5000)kanan_compas();
  // if(encoderZ >= 5000)kiri_compas();
  
  // cari_bola();
  // cari_bola();
  // Proximity();
  // maju();
  // maju_compas();
  // mundur_compas();
  // kanan_compas();
  // kiri_compas();
  // bacaCMPS12();
  stick_usb();
    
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
                analogWrite(l_pwmx, 0);
                analogWrite(l_pwmy, 50); // kiri mundur
                analogWrite(r_pwmx, 60); // kanan maju
                analogWrite(r_pwmy, 0);
                analogWrite(l_pwmz, 0);
                analogWrite(r_pwmz, 100); // belakang kanan
                // kanan_compas();
                
            } else if (x == 2 && y == 0) {
                Serial.println("⬅️ Kiri");
                analogWrite(l_pwmx, 60); // kanan maju
                analogWrite(l_pwmy, 0); // kiri mundur
                analogWrite(r_pwmx, 0);
                analogWrite(r_pwmy, 50);
                analogWrite(l_pwmz, 100);
                analogWrite(r_pwmz, 0);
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





