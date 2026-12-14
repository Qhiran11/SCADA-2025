int a = 40;


void setup() {
  Serial.begin(9600);
  pinMode( a, OUTPUT);

}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n'); // Baca hingga karakter '\n' (newline)
    input.trim(); // Hapus spasi kosong atau karakter '\r'

    if (input.length() == 0) {
      return; // Abaikan jika input kosong
    }

    int angle = input.toInt(); // Konversi string ke integer

    if (angle <= 0) {
      digitalWrite(a, HIGH);
      Serial.print("angle : ");
      Serial.println(angle);
    } else {
      digitalWrite(a, LOW);
      Serial.print("angle : ");
      Serial.println(angle);
    }
  }

}
