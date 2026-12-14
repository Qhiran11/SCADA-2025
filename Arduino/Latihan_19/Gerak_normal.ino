void _maju(){
    analogWrite(l_pwmx, 112); /// roda kanan maju
    analogWrite(r_pwmy, 100); /// roda kiri maju
    
    
    analogWrite(r_pwmx, 0);
    analogWrite(l_pwmy, 0);
    
    analogWrite(l_pwmz, 0);
    analogWrite(r_pwmz, 0);
}


void _mundur(){
    analogWrite(r_pwmx, 120);
    analogWrite(l_pwmy, 100);
    
    
    analogWrite(l_pwmx, 0);
    analogWrite(r_pwmy, 0);
    
    analogWrite(l_pwmz, 0);
    analogWrite(r_pwmz, 0);
}

void _kanan(){
    analogWrite(l_pwmx, 0);
    analogWrite(r_pwmx, 70);

    analogWrite(l_pwmy, 0);
    analogWrite(r_pwmy, 50);

    analogWrite(l_pwmz, 100);
    analogWrite(r_pwmz, 0);
}

void _kiri(){
    analogWrite(r_pwmx, 0);
    analogWrite(l_pwmx, 70);

    analogWrite(r_pwmy, 0);
    analogWrite(l_pwmy, 50);

    analogWrite(r_pwmz, 100);
    analogWrite(l_pwmz, 0);
}



void stop (){
  reset_nilai_compas();
  analogWrite(r_pwmx, 0);
  analogWrite(l_pwmx, 0);
  analogWrite(r_pwmy, 0);
  analogWrite(l_pwmy, 0);
  analogWrite(r_pwmz, 0);
  analogWrite(l_pwmz, 0);
}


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



void kiri_bola(){
    analogWrite(l_pwmx, 40); // kanan maju
    analogWrite(l_pwmy, 40); // kiri mundur
    analogWrite(r_pwmx, 0);
    analogWrite(r_pwmy, 0);
    analogWrite(l_pwmz, 0);
    analogWrite(r_pwmz, 70);
}

void kanan_bola(){
    analogWrite(l_pwmx, 0);
    analogWrite(l_pwmy, 0); // kiri maju
    analogWrite(r_pwmx, 50); // kanan mundur
    analogWrite(r_pwmy, 30);
    analogWrite(l_pwmz, 70);
    analogWrite(r_pwmz, 0); // belakang kanan
}



