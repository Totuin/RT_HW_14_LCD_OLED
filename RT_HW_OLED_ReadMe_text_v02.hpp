супер—делаем симметрию: низкий уровень в RT_HW_OLED_Device, тонкие обёртки в RT_HW_OLED. Код компактный, со скобками, без лишних пробелов.

1) В RT_HW_OLED_Device (h)
// --- флаги стиля (используй твой enum/биты поля, здесь для контекста)
enum{TXT_FMT_NONE=0,TXT_FMT_BOLD=1<<0,TXT_FMT_ITAL=1<<1,TXT_FMT_UNDER=1<<2,TXT_FMT_STRIKE=1<<3,TXT_FMT_SHADOW=1<<4};

public:
  // дефолты девайса (исп-ся если поле их не задаёт)
  uint8_t textScale=1; char textAlign='L'; uint16_t textFormat=0; uint8_t cyrillic=0;

  void   textSetDefault(uint8_t scale,char align){if(scale>=1){textScale=scale;} if(align){textAlign=align;}}
  void   textSetFormat(uint16_t fmt){textFormat=fmt;}
  int16_t textWidth(const char* s,uint8_t sc=0);

  // низкий уровень
  void drawGlyph(int16_t x,int16_t y,char ch,uint8_t sc,uint16_t fmt);
  void drawStringRect(int16_t x,int16_t y,int16_t w,int16_t h,const char* s,char align,uint8_t sc,uint16_t fmt);

2) В RT_HW_OLED_Device (cpp)
static inline uint8_t remapASCII(uint8_t c){
  if(c<32){return 0;}
  if(c<=126){return c-32;}
  return 63; // '?'
}
static inline const uint8_t* glyph5x8(uint8_t idx){return RT_HW_OLED_charMap[idx];}

int16_t RT_HW_OLED_Device::textWidth(const char* s,uint8_t sc){
  if(!s){return 0;}
  if(sc==0){sc=textScale;}
  int16_t w=0; while(*s++){w+=6*sc;} return w;
}

void RT_HW_OLED_Device::drawGlyph(int16_t x,int16_t y,char ch,uint8_t sc,uint16_t fmt){
  if(sc==0){sc=textScale;}
  uint8_t idx=remapASCII((uint8_t)ch);
  const uint8_t* g=glyph5x8(idx);
  bool bold=(fmt&TXT_FMT_BOLD); bool ital=(fmt&TXT_FMT_ITAL);
  bool under=(fmt&TXT_FMT_UNDER); bool strike=(fmt&TXT_FMT_STRIKE);
  bool shadow=(fmt&TXT_FMT_SHADOW);

  if(shadow){
    for(uint8_t i=0;i<5;i++){
      uint8_t col=g[i]; int16_t ix=x+(ital?(i*sc+((y>>0)&(sc-1))):(i*sc));
      for(uint8_t j=0;j<8;j++){
        if(col&(1<<j)){
          for(uint8_t dx=0;dx<sc;dx++){for(uint8_t dy=0;dy<sc;dy++){
            dot(0,ix+dx+1,y+j*sc+dy+1,0); // на моно: фон; для GREY можно поставить полууровень
          }}
        }
      }
    }
  }

  for(uint8_t i=0;i<5;i++){
    uint8_t col=g[i]; int16_t ix=x+(ital?(i*sc+((y>>0)&(sc-1))):(i*sc));
    for(uint8_t j=0;j<8;j++){
      if(col&(1<<j)){
        for(uint8_t dx=0;dx<sc;dx++){for(uint8_t dy=0;dy<sc;dy++){
          dot(0,ix+dx,y+j*sc+dy,1);
          if(bold){dot(0,ix+dx+1,y+j*sc+dy,1);}
        }}
      }
    }
  }
  if(under){lineH(0,y+8*sc-1,x,x+5*sc-1,1);}
  if(strike){lineH(0,y+4*sc,x,x+5*sc-1,1);}
}

