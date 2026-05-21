unsigned short power(unsigned short a, unsigned short b) { //возведение в степень, значения больше 65535 не используем
  int c=1;
  for(b;b>0;b--) {
    c*=a;
  }
  return c;
}

void displaySlot(byte num, unsigned short k) { //цифра, номер ячейки. Не знаю почему нельзя сделать k = byte, почему-то глючит 3 сегмент (хотя перед сетапом k задан как байт!!!)
  digitalWrite(SLOT[(k-1)%4], HIGH);
  for (int i=0;i<8;i++)
    digitalWrite(SEGM[i], SYMBOL[num][i]);
  digitalWrite(SLOT[k%4], LOW);
}

/* вывод информации на дисплей
  displaySlot((number/power(10, k%4))%10, k%4);
  displaySlot((number/power(16, k%4))%16, k%4);
*/

bool clearDisplay() {
  for (int i=0; i<8; i++) {
    digitalWrite(SLOT[i%4], HIGH); //выключение всех ячеек
    digitalWrite(SEGM[i], LOW); //выключение всех сегментов
  }
  return 0;
}

void step() { //1 шаг
  digitalWrite(PUL, HIGH);
  digitalWrite(PUL, LOW);
}

unsigned short DXsetup() { //изменение начальной и конечной позиции платформы, выполняется с максимальной скоростью
  DX = clearDisplay();
  dx = DX;
  stepperTime = 0;
  displaySlot(0xb, 3);
  currentMicros = micros();
  while(1) { //начальное положение
    enc.tick();
    if (enc.turn())
      dx += (SETDX + SETDXFAST*enc.fast())*(enc.right()-enc.left()) + SETDXH*(enc.rightH() - enc.leftH());
    else if (enc.click() && !dx)
      break;
    if(currentMicros < micros()) //поскольку значение micros() сбрасывается каждые 16 мс. Мы не хотим ложных срабатываний step()
      stepperTime += micros() - currentMicros;
    currentMicros = micros();
    if (stepperTime >= TS) {
      stepperTime = 0;
      if(dx > 0) {
        dx--;
        digitalWrite(DIR, 1);
        step();
      } else if (dx < 0) {
        dx++;
        digitalWrite(DIR, 0);
        step();
      }
    }
  }
  currentMicros = clearDisplay;
  stepperTime = 0;
  for(;;k++) { //конечное положение
    enc.tick();
    if (enc.turn()) {
      dx += (SETDX + SETDXFAST*enc.fast())*(enc.right()-enc.left()) + SETDXH*(enc.rightH() - enc.leftH());
      DX += (SETDX + SETDXFAST*enc.fast())*(enc.right()-enc.left()) + SETDXH*(enc.rightH() - enc.leftH());
    }
    else if (enc.click() && !dx)
      break;
    if(currentMicros < micros()) //поскольку значение micros() сбрасывается каждые 16 мс. Мы не хотим ложных срабатываний step()
      stepperTime += micros() - currentMicros;
    currentMicros = micros();
    if (stepperTime >= TS) {
      stepperTime = 0;
      if(dx > 0) {
        dx--;
        digitalWrite(DIR, 1);
        step();
      } else if (dx < 0) {
        dx++;
        digitalWrite(DIR, 0);
        step();
      }
    }
    if ((k%4)!=3)
      displaySlot(((DX/20)/power(10, k%4))%10, k%4);
    else displaySlot(0xb, 3);
  }
  return DX%20000;
}

unsigned short KOLsetup() { //изменение количества циклов
  for(;;k++) {
    enc.tick();
    if (enc.turn())
      KOL += (SETKOL + SETKOLFAST*enc.fast())*(enc.right()-enc.left()) + SETKOLH*(enc.rightH() - enc.leftH());
    else if (enc.click())
      break;
    if (KOL >= 10000)
      KOL = 0;
    displaySlot((KOL/power(10, k%4))%10, k%4);
  }
  return KOL%10000;
}