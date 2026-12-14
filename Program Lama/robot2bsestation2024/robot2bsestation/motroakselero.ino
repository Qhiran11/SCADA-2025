void kiri_1() {
        analogWrite(r_pwmx, 0);     // roda kanan mundur
        analogWrite(l_pwmx, 35);    // roda kanan maju (sebelumnya 70, diturunkan setengah)
        analogWrite(r_pwmy, 0);     // roda kiri maju
        analogWrite(l_pwmy, 32);    // roda kiri mundur (sebelumnya 65, diturunkan setengah)
        analogWrite(r_pwmz, 60);    // roda belakang kiri (sebelumnya 120, diturunkan setengah)
        analogWrite(l_pwmz, 0);     // roda belakang kanan
}


void kiri_2() {
    int angleZ = mpu6050.getAngleZ();
    //mpu6050.update();

    if (angleZ > 0) {
        analogWrite(r_pwmx, 0);    // roda kanan mundur
        analogWrite(l_pwmx, 52);   // roda kanan maju (sebelumnya 75, dikurangi 30%)
        analogWrite(r_pwmy, 0);    // roda kiri maju
        analogWrite(l_pwmy, 35);   // roda kiri mundur (sebelumnya 50, dikurangi 30%)
        analogWrite(r_pwmz, 98);   // roda belakang kiri (sebelumnya 140, dikurangi 30%)
        analogWrite(l_pwmz, 0);    // roda belakang kanan
    }

    if (angleZ < 0) {
        analogWrite(r_pwmx, 0);    // roda kanan mundur
        analogWrite(l_pwmx, 35);   // roda kanan maju (sebelumnya 50, dikurangi 30%)
        analogWrite(r_pwmy, 0);    // roda kiri maju
        analogWrite(l_pwmy, 49);   // roda kiri mundur (sebelumnya 70, dikurangi 30%)
        analogWrite(r_pwmz, 70);   // roda belakang kiri (sebelumnya 100, dikurangi 30%)
        analogWrite(l_pwmz, 0);    // roda belakang kanan
    }

    if (angleZ == 0) {
        analogWrite(r_pwmx, 0);    // roda kanan mundur
        analogWrite(l_pwmx, 49);   // roda kanan maju (sebelumnya 70, dikurangi 30%)
        analogWrite(r_pwmy, 0);    // roda kiri maju
        analogWrite(l_pwmy, 46);   // roda kiri mundur (sebelumnya 65, dikurangi 30%)
        analogWrite(r_pwmz, 84);   // roda belakang kiri (sebelumnya 120, dikurangi 30%)
        analogWrite(l_pwmz, 0);    // roda belakang kanan
    }
}



void kanan_1() {
       analogWrite(r_pwmx, 35);   // roda kanan mundur (sebelumnya 70, diturunkan setengah)
        analogWrite(l_pwmx, 0);    // roda kanan maju
        analogWrite(r_pwmy, 37);   // roda kiri maju (sebelumnya 75, diturunkan setengah)
        analogWrite(l_pwmy, 0);    // roda kiri mundur
        analogWrite(r_pwmz, 0);    // roda belakang kiri
        analogWrite(l_pwmz, 57);   // roda belakang kanan (sebelumnya 115, diturunkan setengah)
}

