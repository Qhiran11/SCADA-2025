void KananKiriBola(unsigned long currentMillis){
  baca_serial();
  if (sumbuX >= 365 && sumbuX <=435 || sumbuX == 0) {  
    stop();
  }
  if (sumbuX > 0 && sumbuX < 365) {  
    kiri_compas();
    
  }
        
  if (sumbuX > 435 && sumbuX < 800) {  
    kanan_compas();
    
  }

}

void cari_bola() {
  baca_serial();   
  if (sumbuX >= 350 && sumbuX <=450) {  
    stop();
  }
  if (sumbuX > 0 && sumbuX < 350) {  
    putar_kiri();
    // kiri_compas();
  }
        
  if (sumbuX > 450 && sumbuX < 800) {  
    putar_kanan();
    // kanan_compas();
  }
  
}



