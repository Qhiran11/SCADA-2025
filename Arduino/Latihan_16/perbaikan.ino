int perbaikan(int a){
  if(a < 180 && a > 1){
        putar_kiri();
        // delayStart = currentMillis;
      }
  if(a == 0 || a == 359 || a == 1 ){
      stop();
    //   if (currentMillis - delayStart >= 5000){
    //     Serial.println("selesai");
    //     stop();
    //     return 1;
    //   }
    }
  if(a > 180 && a < 359 ){
        putar_kanan();
        // delayStart = currentMillis;
    }

}


int shoot(int derajat){
  int a = bacaCMPS12();

  if (derajat >= 180){
    if (a < derajat ){}
    if (a == derajat || a == derajat - 1 || a == derajat + 1 ){stop();}
    if (){}
  }
  
  if(a < derajat - 1){
        putar_kiri();
        // delayStart = currentMillis;
      }
  if(a == derajat || a == derajat - 1 || a == derajat + 1 ){
      stop();
        
    }
  if(a > derajat + 180 && a < 360){
        putar_kanan();
        // delayStart = currentMillis;
    }
}


