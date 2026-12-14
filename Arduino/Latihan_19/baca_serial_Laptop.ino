  int baca_serial(){
    if (Serial.available() >= 4) {  // 2 byte untuk X, 2 byte untuk Y
          sumbuX = (Serial.read() << 8) | Serial.read();  // Gabungkan 2 byte menjadi int16_t
          sumbuY = (Serial.read() << 8) | Serial.read();   
      }
  }


int roda_x;
int roda_y;
void maju_custom(){
    if (Serial.available() >= 4) {  // 2 byte untuk X, 2 byte untuk Y
      roda_y = (Serial.read() << 8) | Serial.read();  // Gabungkan 2 byte menjadi int16_t
      roda_x = (Serial.read() << 8) | Serial.read();   
    }
    analogWrite(l_pwmx, roda_x); /// roda kanan maju
    analogWrite(r_pwmy, roda_y); /// roda kiri maju
    
    
    analogWrite(r_pwmx, 0);
    analogWrite(l_pwmy, 0);
    
    analogWrite(l_pwmz, 0);
    analogWrite(r_pwmz, 0);
}