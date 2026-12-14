void reset() {
  myEncoder1.write(0);
}


  void maju_1(){
    Serial.println("command_pin1");
    analogWrite(r_pwmx, 0);//roda kanan mundur
    analogWrite(l_pwmx, 90);//roda kanan maju
    analogWrite(r_pwmy, 100);//roda kiri maju
    analogWrite(l_pwmy, 0);//roda kiri mundur
    analogWrite(r_pwmz, 0);//Maju
    analogWrite(l_pwmz, 0);//Mundur
  }

  void maju_3(){
    Serial.println("command_pin3");
    analogWrite(r_pwmx, 0);//roda kanan mundur
    analogWrite(l_pwmx, 100);//roda kanan maju
    analogWrite(r_pwmy, 90);//roda kiri maju
    analogWrite(l_pwmy, 0);//roda kiri mundur
    analogWrite(r_pwmz, 0);//roda belakang kanan
    analogWrite(l_pwmz, 0);//roda belakang kiri
  }

  void maju_2() {
    Serial.println("command_pin2");
    analogWrite(r_pwmx, 0);//roda kanan mundur
    analogWrite(l_pwmx, 90);//roda kanan maju
    analogWrite(r_pwmy, 110);//roda kiri maju
    analogWrite(l_pwmy, 0);//roda kiri mundur
    analogWrite(r_pwmz, 0);//roda belakang kanan
    analogWrite(l_pwmz, 0);//roda belakang kiri
  }
  

  void kiri () {
    int angleZ = mpu6050.getAngleZ();
    mpu6050.update();
    if (angleZ > 0) {
    analogWrite(r_pwmx, 0);//roda kanan mundur
    analogWrite(l_pwmx, 75);//roda kanan maju 
    analogWrite(r_pwmy, 0);//roda  kiri maju
    analogWrite(l_pwmy, 50);//roda kiri mundur
    analogWrite(r_pwmz, 140);//roda belakang kiri 
    analogWrite(l_pwmz, 0);//roda belakang kanan 
    }

    if (angleZ < 0){
    analogWrite(r_pwmx, 0);//roda kanan mundur
    analogWrite(l_pwmx, 50);//roda kanan maju 
    analogWrite(r_pwmy, 0);//roda  kiri maju
    analogWrite(l_pwmy, 70);//roda kiri mundur
    analogWrite(r_pwmz, 100);//roda belakang kiri
    analogWrite(l_pwmz, 0);//roda belakang kanan+
    }

    if (angleZ  == 0  ){
    analogWrite(r_pwmx, 0);//roda kanan mundur
    analogWrite(l_pwmx, 70);//roda kanan maju 
    analogWrite(r_pwmy, 0);//roda  kiri maju
    analogWrite(l_pwmy, 65);//roda kiri mundur
    analogWrite(r_pwmz, 120);//roda belakang kiri 
    analogWrite(l_pwmz, 0);//roda belakang kanan
    }
 }

 void kanan(){
    int angleZ = mpu6050.getAngleZ();
    mpu6050.update();
    if (angleZ > 0) {
    analogWrite(r_pwmx, 60);//roda kanan mundur
    analogWrite(l_pwmx, 0);//roda kanan maju 
    analogWrite(r_pwmy, 75);//roda  kiri maju
    analogWrite(l_pwmy, 0);//roda kiri mundur
    analogWrite(r_pwmz, 0);//roda belakang kiri 
    analogWrite(l_pwmz, 110);//roda belakang kanan 
    }

    if (angleZ < 0){
    analogWrite(r_pwmx, 65);//roda kanan mundur
    analogWrite(l_pwmx, 0);//roda kanan maju
    analogWrite(r_pwmy, 65);//roda  kiri maju
    analogWrite(l_pwmy, 0);//roda kiri mundur
    analogWrite(r_pwmz, 0);//roda belakang kiri 
    analogWrite(l_pwmz, 120);//roda belakang kanan 
    }

    if (angleZ == 0 ){
    analogWrite(r_pwmx, 70);//roda kanan mundur
    analogWrite(l_pwmx, 0);//roda kanan maju 
    analogWrite(r_pwmy, 75);//roda  kiri maju
    analogWrite(l_pwmy, 0);//roda kiri mundur
    analogWrite(r_pwmz, 0);//roda belakang kiri 
    analogWrite(l_pwmz, 115);//roda belakang kanan 
    }
 }  

 void stop (){
    analogWrite(r_pwmz, 0);//roda kanan mundur
    analogWrite(l_pwmz, 0);//roda kanan maju
    analogWrite(r_pwmx, 0);//roda kiri maju
    analogWrite(l_pwmx, 0);//roda kiri mundur
    analogWrite(r_pwmy, 0);//roda belakang kiri
    analogWrite(l_pwmy, 0);//roda belakang kanan
}


void putar_kanan(){
    analogWrite(r_pwmx, 20);  //roda kanan mundur
    analogWrite(l_pwmx, 0);   //roda kanan maju 
    analogWrite(r_pwmy, 20);   //roda kiri maju
    analogWrite(l_pwmy, 0);  //roda kiri mundur
    analogWrite(r_pwmz, 20);   //roda belakang kiri
    analogWrite(l_pwmz, 0);   //roda belakang kanan
  }

void putar_kiri(){
    analogWrite(r_pwmx, 0);  //roda kanan mundur
    analogWrite(l_pwmx, 20);   //roda kanan maju
    analogWrite(r_pwmy, 0);   //roda kiri maju
    analogWrite(l_pwmy, 20);  //roda kiri mundur
    analogWrite(r_pwmz, 0);   //roda belakang kiri
    analogWrite(l_pwmz, 20);   //roda belakang kanan
  }