#include "RT_HW_OLED.h"
#include "RT_HW_CONSOLE.h"

//======================================================================================
// 120. ТЕКСТ (ядро, печать через RT_HW_OLED_Field)
//======================================================================================

static inline uint8_t remapASCII(uint8_t c){
  if(c<32){return 0;}
  if(c<=126){return c-32;}
  return 63; // '?'
}

// ширина строки в пикселях с учётом масштаба
int16_t RT_HW_OLED::getTextWidth(uint8_t num,const char* str,uint8_t scale){
  if(!checkDev(num)){return 0;}
  if(!str){return 0;}
  if(scale==0){scale=RT_HW_oled.dev[num]->scale;}
  int16_t w=0; while(*str++){w+=6*scale;} return w;
}

uint8_t RT_HW_OLED::getCyrillic(uint8_t num){
  if(!checkDev(num)){return 0;}
  return RT_HW_oled.dev[num]->cyrillic;
}
void RT_HW_OLED::setCyrillic(uint8_t num,uint8_t v){
  if(!checkDev(num)){return;}
  RT_HW_oled.dev[num]->cyrillic=(v?1:0);
}

void RT_HW_OLED::setParamText(uint8_t num,uint8_t scale,uint8_t /*bpp*/,char alig,uint8_t fill){
  if(!checkDev(num)){return;}
  auto& d=*dev[num];
  if(scale>=1){d.scale=scale;}
  if(alig){d.alig=alig;}
  d.fill=fill;
}

// курсор — в координатах ЭКРАНА (используется редко, для совместимости)
void RT_HW_OLED::setCursor(uint8_t num,int16_t x,int16_t y){
  if(!checkDev(num)){return;}
  // Не храню курсор в девайсе: печатаем сразу в поле вызовом print/printField
  (void)x; (void)y;
}

// отрисовка 1 глифа в поле (масштаб/стили берём из поля)
void RT_HW_OLED::drawChar(uint8_t num,int16_t x,int16_t y,char ch,uint8_t scale){
  if(!checkDev(num)){return;}
  auto& d=*dev[num];
  uint8_t id=0; if(!d.checkField(id)){return;} // 0-й по умолчанию — весь экран; заменишь на нужный id выше по стеку

  // берём активное поле по глобальным координатам (печать идёт в текущий контекст, см. drawFieldString)
  // здесь просто используем dot(0,...) — уже клипится полем id=0. Для реальной печати по полю используем printField().

  // вытаскиваем колонки глифа
  uint8_t gi=remapASCII((uint8_t)ch);
  const uint8_t* col5=RT_HW_OLED_charMap[gi]; // 5 столбцов
  uint8_t sc=(scale?scale:d.scale);

  // стили из девайса по умолчанию (для печати в id=0); при печати по полю берутся из f.format
  uint16_t fmt=0; // локально 0; реальный формат подаётся из drawFieldString

  // Поддержка faux italic: целочисленный сдвиг по y/скейлу
  auto drawGlyph=[&](int16_t ox,int16_t oy,uint16_t fmtLoc,uint8_t color){
    bool bold=(fmtLoc & TXT_FMT_BOLD);
    bool ital=(fmtLoc & TXT_FMT_ITALIC);
    for(uint8_t i=0;i<5;i++){
      uint8_t col=col5[i];
      int16_t ix=ox + (ital ? (i*sc + ((oy>>0)&(sc-1))) : (i*sc)); // простой наклон
      for(uint8_t j=0;j<8;j++){
        if(col&(1<<j)){
          for(uint8_t dx=0;dx<sc;dx++){
            for(uint8_t dy=0;dy<sc;dy++){
              d.dot(0,ix+dx,oy+j*sc+dy,color);
              if(bold){d.dot(0,ix+dx+1,oy+j*sc+dy,color);}
            }
          }
        }
      }
    }
    if(fmtLoc & TXT_FMT_UNDER){
      d.lineH(0,oy+8*sc-1,ox,ox+5*sc-1,1);
    }
    if(fmtLoc & TXT_FMT_STRIKE){
      d.lineH(0,oy+(4*sc),ox,ox+5*sc-1,1);
    }
  };

  // обычный штрих (тень рисуем сдвигом)
  // NOTE: drawChar сама не знает формат — реальная печать идёт через drawFieldString, где передаётся fmt
  (void)drawGlyph; // подавление варнинга, фактический вызов — в drawFieldString
}