void RT_HW_OLED_Device::drawStringRect(int16_t x,int16_t y,int16_t w,int16_t /*h*/,const char* s,char align,uint8_t sc,uint16_t fmt){
  if(!s){return;}
  if(sc==0){sc=textScale;}
  if(!align){align=textAlign;}
  if(fmt==TXT_FMT_NONE){fmt=textFormat;}

  int16_t tw=textWidth(s,sc);
  int16_t cx=x; if(align=='C'){cx=x+(w-tw)/2;} else if(align=='R'){cx=x+w-tw;}
  int16_t cy=y;

  for(const char* p=s; *p; ++p){
    if(*p=='\n'){cx=x; cy+=8*sc+1; continue;}
    drawGlyph(cx,cy,*p,sc,fmt);
    cx+=6*sc; if(cx>(x+w)){break;}
  }
}

3) Тонкие обёртки в RT_HW_OLED (h/сpp)
// h:
void print(uint8_t num,const char* s,uint8_t sc=0);
void printXY(uint8_t num,int16_t x,int16_t y,const char* s,uint8_t sc=0);
void printField(uint8_t num,uint8_t id,const char* s,uint8_t sc=0);
void setTextDefault(uint8_t num,uint8_t scale,char align);
void setTextFormat(uint8_t num,uint16_t fmt);
void setCyrillic(uint8_t num,uint8_t on);
uint8_t getCyrillic(uint8_t num);

// cpp:
void RT_HW_OLED::setTextDefault(uint8_t num,uint8_t scale,char align){
  if(!checkDev(num)){return;} dev[num]->textSetDefault(scale,align);
}
void RT_HW_OLED::setTextFormat(uint8_t num,uint16_t fmt){
  if(!checkDev(num)){return;} dev[num]->textSetFormat(fmt);
}
void RT_HW_OLED::setCyrillic(uint8_t num,uint8_t on){
  if(!checkDev(num)){return;} dev[num]->cyrillic=(on?1:0);
}
uint8_t RT_HW_OLED::getCyrillic(uint8_t num){
  if(!checkDev(num)){return 0;} return dev[num]->cyrillic;
}

void RT_HW_OLED::print(uint8_t num,const char* s,uint8_t sc){
  if(!checkDev(num)){return;} auto& d=*dev[num];
  d.drawStringRect(0,0,d.width,d.height,s,0,sc,TXT_FMT_NONE);
}
void RT_HW_OLED::printXY(uint8_t num,int16_t x,int16_t y,const char* s,uint8_t sc){
  if(!checkDev(num)){return;} auto& d=*dev[num];
  int16_t w=d.width-x; if(w<0){w=0;}
  d.drawStringRect(x,y,w,d.height-y,s,'L',sc,TXT_FMT_NONE);
}
void RT_HW_OLED::printField(uint8_t num,uint8_t id,const char* s,uint8_t sc){
  if(!checkDev(num)){return;} auto& d=*dev[num];
  if(!d.checkField(id)){return;}
  auto* f=d.getFieldPointer(id); if(!f){return;}
  uint8_t scale=(sc?sc:(f->scale?f->scale:d.textScale));
  char    align=(f->align?f->align:d.textAlign);
  uint16_t fmt =(f->format?f->format:d.textFormat);
  d.drawStringRect(f->x,f->y,f->w,f->h,s,align,scale,fmt);
}


Здесь f->format — твои уже существующие биты формата поля (мы их используем как стиль); f->align/scale — тоже из поля. Если имена у тебя другие — подставь свои.

Что получили

Device рисует: drawGlyph, drawStringRect, знает только про пиксели и стиль.

OLED делегирует: выбирает num/field, подставляет align/scale/format из поля/дефолтов, зовёт Device.

Никаких новых глобальных переменных; реюзим поле (x,y,w,h,align,scale,format).

Стиль: bold/italic/underline/strike/shadow уже есть, курсива/жирного достаточно для демонстрации; для GREY затем легко добавить уровни тени.

Если хочешь, добавлю небольшой demoText() групповой тест, который выводит «Привет FLProg+EIS», динамику Speed/Timt и переключает формат поля по кнопке/таймеру.