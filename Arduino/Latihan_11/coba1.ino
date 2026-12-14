void KananKiriBola(){
  baca_serial();
  if (sumbuX >= 350 && sumbuX <=450) {  
    stop();
  }
  if (sumbuX > 0 && sumbuX < 350) {  
    // putar_kiri();
    kiri_compas();
  }
        
  if (sumbuX > 450 && sumbuX < 800) {  
    // putar_kanan();
    kanan_compas();
  }

  if (sumbuX == 0) {  
    // putar_kanan();
    
    stop();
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



