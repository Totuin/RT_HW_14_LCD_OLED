1) Конфиг + контекст теста
// Что именно тестируем
enum class OLED_TestKind : uint8_t {
  None = 0,
  HScan,        // сканер горизонтальной линии (многоэтапный)
  VScan,        // сканер вертикальной линии
  Chess,        // шахматка
  HLines,       // горизонтальные гребёнки
  VLines,       // вертикальные гребёнки
  Fill,         // заливки (0x00/0xFF/инверсия)
  Bounce,       // «бегающий» прямоугольник
  // ... добавишь новые по мере надобности
};

// Параметры, которыми удобно рулить из скетча
struct OLED_TestCfg {
  OLED_TestKind kind = OLED_TestKind::None;
  uint16_t x0 = 0, y0 = 0;      // стартовая точка/область
  uint16_t w  = 0, h  = 0;      // размер области (0=весь экран)
  uint16_t period_ms = 16;      // шаг анимации
  uint16_t dwell_ms  = 0;       // задержка на кадр/позицию
  uint8_t  color     = 1;       // 1=вкл, 0=выкл, для bpp=1
  uint8_t  speed_px  = 1;       // скорость (пикс/шаг)
  uint8_t  cycles    = 0;       // 0=беск циклов, иначе ограничить
};

// Текущее состояние теста (многоэтапность тут)
struct OLED_TestCtx {
  uint8_t  active   = 0;   // 0=стоп, 1=идёт
  uint8_t  phase    = 0;   // текущая фаза/подэтап
  uint16_t step     = 0;   // внутренний шаг
  uint16_t frame    = 0;   // счётчик кадров
  uint32_t tlast_ms = 0;   // таймштамп последнего шага
  // переменные теста:
  uint16_t x=0, y=0;       // «головка» сканера/курсор
  int8_t   dir=+1;         // направление (+1/-1)
  uint8_t  loops=0;        // сколько циклов уже прошли
};

2) Универсальный раннер
// один entry point; вызывай из loop() после direct()
void RT_HW_OLED::runTest(uint8_t num, OLED_TestCfg& cfg, OLED_TestCtx& ctx){
  auto* dp = getDev(num); if(!dp) return;
  auto& d = *dp;

  if(!ctx.active || cfg.kind==OLED_TestKind::None) return;

  // тайминг по period_ms
  if(!d.getEventTick(cfg.period_ms)) return;

  // нормализуем область
  uint16_t W = cfg.w ? cfg.w : d.width;
  uint16_t H = cfg.h ? cfg.h : d.height;
  uint16_t X0= cfg.x0, Y0= cfg.y0;
  if(X0>=d.width || Y0>=d.height) return;
  if(X0+W > d.width)  W = d.width  - X0;
  if(Y0+H > d.height) H = d.height - Y0;

  switch(cfg.kind){
    case OLED_TestKind::HScan:  test_HScan_dev(d, cfg, ctx, X0,Y0,W,H);  break;
    case OLED_TestKind::VScan:  test_VScan_dev(d, cfg, ctx, X0,Y0,W,H);  break;
    case OLED_TestKind::Chess:  test_Chess_dev(d, cfg, ctx, X0,Y0,W,H);  break;
    case OLED_TestKind::HLines: test_HLines_dev(d, cfg, ctx, X0,Y0,W,H); break;
    case OLED_TestKind::VLines: test_VLines_dev(d, cfg, ctx, X0,Y0,W,H); break;
    case OLED_TestKind::Fill:   test_Fill_dev(d, cfg, ctx, X0,Y0,W,H);   break;
    case OLED_TestKind::Bounce: test_Bounce_dev(d, cfg, ctx, X0,Y0,W,H); break;
    default: break;
  }

  // отрисовали RAM → отдать на дисплей (полностью или только dirty)
  uint8_t run=1;
  sendPacket(num, 0, 0, run);   // len==0 → весь буфер (как мы сделали)
}

3) Многоэтапный «сканер горизонтальной линии»

Этап 0: подготовить область (очистить/залить фон).

