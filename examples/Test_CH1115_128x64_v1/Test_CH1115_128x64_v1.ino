#include <Wire.h>

// ======= Параметры подстройки =======
#define RST_PIN          20          // аппаратный reset
#define CH1115_ADDR      0x3C        // чаще 0x3C, реже 0x3D
#define I2C_SPEED        400000L     // 100k..400k


// ---- настройки (если ещё не задали) ----
// бит 0 в байте = верхняя строка страницы? (для CH1115 чаще true)
#ifndef LSB_TOP
#define LSB_TOP 1
#endif
// фаза: 0 — первая строка тёмная, 1 — первая строка светлая
#ifndef HORZ_Y_PHASE
#define HORZ_Y_PHASE 0
#endif

enum Mode : uint8_t { M_CLEAR, M_FULL, M_VERT, M_HORZ, M_CHESS, M_VSCAN, M_LAST };
void drawMode(Mode m);  // ручной прототип — IDE не будет лепить свой


// У многих плат GRAM 132×64, видимая область 128×64.
// Если картинка сдвинута, попробуйте COL_OFFSET = 0 / 2 / 4.
#define COL_OFFSET       0

// Зарядный насос: 1 — внутренний (0xAD,0x8B), 0 — внешний (0xAD,0x8A)
#define USE_PUMP_INTERNAL 1

// Отражения (на случай перевёрнутой панели)
#define SEG_REMAP_A1     1   // 0: A0 (норма), 1: A1 (зеркало по X)
#define COM_SCAN_C8      1   // 0: C0 (норма), 1: C8 (зеркало по Y)

// ======= Утилиты I2C =======
//=================================================================================================
//
//=================================================================================================
static inline void wrCmd1(uint8_t c){
  Wire.beginTransmission(CH1115_ADDR);
  Wire.write(0x00); Wire.write(c);
  Wire.endTransmission();
}
//=================================================================================================
//
//=================================================================================================
static inline void wrCmds(const uint8_t* p, size_t n){
  while(n){
    Wire.beginTransmission(CH1115_ADDR);
    Wire.write(0x00);
    // отправляем по 16 команд на пакет (надёжно при любых буферах)
    uint8_t chunk = (n > 16) ? 16 : (uint8_t)n;
    Wire.write(p, chunk);
    Wire.endTransmission();
    p += chunk; n -= chunk;
  }
}
//=================================================================================================
//
//=================================================================================================
static inline void wrDataBurst128(const uint8_t* buf){
  // 128 байт на страницу, пачками по 32
  Wire.beginTransmission(CH1115_ADDR); Wire.write(0x40);
  Wire.write(buf, 32);  Wire.endTransmission();
  Wire.beginTransmission(CH1115_ADDR); Wire.write(0x40);
  Wire.write(buf+32, 32); Wire.endTransmission();
  Wire.beginTransmission(CH1115_ADDR); Wire.write(0x40);
  Wire.write(buf+64, 32); Wire.endTransmission();
  Wire.beginTransmission(CH1115_ADDR); Wire.write(0x40);
  Wire.write(buf+96, 32); Wire.endTransmission();
}
//=================================================================================================
//
//=================================================================================================
// ======= Адресация «page + hi/lo column» =======
static inline void setPageAndCol(uint8_t page, uint8_t x){
  uint8_t col = (uint8_t)(x + COL_OFFSET);           // учтём смещение платы
  wrCmd1(0xB0 | (page & 0x07));                      // страница 0..7
  wrCmd1(0x10 | (col >> 4));                         // старшие 4 бита колонки
  wrCmd1(0x00 | (col & 0x0F));                       // младшие 4 бита колонки
}
//=================================================================================================
//
//=================================================================================================
inline void setStartLine(uint8_t sl){ wrCmd1(0x40 | (sl & 0x3F)); }

//=================================================================================================
//
//=================================================================================================
// ======= Reset + Init CH1115 =======
void ch1115_reset(){
  pinMode(RST_PIN, OUTPUT);
  digitalWrite(RST_PIN, HIGH); delay(1);
  digitalWrite(RST_PIN, LOW);  delay(10);
  digitalWrite(RST_PIN, HIGH); delay(10);
}
//=================================================================================================
//
//=================================================================================================
void ch1115_init(){
  const uint8_t SEG = SEG_REMAP_A1 ? 0xA1 : 0xA0;
  const uint8_t COM = COM_SCAN_C8 ? 0xC8 : 0xC0;

  wrCmd1(0xAE);                          // Display OFF
  wrCmd1(0xD5); wrCmd1(0x80);            // Clock divide
  wrCmd1(0xA8); wrCmd1(0x3F);            // MUX 1/64
  wrCmd1(0xD3); wrCmd1(0x00);            // Display offset = 0
  wrCmd1(0x40 | 0x00);                   // Start line = 0

  wrCmd1(SEG);                           // SEG remap A0/A1
  wrCmd1(COM);                           // COM scan C0/C8

  wrCmd1(0x81); wrCmd1(0x80);            // Contrast
  wrCmd1(0xA4);                          // RAM display (не all-on)
  wrCmd1(0xA6);                          // normal (не инверт)

  // Насос: CH1115: 0xAD, 0x8B (внутр.), 0x8A (внешн.)
  wrCmd1(0xAD); wrCmd1(USE_PUMP_INTERNAL ? 0x8B : 0x8A);
  wrCmd1(0xD9); wrCmd1(0x1F);            // Precharge
  wrCmd1(0xDB); wrCmd1(0x40);            // VCOMH

  wrCmd1(0x20); wrCmd1(0x02);            // Addressing mode: Page
  wrCmd1(0xAF);                          // Display ON
}

