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


void stop (){
  analogWrite(r_pwmx, 0);
  analogWrite(l_pwmx, 0);
  analogWrite(r_pwmy, 0);
  analogWrite(l_pwmy, 0);
  analogWrite(r_pwmz, 0);
  analogWrite(l_pwmz, 0);
}