Этап 1: двигать линию от Y0..Y0+H-1, потом обратно (или по кругу).

На каждом шаге менять только одну строку (быстро, наглядно).

inline void drawHLine_dev(RT_HW_OLED_Device& d, uint16_t x, uint16_t y, uint16_t w, uint8_t v){
  if(y>=d.height) return;
  if(x>=d.width)  return;
  if(x+w > d.width) w = d.width - x;
  for(uint16_t i=0;i<w;i++) d.dot(x+i, y, v);
}

inline void fillRect_dev(RT_HW_OLED_Device& d, uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint8_t v){
  if(x>=d.width || y>=d.height) return;
  if(x+w > d.width)  w = d.width  - x;
  if(y+h > d.height) h = d.height - y;
  for(uint16_t yy=0; yy<h; ++yy)
    for(uint16_t xx=0; xx<w; ++xx)
      d.dot(x+xx, y+yy, v);
}

void RT_HW_OLED::test_HScan_dev(RT_HW_OLED_Device& d, OLED_TestCfg& cfg, OLED_TestCtx& ctx,
                                uint16_t X0, uint16_t Y0, uint16_t W, uint16_t H)
{
  switch(ctx.phase){
    case 0: // подготовка
      fillRect_dev(d, X0,Y0, W,H, 0);  // фон
      ctx.y   = Y0;
      ctx.dir = +1;
      ctx.phase = 1;
      break;

    case 1: // движение
      // стереть предыдущую линию (опц., чтобы не «копилось»)
      if(ctx.frame>0) drawHLine_dev(d, X0, ctx.y, W, 0);

      // новая позиция
      ctx.y += ctx.dir * cfg.speed_px;
      if(ctx.y < Y0)               { ctx.y = Y0;               ctx.dir = +1; ctx.loops++; }
      if(ctx.y > Y0 + H - 1)       { ctx.y = Y0 + H - 1;       ctx.dir = -1; ctx.loops++; }

      // нарисовать
      drawHLine_dev(d, X0, ctx.y, W, cfg.color);

      // окончание по циклам (если задано)
      if(cfg.cycles && ctx.loops >= cfg.cycles){ ctx.active=0; }
      ctx.frame++;
      break;
  }
}


Аналогично для VScan (по X), HLines/VLines (ставим линии через N), Chess (блоки 8×8), Fill (заливки 0/FF/инверсия), Bounce (прямоугольник с отражениями от границ).

4) Инициализация и вызов в скетче
static OLED_TestCfg cfg;
static OLED_TestCtx ctx;

void startHScan(uint8_t num){
  cfg = {};
  cfg.kind       = OLED_TestKind::HScan;
  cfg.x0         = 0;
  cfg.y0         = 0;
  cfg.w          = 0;        // 0 = весь экран
  cfg.h          = 0;        // 0 = весь экран
  cfg.period_ms  = 16;       // ~60 FPS
  cfg.speed_px   = 1;        // 1 пикс/шаг
  cfg.color      = 1;
  cfg.cycles     = 0;        // бесконечно
  ctx = {};
  ctx.active = 1;

  // можно сразу подготовить кадр: очистка, и т.д. — раннер сам выполнит phase 0
}

void loop(){
  // ... твой direct/логика ...
  oled.direct(num, 1);

  // запуск один раз (например, по кнопке/флагу)
  // startHScan(num);

  // каждый тик — прогон теста
  RT_HW_oled.runTest(num, cfg, ctx);
}

5) Заметки

Тесты всегда рисуют только в RAM через твои примитивы dot()/fill/drawHLine....
На физический дисплей отдаёт одна строка в раннере (sendPacket(num,0,0,run)).

Учитывая, что у тебя уже есть d.getEventTick(ms), тайминг получается ровно «как у всех» слоёв.

Многоэтапность (phase/step) — гибкая: легко собрать «длинные» сценарии (подготовка → прогрев → серия анимаций → финал).

Если хочешь, могу добавить ещё 1–2 готовых теста (шахматка и «бегающий» прямоугольник) в том же стиле — чтобы ты сразу вставил и гнал регресс.