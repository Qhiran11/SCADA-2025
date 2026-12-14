int perbaikan(){
  if(angleZ < 180 && angleZ > 1){
        putar_kiri();
        // delayStart = currentMillis;
      }
  if(angleZ == 0 || angleZ == 359 || angleZ == 1 ){
      stop();
    //   if (currentMillis - delayStart >= 5000){
    //     Serial.println("selesai");
    //     stop();
        // return 1;
    //   }
    }
  if(angleZ > 180 && angleZ < 359 ){
        putar_kanan();
        // delayStart = currentMillis;
    }

}


int shoot(int derajat){

  // if (derajat >= 180){
  //   if (a < derajat ){}
  //   if (a == derajat || a == derajat - 1 || a == derajat + 1 ){stop();}
  //   if (){}
  // }
  
  if(angleZ < derajat - 1 ){
        putar_kanan();
        // delayStart = currentMillis;
      }
  if(angleZ == derajat || angleZ == derajat - 1 || angleZ == derajat + 1 ){
      stop();
        
    }
  if(angleZ > derajat + 180 && angleZ < 360){
        putar_kiri();
        // delayStart = currentMillis;
    }
}


