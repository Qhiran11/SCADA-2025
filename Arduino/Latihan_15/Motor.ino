
bool mil = false;
int perbaikan(){
  unsigned long currentMillis = millis();
  int a = bacaCMPS12();

  Serial.println(a);

  if(a > 1 && a <= 180){
        putar_kiri();
        delayStart = currentMillis;
      }
  if(a == 0 || a == 359 || a == 1 ){
      stop();
      if (currentMillis - delayStart >= 5000){
        Serial.println("selesai");
        stop();
        return 1;
      }
        
    }
  if(a > 180 && a < 359 ){
        putar_kanan();
        delayStart = currentMillis;
    }

}





void stop (){
  reset_nilai_compas();
  analogWrite(r_pwmx, 0);
  analogWrite(l_pwmx, 0);
  analogWrite(r_pwmy, 0);
  analogWrite(l_pwmy, 0);
  analogWrite(r_pwmz, 0);
  analogWrite(l_pwmz, 0);
}


void putar_kanan(){
    analogWrite(l_pwmx, 0);
    analogWrite(r_pwmx, 30);
    analogWrite(l_pwmy, 0);
    analogWrite(r_pwmy, 30);
    analogWrite(l_pwmz, 0);
    analogWrite(r_pwmz, 30);
}

void putar_kiri(){
    analogWrite(r_pwmx, 0);
    analogWrite(l_pwmx, 30);
    analogWrite(r_pwmy, 0);
    analogWrite(l_pwmy, 30);
    analogWrite(r_pwmz, 0);
    analogWrite(l_pwmz, 30);
}