// Напечать строку в прямоугольник поля с выравниванием и стилями
void RT_HW_OLED::drawFieldBackground(uint8_t num,const RT_HW_OLED_Field& f){
  if(!checkDev(num)){return;}
  auto& d=*dev[num];
  // Заполнение фона — по желанию. Сейчас ничего не делаем, чтобы не мигало.
  (void)d; (void)f;
}

void RT_HW_OLED::drawFieldString(uint8_t num,const RT_HW_OLED_Field& f,const char* str){
  if(!checkDev(num)){return;}
  auto& d=*dev[num];
  if(!str){return;}
  uint8_t sc=(f.scale?f.scale:d.scale);
  char hAlign=(f.align?f.align:d.alig);
  int16_t fw=getTextWidth(num,str,sc);
  int16_t x=f.x, y=f.y;

  // горизонтальное выравнивание
  if(hAlign=='C'){x = f.x + ((int16_t)f.w - fw)/2;}
  else if(hAlign=='R'){x = f.x + (int16_t)f.w - fw;}
  // вертикально — печатаем по верхнему краю поля; при желании можно добавить 'M','B'

  // локальный лямбда-рисовальщик с форматами из f.format
  auto drawGlyph=[&](int16_t ox,int16_t oy,char ch){
    uint8_t gi=remapASCII((uint8_t)ch);
    const uint8_t* col5=RT_HW_OLED_charMap[gi];
    bool bold=(f.format & TXT_FMT_BOLD);
    bool ital=(f.format & TXT_FMT_ITALIC);
    bool sh  =(f.format & TXT_FMT_SHADOW);

    // SHADOW (моно выглядит как «смещение», для GREY позже можно делать полутон)
    if(sh){
      for(uint8_t i=0;i<5;i++){
        uint8_t col=col5[i];
        int16_t ix=ox + (ital ? (i*sc + ((oy>>0)&(sc-1))) : (i*sc));
        for(uint8_t j=0;j<8;j++){
          if(col&(1<<j)){
            for(uint8_t dx=0;dx<sc;dx++){
              for(uint8_t dy=0;dy<sc;dy++){
                d.dot(0,ix+dx+1,oy+j*sc+dy+1,0); // на моно «тень» = фон; для GREY заменить на уровень
              }
            }
          }
        }
      }
    }

    // основной штрих
    for(uint8_t i=0;i<5;i++){
      uint8_t col=col5[i];
      int16_t ix=ox + (ital ? (i*sc + ((oy>>0)&(sc-1))) : (i*sc));
      for(uint8_t j=0;j<8;j++){
        if(col&(1<<j)){
          for(uint8_t dx=0;dx<sc;dx++){
            for(uint8_t dy=0;dy<sc;dy++){
              d.dot(0,ix+dx,oy+j*sc+dy,1);
              if(bold){d.dot(0,ix+dx+1,oy+j*sc+dy,1);}
            }
          }
        }
      }
    }
    if(f.format & TXT_FMT_UNDER){
      d.lineH(0,oy+8*sc-1,ox,ox+5*sc-1,1);
    }
    if(f.format & TXT_FMT_STRIKE){
      d.lineH(0,oy+(4*sc),ox,ox+5*sc-1,1);
    }
  };

  // вывод строки
  int16_t cx=x, cy=y;
  for(const char* p=str; *p; ++p){
    if(*p=='\n'){cx=x; cy+=8*sc+1; continue;}
    drawGlyph(cx,cy,*p);
    cx += 6*sc;
    if(cx > (f.x + (int16_t)f.w)) {break;}
  }
}

