void maju_custom(int speedX, int speedY){
  analogWrite(l_pwmx, speedX);
  analogWrite(r_pwmy, speedY);
}