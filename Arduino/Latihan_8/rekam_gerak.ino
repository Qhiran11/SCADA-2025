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

void belakang_1(){
  analogWrite(l_pwmz, 0);
  analogWrite(r_pwmz, 100);
}

void belakang_2(){
  analogWrite(l_pwmz, 100);
  analogWrite(r_pwmz, 0);
}