void kanan_2() {
    int angleZ = mpu6050.getAngleZ();
    //mpu6050.update();

    if (angleZ > 0) {
        analogWrite(r_pwmx, 42);   // roda kanan mundur (sebelumnya 60, dikurangi 30%)
        analogWrite(l_pwmx, 0);    // roda kanan maju
        analogWrite(r_pwmy, 52);   // roda kiri maju (sebelumnya 75, dikurangi 30%)
        analogWrite(l_pwmy, 0);    // roda kiri mundur
        analogWrite(r_pwmz, 0);    // roda belakang kiri
        analogWrite(l_pwmz, 77);   // roda belakang kanan (sebelumnya 110, dikurangi 30%)
    }

    if (angleZ < 0) {
        analogWrite(r_pwmx, 46);   // roda kanan mundur (sebelumnya 65, dikurangi 30%)
        analogWrite(l_pwmx, 0);    // roda kanan maju
        analogWrite(r_pwmy, 46);   // roda kiri maju (sebelumnya 65, dikurangi 30%)
        analogWrite(l_pwmy, 0);    // roda kiri mundur
        analogWrite(r_pwmz, 0);    // roda belakang kiri
        analogWrite(l_pwmz, 84);   // roda belakang kanan (sebelumnya 120, dikurangi 30%)
    }

    if (angleZ == 0) {
        analogWrite(r_pwmx, 49);   // roda kanan mundur (sebelumnya 70, dikurangi 30%)
        analogWrite(l_pwmx, 0);    // roda kanan maju
        analogWrite(r_pwmy, 52);   // roda kiri maju (sebelumnya 75, dikurangi 30%)
        analogWrite(l_pwmy, 0);    // roda kiri mundur
        analogWrite(r_pwmz, 0);    // roda belakang kiri
        analogWrite(l_pwmz, 80);   // roda belakang kanan (sebelumnya 115, dikurangi 30%)
    }
}


void Perbaikan(){
    int angleZ = mpu6050.getAngleZ();
    //mpu6050.update();
  if (angleZ == 0) {
    analogWrite(r_pwmx, 0);//roda kanan mundur
    analogWrite(l_pwmx, 0);//roda kanan maju
    analogWrite(r_pwmy, 0);//roda kiri maju
    analogWrite(l_pwmy, 0);//roda kiri mundur
    analogWrite(r_pwmz, 0);//Maju
    analogWrite(l_pwmz, 0);//Mundur
  }

  if (angleZ > 0) {
    analogWrite(r_pwmx, 20);//roda kanan mundur
    analogWrite(l_pwmx, 0);//roda kanan maju
    analogWrite(r_pwmy, 20);//roda kiri maju
    analogWrite(l_pwmy, 0);//roda kiri mundur
    analogWrite(r_pwmz, 20);//roda belakang kiri
    analogWrite(l_pwmz, 0);//roda belakang kanan
  }

  if (angleZ < 0) {
    analogWrite(r_pwmx, 0);//roda kanan mundur
    analogWrite(l_pwmx, 20);//roda kanan maju
    analogWrite(r_pwmy, 0);//roda kiri maju
    analogWrite(l_pwmy, 20);//roda kiri mundur
    analogWrite(r_pwmz, 0);//roda belakang kiri
    analogWrite(l_pwmz, 20);//roda belakang kanan
  }
}


void Perbaikan_2(){
    int angleZ = mpu6050.getAngleZ();
   // mpu6050.update();
  if (angleZ == -3) {
    analogWrite(r_pwmx, 0);//roda kanan mundur
    analogWrite(l_pwmx, 0);//roda kanan maju
    analogWrite(r_pwmy, 0);//roda kiri maju
    analogWrite(l_pwmy, 0);//roda kiri mundur
    analogWrite(r_pwmz, 0);//Maju
    analogWrite(l_pwmz, 0);//Mundur
  }

  if (angleZ > -3) {
    analogWrite(r_pwmx, 20);//roda kanan mundur
    analogWrite(l_pwmx, 0);//roda kanan maju
    analogWrite(r_pwmy, 20);//roda kiri maju
    analogWrite(l_pwmy, 0);//roda kiri mundur
    analogWrite(r_pwmz, 20);//roda belakang kiri
    analogWrite(l_pwmz, 0);//roda belakang kanan
  }

  if (angleZ < -3) {
    analogWrite(r_pwmx, 0);//roda kanan mundur
    analogWrite(l_pwmx, 20);//roda kanan maju
    analogWrite(r_pwmy, 0);//roda kiri maju
    analogWrite(l_pwmy, 20);//roda kiri mundur
    analogWrite(r_pwmz, 0);//roda belakang kiri
    analogWrite(l_pwmz, 20);//roda belakang kanan
  }
}
