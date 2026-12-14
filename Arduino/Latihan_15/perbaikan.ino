int maju_kamera(){
  baca_serial();
  if (sumbuX > 0 && sumbuX <= 200) {  
    maju_custom(130, 80);
  }
  if (sumbuX > 200 && sumbuX < 360) {  
    maju_custom(122, 90);
  }
        
  if (sumbuX >= 360 && sumbuX <=440) {  
    maju_custom(112, 100);
  }
  if (sumbuX > 440 && sumbuX < 600) {  
    maju_custom(90, 122);
  }
        
  if (sumbuX >= 600 && sumbuX < 800) {  
    maju_custom(80, 130);
  }

  if (sumbuX == 0){
    putar_kiri();
  }

}




void maju_custom(int roda_x, int roda_y){
    analogWrite(l_pwmx, roda_x); /// roda kanan maju
    analogWrite(r_pwmy, roda_y); /// roda kiri maju
    
    
    analogWrite(r_pwmx, 0);
    analogWrite(l_pwmy, 0);
    
    analogWrite(l_pwmz, 0);
    analogWrite(r_pwmz, 0);
}