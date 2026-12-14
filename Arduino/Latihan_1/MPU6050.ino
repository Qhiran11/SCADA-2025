


bool set = false;


void setupmpu(){
  Wire.begin();

  // Inisialisasi MPU6050
  mpu6050.begin();
  mpu6050.calcGyroOffsets(true); // Kalibrasi gyroscope
}


void sensor_accelero() {
  if (set == false){
    setupmpu();
    set = true;
  }
    
}