void _maju(){
    analogWrite(l_pwmx, 120);
    analogWrite(l_pwmy, 100);
    analogWrite(r_pwmx, 0);
    analogWrite(r_pwmy, 0);
    analogWrite(l_pwmz, 0);
    analogWrite(r_pwmz, 0);
}

void _mundur(){
    analogWrite(l_pwmx, 0);
    analogWrite(l_pwmy, 0);
    analogWrite(r_pwmx, 120);
    analogWrite(r_pwmy, 100);
    analogWrite(l_pwmz, 0);
    analogWrite(r_pwmz, 0);
}

void _kiri(){
    analogWrite(l_pwmx, 60); // kanan maju
    analogWrite(l_pwmy, 0); // kiri mundur
    analogWrite(r_pwmx, 0);
    analogWrite(r_pwmy, 50);
    analogWrite(l_pwmz, 100);
    analogWrite(r_pwmz, 0);
}

void _kanan(){
    analogWrite(l_pwmx, 0);
    analogWrite(l_pwmy, 50); // kiri maju
    analogWrite(r_pwmx, 60); // kanan mundur
    analogWrite(r_pwmy, 0);
    analogWrite(l_pwmz, 0);
    analogWrite(r_pwmz, 100); // belakang kanan
}



void _kiri2(){
    analogWrite(l_pwmx, 40); // kanan maju
    analogWrite(l_pwmy, 0); // kiri mundur
    analogWrite(r_pwmx, 0);
    analogWrite(r_pwmy, 30);
    analogWrite(l_pwmz, 70);
    analogWrite(r_pwmz, 0);
}

void _kanan2(){
    analogWrite(l_pwmx, 0);
    analogWrite(l_pwmy, 30); // kiri mundur
    analogWrite(r_pwmx, 40); // kanan maju
    analogWrite(r_pwmy, 0);
    analogWrite(l_pwmz, 0);
    analogWrite(r_pwmz, 70); // belakang kanan
}


void kiri_bola(){
    analogWrite(l_pwmx, 40); // kanan maju
    analogWrite(l_pwmy, 0); // kiri mundur
    analogWrite(r_pwmx, 0);
    analogWrite(r_pwmy, 50);
    analogWrite(l_pwmz, 70);
    analogWrite(r_pwmz, 0);
}

void kanan_bola(){
    analogWrite(l_pwmx, 0);
    analogWrite(l_pwmy, 40); // kiri maju
    analogWrite(r_pwmx, 60); // kanan mundur
    analogWrite(r_pwmy, 0);
    analogWrite(l_pwmz, 0);
    analogWrite(r_pwmz, 70); // belakang kanan
}