// ======= Простые тесты =======
uint8_t line128[128];
//=================================================================================================
//
//=================================================================================================
void screenFill(uint8_t v){
  memset(line128, v, 128);
  for(uint8_t p=0; p<8; ++p){ setPageAndCol(p,0); wrDataBurst128(line128); }
}
inline void screenClear(){ screenFill(0x00); }
inline void screenFull (){ screenFill(0xFF); }
//=================================================================================================
//
//=================================================================================================
void drawVert1px(){                        // вертикальные полосы 1px через 1
  for(uint8_t x=0;x<128;++x) line128[x] = (x & 1) ? 0xFF : 0x00;
  for(uint8_t p=0; p<8; ++p){ setPageAndCol(p,0); wrDataBurst128(line128); }
}


//=================================================================================================
//
//=================================================================================================
// маска для "локального" бита в байте (0..7) с учётом LSB_TOP
inline uint8_t bitMask(uint8_t b){
  return LSB_TOP ? (uint8_t)(1u << b) : (uint8_t)(0x80u >> b);
}
//=================================================================================================
//
//=================================================================================================
// глобальный Y (0..63) для страницы p и локального b (0..7)
inline uint8_t globalY(uint8_t p, uint8_t b){
  // если LSB_TOP=false, верх страницы — MSB, значит глобальная строка сверху — b'=7-b
  uint8_t bTopDown = LSB_TOP ? b : (uint8_t)(7 - b);
  return (uint8_t)((p << 3) | bTopDown);     // p*8 + bTopDown
}
//=================================================================================================
//
//=================================================================================================
// ----- РОВНЫЕ горизонтальные линии 1 px снизу доверху -----
void drawHorz1px(){
  for(uint8_t p=0; p<8; ++p){
    uint8_t mask = 0;
    for(uint8_t b=0; b<8; ++b){
      uint8_t y = globalY(p, b);                // "настоящий" индекс строки
      if( ((y + HORZ_Y_PHASE) & 1) == 1 ){      // хотим: через одну
        mask |= bitMask(b);
      }
    }
    memset(line128, mask, 128);
    setPageAndCol(p, 0);
    wrDataBurst128(line128);
  }
}



//=================================================================================================
//
//=================================================================================================
void drawChecker1x1(){                     // шахматка 1×1 (по физ. строкам / колонкам)
  for(uint8_t p=0; p<8; ++p){
    for(uint8_t x=0; x<128; ++x){
      uint8_t col = (x & 1);
      uint8_t mask = col ? 0xAA : 0x55;   // чётная колонка — чётные биты, нечётная — нечётные
      line128[x] = mask;
    }
    setPageAndCol(p,0); wrDataBurst128(line128);
  }
}

// --- маленькие локальные хелперы ---
inline uint8_t ch_maskBit(uint8_t b){           // маска бита в странице с учётом LSB_TOP
  return LSB_TOP ? (uint8_t)(1u << b) : (uint8_t)(0x80u >> b);
}
inline uint8_t ch_localBitFromY(uint8_t y){     // локальный бит в странице для глобального Y
  uint8_t b = (uint8_t)(y & 7);
  return LSB_TOP ? b : (uint8_t)(7 - b);
}

// 1) Сканирование СТРОК сверху вниз (0..63), блокирующее
void scanRowsOrdered(uint16_t per_step_ms = 8){ // 64*8 ≈ 512 мс на проход
  for(uint8_t y=0; y<64; ++y){
    uint8_t lpWant = (uint8_t)(y >> 3);
    uint8_t b      = ch_localBitFromY(y);
    uint8_t m      = ch_maskBit(b);
    for(uint8_t p=0; p<8; ++p){
      memset(line128, (p==lpWant) ? m : 0x00, 128);
      setPageAndCol(p, 0);
      wrDataBurst128(line128);
    }
    delay(per_step_ms);
  }
}