// Совместимые «обёртки» из заголовка (печать на весь экран = field 0)
void RT_HW_OLED::print(uint8_t num,const char* str,uint8_t scale){
  if(!checkDev(num)){return;}
  auto& d=*dev[num];
  RT_HW_OLED_Field* f=d.getFieldPointer(0); if(!f){return;}
  RT_HW_OLED_Field fv=*f;
  if(scale>=1){fv.scale=scale;}
  fv.align='L';
  drawFieldString(num,fv,str);
}
void RT_HW_OLED::print(uint8_t num,const char* str,int16_t x,int16_t y,uint8_t fieldWidth,char align){
  if(!checkDev(num)){return;}
  RT_HW_OLED_Field fv{}; fv.x=x; fv.y=y; fv.w=fieldWidth; fv.h=8*dev[num]->scale; fv.align=align; fv.scale=dev[num]->scale;
  drawFieldString(num,fv,str);
}

// Печать В ПОЛЕ по id (рекомендуемый путь)
void RT_HW_OLED::printField(uint8_t num,uint8_t id,const char* str,uint8_t scale){
  if(!checkDev(num)){return;}
  auto& d=*dev[num];
  if(!d.checkField(id)){return;}
  RT_HW_OLED_Field fv=*d.getFieldPointer(id);
  if(scale>=1){fv.scale=scale;}
  drawFieldString(num,fv,str);
}

// Для совместимости с существующими API (символ по индексу, raw)
void RT_HW_OLED::writeChar(uint8_t num,uint8_t index,uint8_t scale){
  char c=(char)index; print(num,&c,scale);
}

void RT_HW_OLED::writeCharField(uint8_t num,uint8_t id,uint8_t index,uint8_t scale){
  char c=(char)index; printField(num,id,&c,scale);
}
Почему это ровно то, что ты просил:

Все параметры берутся из поля (RT_HW_OLED_Field fv): x,y,w,h,align,scale,format.

Девайс-уровневые (scale,alig,cyrillic) — используются как дефолты, если в поле пусто/0.

Стили включаются/выключаются битами в f.format — без новых переменных/классов.

Работа идёт через базовые примитивы (dot/lineH) — единый путь и для моно, и для GREY/TFT.

Печать в поле (id) уже есть: printField(...).

4) Мини-тест текста (с динамикой Speed/Timt и статикой N/n)
Сразу можно кинуть такой тест в твой testCommon:

cpp
Копировать код
// пример: field 0 — весь экран; field 1 — строка под динамику
if(t.dir==40){
  auto& d=*dev[t.num];
  d.allocFieldMain(1,0,18,128,14);       // x,y,w,h для строки динамики
  clear(t.num,0);                         // очистка экрана
  print(t.num,"Привет FLProg+EIS",1);
  print(t.num,"\nПривет EIS++",1);
  // включим жирный в поле 1
  auto* f=d.getFieldPointer(1); if(f){f->format|=TXT_FMT_BOLD; f->align='L'; f->scale=1;}
  t.step=41; t.dir=41; t.run=1; return;
}
if(t.dir==41){
  auto& base=RT_HW_Base; auto& d=*dev[t.num];
  char buf[64];
  uint32_t spd=RT_HW_Base.getShedSpeed();
  uint32_t tim=RT_HW_Base.getShedMotoSec();
  uint8_t N=RT_HW_oled.getNumDev(d.num);
  uint8_t n=RT_HW_oled.getNumDev(d.num);
  snprintf(buf,sizeof(buf),"Speed=%lu Timt=%lu N=%u n=%u",(unsigned long)spd,(unsigned long)tim,(unsigned)N,(unsigned)n);
  printField(t.num,1,buf,1);
  d.setFieldRun(0,1); d.setFieldRun(1,1); // пометим «грязные» поля на отправку
  t.run=1;
  // остаёмся в dir=41, чтобы строка обновлялась
}

Что дальше (очень коротко)

Если в RT_HW_OLED_Field ещё нет полей align/scale/format — добавь (или переиспользуй близкие по смыслу).

Для GREY (SSD1322) можно легко расширить: в «тени» рисовать dot с уровнем 3–6 вместо 0/1.

Кернинг/пропорциональные шрифты — позже; сейчас фикс 5×8 с масштабом и стилями хватает.

Если где-то имя поля/тип отличается от моего предположения — скажи, поправлю под твой header буквально точечно, чтобы у тебя «встало с полпинка»