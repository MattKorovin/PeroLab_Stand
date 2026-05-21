void setup() {
  for (k=0; k<4; k++) 
    pinMode(SLOT[k], OUTPUT);
  for (k=0; k<8; k++)
    pinMode(SEGM[k], OUTPUT);
  k = clearDisplay();
  pinMode(PUL, OUTPUT);
  pinMode(DIR, OUTPUT);
  digitalWrite(DIR, cw);
  enc.setEncType(1);
}

void loop() {
  KOL = KOLsetup();
  kol=0;
  if(!menuEnter) DX = DXsetup();
  stepperTime=0;
  cw=0;
  dx = DX;
  digitalWrite(DIR, cw);
  menuTime = 0;
  menu=0;
  menuEnter=0;
  for(;kol<KOL;k++) {
    //ОБРАБОТКА ЭНКОДЕРА
    enc.tick();
    if (enc.click()) {
      if (menuTime) 
        menuEnter = 1;
       else 
        menuTime = MT;
    } else if (enc.turn()) {
      if (menuTime && !menuEnter) {
        menuTime = MT;
        menu = !menu;
      } else {
        menuKol = !menuKol;
      }
    }
    //ТАЙМЕРЫ
    if(currentMicros < micros()) //поскольку значение micros() сбрасывается каждые 16 мс. Мы не хотим ложных срабатываний step()
      stepperTime += micros() - currentMicros;
    currentMicros = micros();
    if(stepperWait && millis()%65536-currentMillis) stepperWait --;
    if(menuTime && !menuEnter && millis()%65536-currentMillis) menuTime --;
    currentMillis = millis();
    //ДВИЖЕНИЕ КАРЕТКИ
    digitalWrite(LED_BUILTIN, stepperWait);
    if (stepperTime >= TS && !stepperWait) {
      stepperTime = 0;
      if(dx) {
        dx--;
        step();
      } else {
        dx = DX;
        cw = !cw;
        digitalWrite(DIR, cw);
        if(!cw) kol++;
        stepperWait = CDELAY;
      }
    }
    //ВЫВОД НА ДИСПЛЕЙ
    if (menuTime) {
      if(menu) {
        if(millis()%1000 < 500 && menuEnter)
          displaySlot(0xf, k%4);
        else displaySlot((0xbad3/power(16, k%4))%16, k%4);
      } else {
        if(millis()%1000 < 500 && menuEnter)
          displaySlot(0xf, k%4);
        else displaySlot((0x8cef/power(16, k%4))%16, k%4);
        }
    } else if (menuKol)
      displaySlot(((kol)/power(10, k%4))%10, k%4);
    else displaySlot(((KOL-kol)/power(10, k%4))%10, k%4);
    //"ПАУ3" ИЛИ "ВСЕ "
    if(menu && menuEnter && dx==DX && cw) { //"ПАУ3"
      for(;!enc.click();k++) { //Бесконечный цикл с миганием "ПАУ3" до момента нажания кнопки
        enc.tick();
        if(millis()%1000 < 500)
          displaySlot(0xf, k%4);
        else displaySlot((0xbad3/power(16, k%4))%16, k%4);
      }
      menu=0;
      menuEnter=0;
      menuTime=0;
    } else if(!menu && menuEnter && dx==DX && !cw)
      break;
  }
  
  for(;!enc.click();k++) {
    enc.tick();
    if(enc.turn()) menuEnter = !menuEnter;
    if(menuEnter) {
      if(k%4==3) displaySlot(0xb, 3);
      else displaySlot(((DX/20)/power(10, k%4))%10, k%4);
    } else displaySlot((0xb000/power(16, k%4))%16, k%4);
  }
}