// 2) Сканирование КОЛОНОК слева направо (0..127), блокирующее
void scanColsOrdered(uint16_t per_step_ms = 4){ // 128*4 ≈ 512 мс на проход
  for(uint8_t x=0; x<128; ++x){
    memset(line128, 0x00, 128);
    line128[x] = 0xFF;                          // вертикальная линия во всех страницах
    for(uint8_t p=0; p<8; ++p){
      setPageAndCol(p, 0);
      wrDataBurst128(line128);
    }
    delay(per_step_ms);
  }
}
//=================================================================================================
//                            Шахматка 3×3 без швов (по физическим строкам и колонкам)
//=================================================================================================
inline uint8_t ch_maskPhysBit(uint8_t b){ return ch_maskBit(b); }
void drawChecker3x3(){
  for(uint8_t p=0; p<8; ++p){
    for(uint8_t x=0; x<128; ++x){
      uint8_t v  = 0;
      uint8_t bx = (uint8_t)(x / 3);            // блок по X
      for(uint8_t b=0; b<8; ++b){
        uint8_t y_phys = (p<<3) | b;            // «физический» Y
        uint8_t by     = (uint8_t)(y_phys / 3); // блок по Y
        if( ((bx + by) & 1) ) v |= ch_maskPhysBit(b);
      }
      line128[x] = v;
    }
    setPageAndCol(p, 0);
    wrDataBurst128(line128);
  }
}
//=================================================================================================
//                            Шахматка 5×5 без швов (по физическим строкам и колонкам)
//=================================================================================================
// Шахматка 5x5. invert=false — «белая» клетка в (0,0),
// invert=true — инвертируем все клетки.
inline uint8_t physBitMask(uint8_t b){return LSB_TOP ? (uint8_t)(1u << b) : (uint8_t)(0x80u >> b);}
void drawChecker5x5(bool invert=false){
  for(uint8_t p=0; p<8; ++p){
    for(uint8_t x=0; x<128; ++x){
      uint8_t v  = 0;
      uint8_t bx = (uint8_t)(x / 5);              // номер 5-пиксельного блока по X
      for(uint8_t b=0; b<8; ++b){
        uint8_t y  = (p<<3) | b;                  // физический индекс строки 0..63
        uint8_t by = (uint8_t)(y / 5);            // 5-строчный блок по Y
        bool on = ((bx + by) & 1) ^ invert;       // XOR блоков + инверсия
        if(on) v |= physBitMask(b);
      }
      line128[x] = v;
    }
    setPageAndCol(p, 0);
    wrDataBurst128(line128);
  }
}
//=================================================================================================
//                                         ======= Demo =======
//=================================================================================================
void drawMode(Mode m){
  switch(m){
    case M_CLEAR: screenClear();  break;
    case M_FULL:  screenFull();   break;
    case M_VERT:  drawVert1px();  break;
    case M_HORZ:  drawHorz1px();  break;
    case M_CHESS: drawChecker1x1(); break;
    default: break;
  }
}
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                          SETUP
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void setup(){
  Serial.begin(115200);
  pinMode(RST_PIN, OUTPUT);
  Wire.begin(); Wire.setClock(I2C_SPEED);
  ch1115_reset();
  ch1115_init();
  setStartLine(1);                  //--Сдвиг на строку вверх;
  screenClear();      delay(200);   //--очистка;  
  drawMode(M_VERT);   delay(400);   //--вертикальные полоcы;
  screenClear();      delay(200);   //--очистка;  
  scanRowsOrdered(8); delay(400);   //--сканирование строки сверху вниз;
  screenClear();      delay(200);   //--очистка;  
  scanColsOrdered(4); delay(400);   //--сканирование колонки слева направо;
  screenClear();      delay(200);   //--очистка;  
  drawChecker3x3();   delay(2000);  //---шахматка 3x3;
  screenClear();      delay(200);   //--очистка; 
  drawChecker5x5(0);  delay(2000);  //---шахматка 5x5;
  screenClear();      delay(200);   //--очистка;    
  drawChecker5x5(1);  delay(2000);  //---шахматка 5x5;
  screenClear();      delay(200);   //--очистка;       
  Serial.println(F("CH1115 mini-test ready"));
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                          LOOP
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void loop(){
static uint32_t t0=0; static uint8_t m=0; static uint8_t run=0;
  uint32_t t=millis();
  if(t-t0>=1200){t0=t; m++; run=1; 
  // m=6; delay(2000);
  if(m>8){m=0;};
  }
//-------------------------------------------------------------------------------------------------  
  if(Serial.available()){
    char c=Serial.read();
    if(c=='0'){m=0; run=1; t=t0=millis();}
    if(c=='1'){m=1; run=1; t=t0=millis();}  
    if(c=='2'){m=2; run=1; t=t0=millis();}
    if(c=='3'){m=3; run=1; t=t0=millis();}  
    if(c=='4'){m=4; run=1; t=t0=millis();}  
    if(c=='5'){m=5; run=1; t=t0=millis();}  
    if(c=='6'){m=6; run=1; t=t0=millis();}                
  }
//-------------------------------------------------------------------------------------------------    
  if(run){
    if(m==0){screenClear();}  
    if(m==1){screenFull();} 
    if(m==2){drawVert1px();}  
    if(m==3){drawHorz1px();} 
    if(m==4){drawChecker1x1();}   
    if(m==5){screenClear();}  
    if(m==6){drawChecker3x3();} 
    if(m==7){drawChecker5x5(0);} 
    if(m==8){drawChecker5x5(1);}                              
  }
}
