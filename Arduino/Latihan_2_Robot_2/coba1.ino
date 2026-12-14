void KananKiriBola(){
  baca_serial();
  if (sumbuX > 0 && sumbuX <= 200) {  
    _kiri();
  }
  if (sumbuX > 200 && sumbuX < 360) {  
    // putar_kiri();
    // kiri_compas();
    _kiri2();
  }
        
  if (sumbuX >= 360 && sumbuX <=440 || sumbuX == 0) {  
    stop();
  }
  if (sumbuX > 440 && sumbuX < 600) {  
    // putar_kiri();
    // kiri_compas();
    _kanan2();
  }
        
  if (sumbuX >= 600 && sumbuX < 800) {  
    // putar_kanan();
    // kanan_compas();
    _kanan();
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