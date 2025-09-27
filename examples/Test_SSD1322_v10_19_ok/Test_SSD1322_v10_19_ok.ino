#include <SPI.h>

// =======================
//  SSD1322 demo tester
//  Board: RP2040 (SPI0), pins CS=20, DC=12, RST=11
//  Display: 256x64, 4bpp grayscale
// =======================

const uint8_t PIN_CS=20, PIN_DC=12, PIN_RST=11;
const uint16_t WIDTH=256, HEIGHT=64;
SPIClass* bus=&SPI; const uint32_t SPI_HZ=8000000;

// ---------- helpers ----------
inline void csL(){digitalWrite(PIN_CS,LOW);} inline void csH(){digitalWrite(PIN_CS,HIGH);}
inline void dcC(){digitalWrite(PIN_DC,LOW);} inline void dcD(){digitalWrite(PIN_DC,HIGH);}
inline void wrCmd(uint8_t c){csL();dcC();bus->transfer(c);csH();}
inline void wrData(uint8_t d){csL();dcD();bus->transfer(d);csH();}
inline void wrCmd2(uint8_t c,uint8_t d){csL();dcC();bus->transfer(c);bus->transfer(d);csH();}
inline void wrDataN(const uint8_t* p,uint16_t n){csL();dcD();while(n--){bus->transfer(*p++);}csH();}

// ---------- init ----------
void ssd1322_init(){
  pinMode(PIN_CS,OUTPUT); csH();
  pinMode(PIN_DC,OUTPUT); dcC();
  pinMode(PIN_RST,OUTPUT); digitalWrite(PIN_RST,HIGH);
  bus->begin(); bus->beginTransaction(SPISettings(SPI_HZ,MSBFIRST,SPI_MODE0));
  digitalWrite(PIN_RST,LOW); delay(10); digitalWrite(PIN_RST,HIGH); delay(10);

  wrCmd(0xFD); wrData(0x12);  // unlock
  wrCmd(0xAE);                // display off
  wrCmd(0xB3); wrData(0x91);  // clock
  wrCmd(0xCA); wrData(0x3F);  // multiplex 1/64
  wrCmd(0xA2); wrData(0x00);  // display offset
  wrCmd(0xA1); wrData(0x00);  // start line
  wrCmd(0xA0); wrData(0x14);  // remap (1 byte!)
  wrCmd(0xB5); wrData(0x00);  // GPIO
  wrCmd(0xAB); wrData(0x01);  // regulator
  wrCmd(0xB4); wrData(0xA0); wrData(0xFD); // VSL
  wrCmd(0xC1); wrData(0x9F);  // contrast
  wrCmd(0xC7); wrData(0x0F);  // master contrast
  wrCmd(0xB9);                // linear grayscale
  wrCmd(0xA6);                // normal
  wrCmd(0xAF);                // display on
}

// ---------- helpers ----------
void clearDisplay(uint8_t gray=0){
  uint8_t b=(gray<<4)|gray, line[128];
  for(int i=0;i<128;i++) line[i]=b;
  for(int y=0;y<HEIGHT;y++){
    wrCmd(0x15); wrData(0x1C); wrData(0x5B); // window: 128 bytes
    wrCmd(0x75); wrData(y); wrData(y);
    wrCmd(0x5C); wrDataN(line,128);
  }
}

void gradientV(){
  uint8_t line[128];
  for(int y=0;y<HEIGHT;y++){
    uint8_t g=(y*15UL)/(HEIGHT-1); uint8_t b=(g<<4)|g;
    for(int i=0;i<128;i++) line[i]=b;
    wrCmd(0x15); wrData(0x1C); wrData(0x5B);
    wrCmd(0x75); wrData(y); wrData(y);
    wrCmd(0x5C); wrDataN(line,128);
  }
}

void gradientH(){
  uint8_t line[128];
  for(int y=0;y<HEIGHT;y++){
    for(int x=0;x<128;x++){ uint8_t g=(x*15UL)/(128-1); line[x]=(g<<4)|g; }
    wrCmd(0x15); wrData(0x1C); wrData(0x5B);
    wrCmd(0x75); wrData(y); wrData(y);
    wrCmd(0x5C); wrDataN(line,128);
  }
}

// ---------- mini-glyphs ("OK") ----------
void glyph5x7(char ch,uint8_t col[5]){
  switch(ch){
    case 'O': col[0]=0x3E; col[1]=0x41; col[2]=0x41; col[3]=0x41; col[4]=0x3E; break;
    case 'K': col[0]=0x41; col[1]=0x22; col[2]=0x1C; col[3]=0x22; col[4]=0x41; break;
    default:  for(int i=0;i<5;i++) col[i]=0; break;
  }
}

void drawChar(uint16_t x,uint16_t y,char ch,uint8_t gray){
  uint8_t g[5]; glyph5x7(ch,g);
  uint8_t row[128];
  for(int ry=0; ry<7; ry++){
    for(int i=0;i<128;i++) row[i]=0;
    for(int cx=0; cx<5; cx++){
      if(g[cx]&(1<<ry)){ row[(x+cx)>>1] |= ( ( (x+cx)&1 ) ? gray : (gray<<4) ); }
    }
    wrCmd(0x15); wrData(0x1C); wrData(0x5B);
    wrCmd(0x75); wrData(y+ry); wrData(y+ry);
    wrCmd(0x5C); wrDataN(row,128);
  }
}

void drawText(uint16_t x,uint16_t y,const char* s,uint8_t gray){
  while(*s){ drawChar(x,y,*s,gray); x+=6; s++; }
}

// ---------- moving line ----------
void moving_hline(){
  static int y=0, dir=1;
  uint8_t on[128], off[128];
  for(int i=0;i<128;i++){ on[i]=0xFF; off[i]=0; }
  // erase old
  wrCmd(0x15); wrData(0x1C); wrData(0x5B);
  wrCmd(0x75); wrData(y); wrData(y);
  wrCmd(0x5C); wrDataN(off,128);
  // update pos
  y+=dir; if(y<=0||y>=HEIGHT-1) dir=-dir;
  // draw new
  wrCmd(0x15); wrData(0x1C); wrData(0x5B);
  wrCmd(0x75); wrData(y); wrData(y);
  wrCmd(0x5C); wrDataN(on,128);
}

// ---------- demo ----------
void setup(){
  ssd1322_init();
  delay(500);
  clearDisplay(0); delay(1000);

  gradientV(); delay(1000);
  gradientH(); delay(1000);

  clearDisplay(0);
  drawText(100,25,"OK",15);
  delay(1500);
}

void loop(){
  moving_hline();
  delay(30);
}
