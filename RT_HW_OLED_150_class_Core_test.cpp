#include "RT_HW_OLED.h"
#include "RT_HW_CONSOLE.h"


const uint8_t RT_HW_OLED_TEST_icon1_32x32[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xC0, 0xC0, 0xE0, 0xF0, 0x70, 0x70, 0x30, 0x30, 0x30, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC0, 0xE0, 0xF0, 0xF0, 0x70, 0x30, 0x30, 0x20, 0x00, 0x00,
  0x00, 0x30, 0x78, 0xFC, 0x7F, 0x3F, 0x0F, 0x0F, 0x1F, 0x3C, 0x78, 0xF0, 0xE0, 0xC0, 0x80, 0x80, 0x80, 0x40, 0xE0, 0xF0, 0xF8, 0xFC, 0xFF, 0x7F, 0x33, 0x13, 0x1E, 0x1C, 0x1C, 0x0E, 0x07, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xC0, 0xE0, 0xF0, 0xF9, 0xF7, 0xEF, 0x5F, 0x3F, 0x7F, 0xFE, 0xFD, 0xFB, 0xF1, 0xE0, 0xC0, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x1E, 0x33, 0x33, 0x1F, 0x0F, 0x07, 0x03, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x03, 0x07, 0x0F, 0x1F, 0x3F, 0x1F, 0x0E, 0x04, 0x00, 0x00, 0x00, 0x00,
};

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//									6.Управление
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//=================================================================================================
//              					6.1.Управление устройством  
//=================================================================================================
void RT_HW_OLED::testCommon(RT_HW_OLED_TEST &t, uint8_t EN){
	if (!checkDev(t.num)){return;} auto& base=RT_HW_Base; auto& d=*dev[t.num];(void)base; (void)d;		
//-------------------------------------------------------------------------------------------------
	if(t.dir==200){if(!base.timeDelay(t.startDelay, t.workDelay, t.sizeDelay)){return;} t.dir=t.pointDelay;}
	if(t.dir==0)  {if(EN && d.permitExt) t.step=0; t.dir=10;}
//-------------------------------------------------------------------------------------------------
	if(t.dir==10) {testClear    (t,t.periodClear,0); 											if(!t.ok){return;} t.ok=0; t.dir=11;}	//--Очистка экрана;
	if(t.dir==11) {testBlink	(t,t.periodBlink,   t.qntBlink);              					if(!t.ok){return;} t.ok=0; t.dir=12;}	//--Мерцание экраном;
	if(t.dir==12) {testScanLineH(t,t.periodLineH,   t.qntLineH,   t.timeLineH);  				if(!t.ok){return;} t.ok=0; t.dir=13;} 	//--Сканирование горизонтальной линии;
	if(t.dir==13) {testScanLineV(t,t.periodLineV,   t.qntLineV,   t.timeLineV);  				if(!t.ok){return;} t.ok=0; t.dir=14;} 	//--Сканирование вертикальной линии;
	if(t.dir==14) {t.custom=(2<<4) | 0; testFillDot(t, 80, 4, 200, 10);							if(!t.ok){return;} t.ok=0; t.dir=15;} 	// 1) Диагональная решётка, шаг 4, точка 2×2:
	if(t.dir==15) {t.custom=(3<<4) | 1; testFillDot(t, 80, 6, 200, 10);							if(!t.ok){return;} t.ok=0; t.dir=16;} 	// 2) Шахматные узлы, шаг 6, точка 3×3:	
	if(t.dir==16) {t.custom=(2<<4) | 2; testFillDot(t, 60, 7, 200, 10);							if(!t.ok){return;} t.ok=0; t.dir=17;} 	// 3) «Кольца» (ромбы) от центра, шаг 5, точка 2×2:
	if(t.dir==17) {t.custom=(1<<4) | 3; testFillDot(t, 80, 8, 200, 10);							if(!t.ok){return;} t.ok=0; t.dir=18;} 	// 4) Горизонтальный дрейф столбцов, шаг 5, точка 1×1:	
	if(t.dir==18) {testClear    (t,t.periodClear,0); 											if(!t.ok){return;} t.ok=0; t.dir=22;}	//--Очистка экрана;	
//	if(t.dir==19) {d.circle (0,60,32,15,2); t.run=1; t.sizeDelay=250; t.pointDelay=20; 	t.dir=200;	return;} 		//--Окружность;
//	if(t.dir==20) {d.circle (0,60,32,30,2); t.run=1; t.sizeDelay=250; t.pointDelay=21; 	t.dir=200;	return;} 		//--Окружность;	
//	if(t.dir==21) {d.circle (0,60,32,15,1); t.run=1; t.sizeDelay=250; t.pointDelay=22;	t.dir=200;	return;} 		//--Круг;		
	if(t.dir==22) {t.custom=(2<<4) | 0; testScanCircle(t, 60, 3, 100);							if(!t.ok){return;} t.ok=0; t.dir=23;} 	//--1)Классика: одиночное кольцо наружу (шаг радиуса 2 пикселя);
	if(t.dir==23) {t.custom=(3<<4) | 1; testScanCircle(t, 60, 3, 100);							if(!t.ok){return;} t.ok=0; t.dir=24;} 	//--2)Накапливающиеся кольца (шаг 3 пикселя);
	if(t.dir==24) {t.custom=(6<<4) | 2; testScanCircle(t, 60, 3, 100);							if(!t.ok){return;} t.ok=0; t.dir=25;} 	//--3)Радар (шаг 6°);
	if(t.dir==25) {t.custom=(2<<4) | 3; testScanCircle(t, 60, 3, 100);							if(!t.ok){return;} t.ok=0; t.dir=26;} 	//--4)Пульсация (шаг 2 пикселя);
	if(t.dir==26) {t.custom=(2<<4) | 3; testScanChess (t,200, 3, 300);							if(!t.ok){return;} t.ok=0; t.dir=30;} 	//--Шахматка период=200мс, 2 цикла (от 1x1 до 8x8 и обратно);
	if(t.dir==30) {                     testLinesH    (t, 500);	 					if(!t.ok){return;} t.ok=0; t.dir=31;}
	if(t.dir==31) {                     testLinesV    (t, 500); 						if(!t.ok){return;} t.ok=0; t.dir=32;}
	if(t.dir==32) {                     testLinesGrid (t, 500); 						if(!t.ok){return;} t.ok=0; t.dir=33;}	
	if(t.dir==33) {                     testRunBounce (t, 500, 2000, 250, 40, 20); 				if(!t.ok){return;} t.ok=0; t.dir=100;}	
	if(t.dir==100){t.sizeDelay=2000;  t.pointDelay=0;    							  		 t.dir=200;	  return;}	//--Переход на повтор;
	if(t.dir==120){t.sizeDelay=1000;  t.pointDelay=30;    							  		 t.dir=200;	  return;}	//--Переход на повтор;	
};

void RT_HW_OLED::testCommonSend(RT_HW_OLED_TEST &t, uint8_t EN){
	if (!checkDev(t.num)){return;} auto& base=RT_HW_Base; auto& d=*dev[t.num];(void)base; (void)d;		
//-------------------------------------------------------------------------------------------------	
	 testCommon(t, EN);   
//	 d.sendPacket(0,0,t.run); //----Отправляем буфер в дисплей
	 d.sendBuffer(0,0,t.run); //----Отправляем буфер в дисплей	 
};	 
//=================================================================================================
//              					6.2.Очистка.заполнение экрана;  
//=================================================================================================
void RT_HW_OLED::testClear(RT_HW_OLED_TEST &t, uint16_t period, uint8_t fill){
	if (!checkDev(t.num)){return;} auto& base=RT_HW_Base; auto& d=*dev[t.num];(void)base; (void)d;		
  auto& cns  = RT_HW_console; (void)cns;
//-------------------------------------------------------------------------------------------------
	if(t.step==200){if(!base.timeDelay(t.startDelay, t.workDelay, t.sizeDelay)){return;} t.step=t.pointDelay;}
	if(t.step==0)  {t.ok=1; if(bitRead(t.config,RT_HW_OLED_TEST_CLEAR)) {t.workDelay=t.run=t.ok=0; t.step=10;}} //--Подготовка;		
//--------------------------------------------------------------------------------------------------
	if(t.step==10){d.clear(0,fill); t.run=1; t.sizeDelay=period; t.pointDelay=30; t.step=200; return;}		//--Очистка   экрана;		
	if(t.step==30){t.step=0; t.ok=1;	          		   								   return;}		//--Завершение;			
};			
//=================================================================================================
//              					6.3.Мерцание экраном  
//=================================================================================================
void RT_HW_OLED::testBlink(RT_HW_OLED_TEST &t, uint16_t period, uint8_t qnt){
	if (!checkDev(t.num)){return;} auto& base=RT_HW_Base; auto& d=*dev[t.num];(void)base; (void)d;		
//-------------------------------------------------------------------------------------------------
	if(t.step==200){if(!base.timeDelay(t.startDelay, t.workDelay, t.sizeDelay)){return;} t.step=t.pointDelay;}
	if(t.step==0)  {t.ok=1; t.workDelay=t.cntQnt=t.run=t.ok=0; t.step=10;} //--Подготовка;
//--------------------------------------------------------------------------------------------------
	if(t.step==10){d.clear(0,RT_HW_OLED_FILL_OFF); 	t.run=1; t.sizeDelay=period; t.pointDelay=20; t.step=200; return;}		//--Очистка   экрана;
	if(t.step==20){d.clear(0,RT_HW_OLED_FILL_ON); 	t.run=1; t.sizeDelay=period; t.pointDelay=30; t.step=200; return;}		//--Заполнение экрана;			
	if(t.step==30){if(++t.cntQnt>=qnt){t.ok=1; t.step=0;}	 									 else{t.step=10;} return;}		//--Проверка кол-ва циклов;	
};
//=================================================================================================
//              					6.4.Сканер горизонтальной линии (H)
//=================================================================================================
void RT_HW_OLED::testScanLineH(RT_HW_OLED_TEST &t, uint16_t period, uint8_t qnt, uint16_t time){
	if (!checkDev(t.num)){return;} auto& base=RT_HW_Base; auto& d=*dev[t.num]; (void)base; (void)d;
//-------------------------------------------------------------------------------------------------
	if(t.step==200){if(!base.timeDelay(t.startDelay, t.workDelay, t.sizeDelay)){return;} t.step=t.pointDelay; }
	if(t.step==0)  {t.ok=1; if(bitRead(t.config,RT_HW_OLED_TEST_SCAN_LINEH)) {							//--Инициализация
					t.workDelay=t.cntQnt=t.run=t.ok=0; t.a=0; t.b=(uint16_t)d.height; t.step=10;}} 		//			функции;		
	if(t.step==10) {if(t.b<d.height){d.lineH(0,(int16_t)t.b,0,(int16_t)(d.width-1),RT_HW_OLED_FILL_OFF);}					//--Cтереть предыдущую линию (если была);
					if(t.a<d.height){d.lineH(0,(int16_t)t.a,0,(int16_t)(d.width-1),RT_HW_OLED_FILL_ON);}					//--Нарисовать текущую линию;
					t.run=1;  t.b=t.a;  t.a++;  		//--Отправить в дисплей,запомнить предыдущую/установить следующую строки;
					if(t.a>=d.height){t.a=0;	if(++t.cntQnt>=qnt){			t.step=20;  return;}}	//--Переход на завершение;		
					t.sizeDelay=time; t.pointDelay=10;							t.step=200; return;}	//--Период между кадрами;
	if(t.step==20) {d.clear(0,RT_HW_OLED_FILL_OFF); t.run=1; t.sizeDelay=time; t.pointDelay=30;	t.step=200; return;}	//--Очистка экрана;		
	if(t.step==30) {t.ok=1; 													t.step=0;	return;}	//--Успешное завершение;			
};
//=================================================================================================
//              					6.5.Сканер вертикальной линии (V)
//=================================================================================================
void RT_HW_OLED::testScanLineV(RT_HW_OLED_TEST &t, uint16_t period, uint8_t qnt, uint16_t time){
	if (!checkDev(t.num)){return;} auto& base=RT_HW_Base; auto& d=*dev[t.num]; (void)base; (void)d;
//-------------------------------------------------------------------------------------------------
	if(t.step==200){if(!base.timeDelay(t.startDelay, t.workDelay, t.sizeDelay)){return;} t.step=t.pointDelay;}
	if(t.step==0)  {t.ok=1; if(bitRead(t.config,RT_HW_OLED_TEST_SCAN_LINEH)) {							//--Инициализация
					t.workDelay=t.cntQnt=t.run=t.ok=0; t.a=0; t.b=(uint16_t)d.width; t.step=10;}} 		//			функции;
	if(t.step==10) {if(t.b<d.width) {d.lineV(0,(int16_t)t.b,0,(int16_t)(d.height-1),d.colorDefault(0));}				//--Cтереть предыдущую линию (если была);
					if(t.a<d.width) {d.lineV(0,(int16_t)t.a,0,(int16_t)(d.height-1),d.colorDefault(1));}				//--Нарисовать текущую линию;
					t.run=1;  t.b=t.a;  t.a++;			//--Отправить в дисплей,запомнить предыдущую/установить следующую строки;
					if(t.a>=d.width){t.a=0;	if(++t.cntQnt>=qnt){				t.step=20;	return;}}	//--Переход на завершение;		
					t.sizeDelay=time; t.pointDelay=10;							t.step=200;	return;}	//--Период между кадрами;
	if(t.step==20){d.clear(0,0); t.run=1; t.sizeDelay=time; t.pointDelay=30;	t.step=200; return;}	//--Очистка экрана;		
	if(t.step==30){t.ok=1; 														t.step=0;	return;}	//--Успешное завершение;		
};
//=================================================================================================
//              					6.6.Заливка точками с шагом (FILL_DOT)
//  period — задержка между кадрами (мс)
//  qnt    — число полных фаз-циклов
//  time   — финальная задержка перед завершением (мс)
//  step   — шаг сетки (1..)
//  t.custom:
//     low nibble  (0..3)  = mode
//     high nibble (1..4)  = dotSize (0 трактуем как 1)
//=================================================================================================
static inline void _oled_dotBlock(RT_HW_OLED_Device& d, int16_t x, int16_t y, uint8_t s){
	for(int16_t yy=0; yy<s; ++yy){
		int16_t ry=y+yy; if(ry<0||ry>=d.height) continue;
		for(int16_t xx=0; xx<s; ++xx){
			int16_t rx=x+xx; if(rx<0||rx>=d.width)  continue;
			d.dot(0, rx, ry, 1);
		}
	}
};
//=================================================================================================
//
//=================================================================================================
void RT_HW_OLED::testFillDot(RT_HW_OLED_TEST &t, uint16_t period, uint8_t qnt, uint16_t time, uint8_t step){
	if (!checkDev(t.num)){return;}
	auto& base=RT_HW_Base; auto& d=*dev[t.num]; (void)base; (void)d;
//-------------------------------------------------------------------------------------------------
	if(t.step==200){ if(!base.timeDelay(t.startDelay, t.workDelay, t.sizeDelay)){return;} t.step=t.pointDelay; }
//-------------------------------------------------------------------------------------------------
	if(t.step==0){t.ok=1; if(bitRead(t.config, RT_HW_OLED_TEST_FILL_DOT)){
				  t.workDelay=0; t.cntQnt=0; t.run=0; t.ok=0; t.p1 = (step==0?1:step);          //--step
				  // распаковка режима и размера точки
				  uint8_t mode    = (t.custom & 0x0F);
				  uint8_t dotSize = (t.custom >> 4) & 0x0F; if(dotSize==0) dotSize=1; if(dotSize>4) dotSize=4;
				  t.a = 0;                           //--фаза (0..p1-1)
			      t.p2 = ((dotSize&0x0F)<<4) | (mode&0x0F);  //--сохраним для шагов
			      t.step=10;}	return;}
//------------------------------------------Кадр---------------------------------------------------
	if(t.step==10){d.clear(0,0);
		uint16_t W=d.width, H=d.height;
		uint16_t st=t.p1;
		uint8_t  mode    =  (t.p2 & 0x0F);
		uint8_t  dotSize = ((t.p2 >> 4) & 0x0F);
	switch(mode){
	default:
	case 0: { // Диагональная решётка (мягкий дрейф)  рисуем «узлы» сетки с фазовым сдвигом
	         int16_t start = (int16_t)t.a; for(int16_t y=start; y<(int16_t)H; y+=st){
				 for(int16_t x=start; x<(int16_t)W; x+=st){_oled_dotBlock(d,x,y,dotSize);}}} break;
	case 1: { // Шахматные узлы (клетки «пульсируют») смещения по X/Y разные → эффект шахматного дрейфа
			 int16_t sx = (int16_t)t.a; int16_t sy = (int16_t)((t.a + st/2) % st);
				for(int16_t y=sy; y<(int16_t)H; y+=st){for(int16_t x=sx; x<(int16_t)W; x+=st){ // фильтруем «каждую вторую» клетку для шахматки
					if( (((x - sx)/st + (y - sy)/st) & 1) == 0 ){_oled_dotBlock(d,x,y,dotSize);}}}} break;
	case 2: { // «Кольца» ромбовидные (L1-норма) из точек от центра
				int16_t cx=(int16_t)(W/2), cy=(int16_t)(H/2);
				for(int16_t y=0; y<(int16_t)H; ++y){int16_t dy = (y - cy); if(dy<0) dy=-dy;	
					for(int16_t x=0; x<(int16_t)W; ++x){	// ускоряем: проверяем только строки, где условие по y может выполниться
						int16_t dx = (x - cx); if(dx<0) dx=-dx; int16_t ring = (dx + dy);      // L1 расстояние	
						if( ((ring - (int16_t)t.a) % (int16_t)st + (int16_t)st) % (int16_t)st == 0 ){// Рисуем точки на «кольцах», сдвигая фазу
							_oled_dotBlock(d,x,y,dotSize);}}}} break;
	case 3: { // Горизонтальный дрейф столбцов точек по Y шаг = st, по X сдвиг фазы t.a
				int16_t sx = (int16_t)t.a;
				for(int16_t x=sx; x<(int16_t)W; x+=st){for(int16_t y=0; y<(int16_t)H; y+=st){_oled_dotBlock(d,x,y,dotSize);}}} break;
	}
		t.run=1; t.a++; // фаза
		if(t.a>=st){t.a=0; if(++t.cntQnt>=qnt){ t.step=20; return; }}
		t.sizeDelay = period;
		t.pointDelay= 10;
		t.step=200;
		return;
	}
//------------------------------------------Завершение---------------------------------------------
	if(t.step==20){ d.clear(0,0); t.run=1; t.sizeDelay=time; t.pointDelay=30; t.step=200; return; }
	if(t.step==30){ t.ok=1; t.step=0; return; }
};


//=================================================================================================
//              					6.7. Сканер концентрических окружностей (CIRCLE)
//  period — задержка между кадрами (мс)
//  qnt    — число полных проходов (см. режимы ниже)
//  time   — финальная задержка перед завершением (мс)
//  t.custom: low nibble=mode (0..3), high nibble=step (если 0 → 1)
//=================================================================================================
void RT_HW_OLED::testScanCircle(RT_HW_OLED_TEST &t, uint16_t period, uint8_t qnt, uint16_t time){
	if (!checkDev(t.num)){return;}
	auto& base=RT_HW_Base;
	auto& d=*dev[t.num]; (void)base; (void)d;
//-------------------------------------------------------------------------------------------------
	if(t.step==200){ if(!base.timeDelay(t.startDelay, t.workDelay, t.sizeDelay)){return;} t.step=t.pointDelay; }
//-------------------------------------------------------------------------------------------------
// 														Инициализация
//-------------------------------------------------------------------------------------------------
	if(t.step==0)  {t.ok=1; if(bitRead(t.config, RT_HW_OLED_TEST_SCAN_CIRCLE)){
					t.workDelay=0; t.cntQnt=0; t.run=0; t.ok=0;
					uint8_t mode = (t.custom & 0x0F); uint8_t st=(t.custom >> 4)&0x0F; if(st==0){st=1;} t.p1=st; t.p2=mode; t.a=1; t.b=0; t.phase = 0; //--step (градусы для радара)
					if(mode==2){int16_t cx=d.width/2, cy=d.height/2;	int16_t rmax = ((d.width<d.height)?d.width:d.height)/2 - 1; // <-- без среза
								d.clear(0,0); d.circle(0, cx, cy, rmax, RT_HW_OLED_FILL_BORDERS); t.run=1; t.a=0; t.b=361;     //--текущий угол (градусы), //--сентинел: «не стирать в первом кадре»
							   }t.step=10;} return;}
//-------------------------------------------------------------------------------------------------
// 															Кадры
//-------------------------------------------------------------------------------------------------
	if(t.step==10){uint8_t mode=t.p2; uint8_t st=t.p1; int16_t cx=d.width/2, cy=d.height/2;
				   int16_t rmax = (d.width<d.height ? d.width : d.height)/2;
					switch(mode){
						default:
						case 0: { //--одиночное кольцо наружу (стираем предыдущее)
							if(t.b>0){d.circle(0, cx, cy, (int16_t)t.b, RT_HW_OLED_FILL_OFF); }		//--Стираем предыдущий круг (заметание диска внутрь — это ок для теста)
									  d.circle(0, cx, cy, (int16_t)t.a, RT_HW_OLED_FILL_BORDERS); 	//--Рисуем новый бордер;
						              t.run=1; t.b=t.a; t.a+=st;
									  if(t.a>rmax){t.a=1; t.b=0; if(++t.cntQnt>=qnt){ t.step=20; break;}}
									  t.sizeDelay=period; t.pointDelay=10; t.step=200;} break;
						case 1: { // накапливающиеся кольца (через шаг)
				// рисуем только текущий радиус, не стирая предыдущие
				d.circle(0, cx, cy, (int16_t)t.a, RT_HW_OLED_FILL_BORDERS);

				t.run=1;
				t.a += st;
				if(t.a>rmax){
					// завершили проход: очищаем и выходим
					if(++t.cntQnt>=qnt){ t.step=20; }
					else {
						d.clear(0,0); t.run=1;
						t.a=1; t.b=0;
						t.sizeDelay=period; t.pointDelay=10; t.step=200;
					}
					break;
				}
				t.sizeDelay=period; t.pointDelay=10; t.step=200;
			} break;

case 2: { // «радар»: вращающийся луч
    const float DEG2RAD = 0.01745329252f;
    int16_t rmax = ((d.width<d.height)?d.width:d.height)/2 - 1;

    // при первом кадре нарисовать окружность и больше её не трогать
    if(t.b == 361){   // 361 = «сентинел», см. инициализацию
        d.clear(0,0);
        d.circle(0, cx, cy, rmax, RT_HW_OLED_FILL_BORDERS);
        t.run=1;
    } else {
        // стираем предыдущий луч (чёрной линией по тому же пути)
        float aPrev = (float)t.b * DEG2RAD;
        int16_t xPrev = (int16_t)(cx + (int16_t)roundf(rmax * cosf(aPrev)));
        int16_t yPrev = (int16_t)(cy + (int16_t)roundf(rmax * sinf(aPrev)));
        d.line(0, cx, cy, xPrev, yPrev, 0);

        // восстанавливаем окружность в точке, где луч стёр пиксель
        d.circle(0, cx, cy, rmax, RT_HW_OLED_FILL_BORDERS);
    }

    // рисуем новый луч
    float aNow = (float)t.a * DEG2RAD;
    int16_t xNow = (int16_t)(cx + (int16_t)roundf(rmax * cosf(aNow)));
    int16_t yNow = (int16_t)(cy + (int16_t)roundf(rmax * sinf(aNow)));
    d.line(0, cx, cy, xNow, yNow, 1);

    t.run=1;
    t.b = t.a;
    t.a += st;
    if(t.a >= 360){
        t.a -= 360;
        if(++t.cntQnt >= qnt){ t.step=20; return; }
    }

    t.sizeDelay = period;
    t.pointDelay= 10;
    t.step=200;
} break;

case 3: { // пульсация: r ↑ … rmax → ↓ … 1
    int16_t rmax = ((d.width<d.height)?d.width:d.height)/2 - 1; // фикс «среза»

    // стираем предыдущую окружность
    if(t.b>0){ d.circle(0, cx, cy, (int16_t)t.b, RT_HW_OLED_FILL_OFF); }
    // рисуем текущую
    d.circle(0, cx, cy, (int16_t)t.a, RT_HW_OLED_FILL_BORDERS);

    t.run=1;
    t.b = t.a;

    if(t.phase==0){ 
        // растём
        t.a += st;
        if(t.a >= rmax){ 
            t.a = rmax; 
            t.phase = 1; 
        }
    }else{ 
        // сжимаемся
        if(t.a > st) t.a -= st; else t.a = 1;
        if(t.a <= 1 && t.phase==1){
            t.phase = 0;      //-- один полный цикл «туда-обратно»
            if(++t.cntQnt >= qnt){ t.step=20; return; }
        }
    }

    t.sizeDelay = period;
    t.pointDelay= 10;
    t.step=200;
} break;
		}
		return;
	}

	// Завершение
	if(t.step==20){ d.clear(0,0); t.run=1; t.sizeDelay=time; t.pointDelay=30; t.step=200; return; }
	if(t.step==30){ t.ok=1; t.step=0; return; }
}

//=================================================================================================
// 6.x Шахматка с инверсией (SCAN_CHESS)
// cellMin=1, cellMax=8
// period — задержка между кадрами
// qnt    — число циклов инверсии
// time   — финальная задержка
//=================================================================================================
void RT_HW_OLED::testScanChess(RT_HW_OLED_TEST &t, uint16_t period, uint8_t qnt, uint16_t time){
	if (!checkDev(t.num)){return;}
	auto& base=RT_HW_Base; 
	auto& d=*dev[t.num];

	if(t.step==200){ if(!base.timeDelay(t.startDelay,t.workDelay,t.sizeDelay)){return;} t.step=t.pointDelay; }

	// инициализация
	if(t.step==0){
		t.ok=1;
		if(bitRead(t.config,RT_HW_OLED_TEST_SCAN_CHESS)){
			t.workDelay=t.cntQnt=t.run=t.ok=0;
			t.a=1;             //--текущий размер клетки (1..8)
			t.b=0;             //--флаг инверсии (0/1)
			t.step=10;
		}
		return;
	}

	// кадр
	if(t.step==10){
		d.clear(0,0);

		uint16_t W=d.width;
		uint16_t H=d.height;
		uint8_t cell=(uint8_t)t.a;
		uint8_t inv =(uint8_t)t.b;

		// рисуем шахматку
		for(int16_t y=0;y<H;y+=cell){
			for(int16_t x=0;x<W;x+=cell){
				// определяем цвет клетки
				uint8_t col = (((x/cell)+(y/cell)) & 1) ^ inv;
				if(col){
					// рисуем заполненный прямоугольник cell×cell
					for(int16_t yy=0;yy<cell;yy++){
						if(y+yy>=H) break;
						d.lineH(0,y+yy,x,(int16_t)min<int16_t>(x+cell-1,W-1),1);
					}
				}
			}
		}

		t.run=1;

		// обновление состояния
		t.b ^= 1;          //--инверсия шахматки
		if(t.b==0){        //--каждый раз, когда инверсия вернулась в исходное
			t.a++;         //--увеличиваем размер клетки
			if(t.a>8){     //--дошли до cell=8
				t.a=1;
				if(++t.cntQnt>=qnt){ t.step=20; return; }
			}
		}

		t.sizeDelay=period;
		t.pointDelay=10;
		t.step=200;
		return;
	}

	// завершение
	if(t.step==20){ d.clear(0,0); t.run=1; t.sizeDelay=time; t.pointDelay=30; t.step=200; return; }
	if(t.step==30){ t.ok=1; t.step=0; return; }
}

//=================================================================================================
// 6.8 Горизонтальные гребёнки (статическая сетка с разным шагом)
//=================================================================================================
void RT_HW_OLED::testLinesH(RT_HW_OLED_TEST &t, uint16_t period){
	if (!checkDev(t.num)){return;}
	auto& base=RT_HW_Base; auto& d=*dev[t.num];
	if(t.step==200){ if(!base.timeDelay(t.startDelay,t.workDelay,t.sizeDelay)){return;} t.step=t.pointDelay; }

	if(t.step==0){
		t.ok=1;
		if(bitRead(t.config,RT_HW_OLED_TEST_LINES_H)){
			t.workDelay=t.run=t.ok=0;
			t.step=10;
		}
		return;
	}

	if(t.step==10){
		d.clear(0,0);

		int16_t H = d.height;
		int16_t W = d.width;
		int16_t zone = H/4;   //--четыре зоны по высоте

		// шаги для разных зон
		const int steps[4] = {2,4,6,8};

		for(int z=0; z<4; z++){
			int16_t y0 = z*zone;
			int16_t y1 = (z==3?H-1:(z+1)*zone-1);
			int st = steps[z];
			for(int y=y0; y<=y1; y+=st){
				d.lineH(0, y, 0, W-1, 1);
			}
		}

		t.run=1;
		t.sizeDelay=period; t.pointDelay=20; t.step=200; return;
	}

	if(t.step==20){ t.ok=1; t.step=0; return; }
}

//=================================================================================================
// 6.9 Вертикальные гребёнки (статическая сетка с разным шагом)
//=================================================================================================
void RT_HW_OLED::testLinesV(RT_HW_OLED_TEST &t, uint16_t period){
	if (!checkDev(t.num)){return;}
	auto& base=RT_HW_Base; auto& d=*dev[t.num];
	if(t.step==200){ if(!base.timeDelay(t.startDelay,t.workDelay,t.sizeDelay)){return;} t.step=t.pointDelay; }

	if(t.step==0){
		t.ok=1;
		if(bitRead(t.config,RT_HW_OLED_TEST_LINES_V)){
			t.workDelay=t.run=t.ok=0;
			t.step=10;
		}
		return;
	}

	if(t.step==10){
		d.clear(0,0);

		int16_t H = d.height;
		int16_t W = d.width;
		int16_t zone = W/4;   //--четыре зоны по ширине

		const int steps[4] = {2,4,6,8};

		for(int z=0; z<4; z++){
			int16_t x0 = z*zone;
			int16_t x1 = (z==3?W-1:(z+1)*zone-1);
			int st = steps[z];
			for(int x=x0; x<=x1; x+=st){
				d.lineV(0, x, 0, H-1, 1);
			}
		}

		t.run=1;
		t.sizeDelay=period; t.pointDelay=20; t.step=200; return;
	}

	if(t.step==20){ t.ok=1; t.step=0; return; }
}
//=================================================================================================
// 6.10 Комбинированная сетка (горизонтальные + вертикальные гребёнки)
//=================================================================================================
void RT_HW_OLED::testLinesGrid(RT_HW_OLED_TEST &t, uint16_t period){
	if (!checkDev(t.num)){return;}
	auto& base=RT_HW_Base; 
	auto& d=*dev[t.num]; (void)base; (void)d;

	if(t.step==200){ 
		if(!base.timeDelay(t.startDelay,t.workDelay,t.sizeDelay)){return;} 
		t.step=t.pointDelay; 
	}

	if(t.step==0){
		t.ok=1;
		if(bitRead(t.config,RT_HW_OLED_TEST_LINES_H) || bitRead(t.config,RT_HW_OLED_TEST_LINES_V)){
			t.workDelay=t.run=t.ok=0;
			t.step=10;
		}
		return;
	}

	if(t.step==10){
		d.clear(0,0);

		int16_t H = d.height;
		int16_t W = d.width;

		// делим экран на 4 зоны по вертикали
		int16_t zoneH = H/4;
		const int steps[4] = {2,4,6,8};

		for(int z=0; z<4; z++){
			int16_t y0 = z*zoneH;
			int16_t y1 = (z==3?H-1:(z+1)*zoneH-1);
			int st = steps[z];

			// горизонтальные линии в зоне
			for(int16_t y=y0; y<=y1; y+=st){
				d.lineH(0,y,0,W-1,1);
			}
			// вертикальные линии в зоне
			for(int16_t x=0; x<W; x+=st){
				d.lineV(0,x,y0,y1,1);
			}
		}

		t.run=1;
		t.sizeDelay=period; 
		t.pointDelay=20; 
		t.step=200; 
		return;
	}

	if(t.step==20){ t.ok=1; t.step=0; return; }
}
//=================================================================================================
// 6.10 Бегающая фигура (хаотичное движение в течение time мс)
//=================================================================================================
void RT_HW_OLED::testRunBounce(RT_HW_OLED_TEST &t, uint16_t period, uint16_t timeTask, uint16_t timeStep, uint8_t wBox, uint8_t hBox){
    if (!checkDev(t.num)){return;}
    auto& base=RT_HW_Base;
    auto& d=*dev[t.num]; (void)base; (void)d;
//-------------------------------------------------------------------------------------------------
    if(t.step==200){if(!base.timeDelay(t.startDelay,t.workDelay,t.sizeDelay)){return;} t.step=t.pointDelay; }
//-------------------------------------------------------------------------------------------------
    if(t.step==0)  {t.ok=1; if(bitRead(t.config,RT_HW_OLED_TEST_RUN_BOUNCE)){t.timeBegin = millis(); t.run=0; t.ok=0; t.step=10;} return;}
    if(t.step==10) {d.clear(0,RT_HW_OLED_FILL_OFF);	int16_t x0 = rand() % (d.width  - wBox);
									int16_t y0 = rand() % (d.height - hBox);
									int16_t x1 = x0 + wBox - 1;
									int16_t y1 = y0 + hBox - 1;
					  d.ellipse(0,x1,y1,25,15,RT_HW_OLED_FILL_WHITE, RT_HW_OLED_FILL_NO);
					//d.diamond(0,x1,y1,55,35,RT_HW_OLED_FILL_WHITE, RT_HW_OLED_FILL_NO);
					//d.diamond(0,x1,y1,55,35,RT_HW_OLED_FILL_NO,    RT_HW_OLED_FILL_BLACK);					
					//d.roundRect(0,x0,y0,x1,y1,4, RT_HW_OLED_FILL_WHITE, RT_HW_OLED_FILL_BLACK);
					//d.triangle(0,15,15, 50,60, 80, 10, RT_HW_OLED_FILL_WHITE, RT_HW_OLED_FILL_BLACK);				
					//d.roundRect(0,x0,y0,x1,y1,4, RT_HW_OLED_FILL_WHITE, RT_HW_OLED_FILL_NO);	
					//d.circle(0,x0,y0,25,RT_HW_OLED_FILL_WHITE, RT_HW_OLED_FILL_BLACK);	
					//d.circle(0,x0,y0,25,RT_HW_OLED_FILL_ON, RT_HW_OLED_FILL_BLACK);						  
					  t.run=1;					
					
					if(base.getIsTimerMs(t.timeBegin, timeTask)) {t.step=20; 	return;}        // проверка окончания времени
					t.sizeDelay=timeStep; t.pointDelay=10; t.step=200; 			return;}
    if(t.step==20) {d.clear(0,RT_HW_OLED_FILL_OFF); t.run=1; t.sizeDelay=period; t.pointDelay=30; t.step=200; return;}
    if(t.step==30) {t.ok=1; 													t.step=0; 	return;}
};


//=================================================================================================
// 						7.1 Базовые: CLEAR, BLINK, SCAN_CHESS
//=================================================================================================
uint8_t RT_HW_OLED::testGroupBasic(RT_HW_OLED_TEST &t){
    uint8_t testOk=0;
	switch(t.selectTest){
        case 0:  testClear    (t,0);         				   		t.ok=0; t.selectTest=10;  break;
        case 10: testBlink    (t,500,4);     	if(!t.ok) return 0; t.ok=0; t.selectTest=20;  break;
        case 20: testScanChess(t,120,1,200);	if(!t.ok) return 0; t.ok=0; t.selectTest=30;  break;
		case 30: testOk=1;																	  break;
    }			 if(testOk) {t.selectTest=0; return 1;}   return 0;
};
//=================================================================================================
// 						7.2 Сканеры
//=================================================================================================
uint8_t RT_HW_OLED::testGroupScan(RT_HW_OLED_TEST &t){
    uint8_t testOk=0;
    switch(t.selectTest){
        case 0:  testScanLineH (t,50,2,50); 	if(!t.ok) return 0; t.ok=0; t.selectTest=10;  break;
        case 10: testScanLineV (t,50,2,50); 	if(!t.ok) return 0; t.ok=0; t.selectTest=20;  break;
        case 20: testFillDot   (t,80,2,50,4); 	if(!t.ok) return 0; t.ok=0; t.selectTest=30;  break;
        case 30: testScanCircle(t,50,1,200); 	if(!t.ok) return 0; t.ok=0; t.selectTest=40;  break;
		case 40: testOk=1;																	  break;
    }			 if(testOk) {t.selectTest=0; return 1;}   return 0;
};
//=================================================================================================
// 						7.3 Графические узоры
//=================================================================================================
uint8_t RT_HW_OLED::testGroupPattern(RT_HW_OLED_TEST &t){
    uint8_t testOk=0;
   switch(t.selectTest){
        case 0:  testLinesH   (t,500); 			if(!t.ok) return 0; t.ok=0; t.selectTest=10;  break;
        case 10: testLinesV   (t,500); 			if(!t.ok) return 0; t.ok=0; t.selectTest=20;  break;
        case 20: testLinesGrid(t,500);  		if(!t.ok) return 0; t.ok=0; t.selectTest=30;  break;
        case 30: testRunBounce(t,80,50,0,16,8); if(!t.ok) return 0; t.ok=0; t.selectTest=40;  break;
		case 40: testOk=1;																	  break;
    }			 if(testOk) {t.selectTest=0; return 1;}   return 0;
};
//=================================================================================================
// 						7.1 Базовые: CLEAR, BLINK, SCAN_CHESS
//=================================================================================================
void  RT_HW_OLED::testGroupSend(RT_HW_OLED_TEST &t){
	if (!checkDev(t.num)){return;} auto& base=RT_HW_Base; auto& d=*dev[t.num];(void)base; (void)d;		
//-------------------------------------------------------------------------------------------------	
	if(t.dirTest==0){if(testGroupBasic(t))	{t.dirTest=1;}}
	if(t.dirTest==1){if(testGroupScan(t))	{t.dirTest=2;}}	
	if(t.dirTest==2){if(testGroupScan(t))	{t.dirTest=0;}}	
//  d.sendPacket(0,0,t.run); 			//----Отправляем буфер в дисплей 
    d.sendBuffer (0,0,t.run); 			//----Отправляем буфер в дисплей 	
};	

//=================================================================================================
// 						7.1 BLINK с отправкой
//=================================================================================================
void  RT_HW_OLED::testBlinkSend(RT_HW_OLED_TEST &t){
	if (!checkDev(t.num)){return;} auto& base=RT_HW_Base; auto& d=*dev[t.num];(void)base; (void)d;		
//-------------------------------------------------------------------------------------------------	
	testBlink    (t,500,4); 
	
//  d.sendPacket(0,0,t.run); 			//----Отправляем буфер в дисплей 
    d.sendBuffer (0,0,t.run); 			//----Отправляем буфер в дисплей 	
};	

//=================================================================================================
// Универсальный кадр-тест: очистка → рисование → отправка
//=================================================================================================
void RT_HW_OLED::testFrame(RT_HW_OLED_TEST &t,
                           void (*draw)(RT_HW_OLED_Device&,RT_HW_OLED_TEST&)){
    if(!checkDev(t.num)){return;}
    auto& d=*dev[t.num];
    d.clear(0,d.colorDefault(0));   //--Очистка кадра
    draw(d,t);    					//--Вызов "рисовальщика"
    d.sendBuffer(0,0,t.run);    	//--Отправка в дисплей
}

//=================================================================================================
//              					6.1.Управление устройством  
//=================================================================================================
void RT_HW_OLED::testDevice(RT_HW_OLED_TEST &t, uint8_t EN){
    auto& cns  = RT_HW_console;  (void)cns;
	if (!checkDev(t.num)){return;} auto& base=RT_HW_Base; auto& d=*dev[t.num];(void)base; (void)d;		
//-------------------------------------------------------------------------------------------------	
	uint16_t tsLineH=75, tsLineV=40;
//-------------------------------------------------------------------------------------------------
	if(t.dir==200){if(!base.timeDelay(t.startDelay, t.workDelay, t.sizeDelay)){return;} t.dir=t.pointDelay;}
	if(t.dir==0)  {if(EN && d.permitExt) {
				   if(d.typeBus==RT_HW_OLED_TYPE_BUS_SPI){tsLineH=5; tsLineV=5;} t.step=0; t.dir=10;
				   d.bkColor=8; d.cyrillic=1;
				}}
//-------------------------------------------------------------------------------------------------
	if(t.dir==10) {testClear(t,500,RT_HW_OLED_FILL_OFF); 		if(!t.ok){return;} t.ok=0; t.dir=90;}	//--Очистка экрана;
	if(t.dir==11) {testClear(t,500,RT_HW_OLED_FILL_ON); 		if(!t.ok){return;} t.ok=0; t.dir++;}	//--Очистка экрана;
	if(t.dir==12) {testClear(t,500,RT_HW_OLED_FILL_BLACK); 		if(!t.ok){return;} t.ok=0; t.dir++;}	//--Очистка экрана;
	if(t.dir==13) {testClear(t,500,RT_HW_OLED_FILL_BG); 		if(!t.ok){return;} t.ok=0; t.dir++;}	//--Очистка экрана;
	if(t.dir==14) {testClear(t,500,RT_HW_OLED_FILL_BLACK); 		if(!t.ok){return;} t.ok=0; t.dir++;}	//--Очистка экрана;
	if(t.dir==15) {testClear(t,500,RT_HW_OLED_FILL_FG); 		if(!t.ok){return;} t.ok=0; t.dir++;}	//--Очистка экрана;
	if(t.dir==16) {testClear(t,500,RT_HW_OLED_FILL_BLACK); 		if(!t.ok){return;} t.ok=0; t.dir++;}	//--Очистка экрана;
	if(t.dir==17) {testClear(t,500,RT_HW_OLED_FILL_BK); 		if(!t.ok){return;} t.ok=0; t.dir++;}	//--Очистка экрана;	
	if(t.dir==18) {testClear(t,500,RT_HW_OLED_FILL_WHITE); 		if(!t.ok){return;} t.ok=0; t.dir=0;}	//--Очистка экрана;		
//-------------------------------------------------------------------------------------------------	
	if(t.dir==20) {testScanLineH(t,500, 2, tsLineH);  				if(!t.ok){return;} t.ok=0; t.dir++;} 	//--Сканирование горизонтальной линии;
	if(t.dir==21) {testScanLineV(t,500, 2, tsLineV);  				if(!t.ok){return;} t.ok=0; t.dir=70;} 	//--Сканирование вертикальной линии;
//-------------------------------------------------------------------------------------------------	
	if(t.dir==30) {t.custom=(1<<4) | 0; testFillDot(t, 80, 3, 200, 10);	if(!t.ok){return;} t.ok=0; t.dir++;} 	// 1) Диагональная решётка, шаг 4, точка 2×2:
	if(t.dir==31) {t.custom=(2<<4) | 1; testFillDot(t, 80, 3, 200, 10);	if(!t.ok){return;} t.ok=0; t.dir++;} 	// 2) Шахматные узлы, шаг 6, точка 3×3:	
	if(t.dir==32) {t.custom=(4<<4) | 3; testFillDot(t, 60, 3, 200, 10);	if(!t.ok){return;} t.ok=0; t.dir++;} 	// 3) «Кольца» (ромбы) от центра, шаг 5, точка 2×2:
	if(t.dir==33) {t.custom=(3<<4) | 2; testFillDot(t, 80, 3, 200, 10);	if(!t.ok){return;} t.ok=0; t.dir++;} 	// 4) Горизонтальный дрейф столбцов, шаг 5, точка 1×1:	
	if(t.dir==34) {testClear(t,1000,RT_HW_OLED_FILL_OFF); 		if(!t.ok){return;} t.ok=0; t.dir=30;}	//--Очистка экрана;	
//-------------------------------------------------------------------------------------------------
	if(t.dir==40) {d.circle (0,60,32,15,2); t.run=1; t.sizeDelay=250; t.pointDelay=41; 	t.dir=200;	return;} 	//--Окружность;
	if(t.dir==41) {d.circle (0,60,32,30,2); t.run=1; t.sizeDelay=250; t.pointDelay=42; 	t.dir=200;	return;} 	//--Окружность;	
	if(t.dir==42) {d.circle (0,60,32,15,1); t.run=1; t.sizeDelay=250; t.pointDelay=50;	t.dir=200;	return;} 	//--Круг;		
//-------------------------------------------------------------------------------------------------
	if(t.dir==50) {t.custom=(2<<4) | 0; testScanCircle(t, 60, 3, 100);	if(!t.ok){return;} t.ok=0; t.dir++;} 	//--1)Классика: одиночное кольцо наружу (шаг радиуса 2 пикселя);
	if(t.dir==51) {t.custom=(3<<4) | 1; testScanCircle(t, 60, 3, 100);	if(!t.ok){return;} t.ok=0; t.dir++;} 	//--2)Накапливающиеся кольца (шаг 3 пикселя);
	if(t.dir==52) {t.custom=(6<<4) | 2; testScanCircle(t, 60, 3, 100);	if(!t.ok){return;} t.ok=0; t.dir++;} 	//--3)Радар (шаг 6°);
	if(t.dir==53) {t.custom=(2<<4) | 3; testScanCircle(t, 60, 3, 100);	if(!t.ok){return;} t.ok=0; t.dir=60;} 	//--4)Пульсация (шаг 2 пикселя);
//--------------------------------------------------------------------------------------------------
	if(t.dir==60) {t.custom=(2<<4) | 3; testScanChess (t,200, 3, 300);	if(!t.ok){return;} t.ok=0; t.dir=70;} 	//--Шахматка период=200мс, 2 цикла (от 1x1 до 8x8 и обратно);
//-------------------------------------------------------------------------------------------------
	if(t.dir==70) {testLinesH    (t, 500);	 							if(!t.ok){return;} t.ok=0; t.dir++;}
	if(t.dir==71) {testLinesV    (t, 500); 								if(!t.ok){return;} t.ok=0; t.dir++;}
	if(t.dir==72) {testLinesGrid (t, 500); 								if(!t.ok){return;} t.ok=0; t.dir=90;}	
//-------------------------------------------------------------------------------------------------
	if(t.dir==80) {testRunBounce (t, 500, 5000, 500, 40, 20); 			if(!t.ok){return;} t.ok=0; t.dir=90;}	//-period, timeTask, timeStep, wBox, hBox		
//-------------------------------------------------------------------------------------------------
	if(t.dir==90) {testIconBounce(t, 500, 2000, 10);	if(!t.ok){return;} t.ok=0; t.dir=100;}
//-------------------------------------------------------------------------------------------------
	if(t.dir==100) {cns.outTest(String("d.drawString(0,10, 5,Привет FLProg+EIS"));
		d.drawString(0,10, 5,"Привет FLProg+EIS", 1,RT_HW_OLED_TEXT_NORMAL, RT_HW_OLED_FILL_NO, RT_HW_OLED_FILL_FG); 
						t.run=1; t.sizeDelay=500; t.pointDelay=101; 	t.dir=200;	return;} 	
	if(t.dir==101) {cns.outTest(String("d.drawString(0,10, 20,NORMAL x2"));
		d.drawString(0,10,20,"NORMAL x2",2,RT_HW_OLED_TEXT_NORMAL, RT_HW_OLED_FILL_NO, RT_HW_OLED_FILL_FG);
						t.run=1; t.sizeDelay=500; t.pointDelay=102; 	t.dir=200;	return;} 	
	if(t.dir==102) {cns.outTest(String("d.drawString(0,10, 40, BOLD"));  
		d.drawString(0,10,40,"BOLD", 2,RT_HW_OLED_TEXT_BOLD, RT_HW_OLED_FILL_NO, RT_HW_OLED_FILL_FG);
						t.run=1; t.sizeDelay=500; t.pointDelay=103; 	t.dir=200;	return;} 								
	if(t.dir==103) {cns.outTest(String("d.drawString(0,130, 40, ITALIC")); 
		d.drawString(0,130,40,"ITALIC",2,RT_HW_OLED_TEXT_ITALIC, RT_HW_OLED_FILL_NO, RT_HW_OLED_FILL_FG); 
						t.run=1; t.sizeDelay=2000; t.pointDelay=10; t.dir=200;	return;} 							
	if(t.dir==104) {cns.outTest(String("d.circle (0,60,32,15,1)"));
		d.circle (0,60,32,15,1);  t.run=1; t.sizeDelay=500; t.pointDelay=100;	t.dir=200;	return;} 	//--Круг;			
//-------------------------------------------------------------------------------------------------
	if(t.dir==190){									 t.sizeDelay=1000; t.pointDelay=10; t.dir=200;	return;}	//--Переход на повтор;	
};
//=================================================================================================
void RT_HW_OLED::testDeviceBuffer(RT_HW_OLED_TEST &t, uint8_t EN){
	if (!checkDev(t.num)){return;} auto& base=RT_HW_Base; auto& d=*dev[t.num];(void)base; (void)d;		
//-------------------------------------------------------------------------------------------------	
	 testDevice(t, EN);   
	 d.sendBuffer(0,0,t.run); //----Отправляем буфер в дисплей	 
};
//=================================================================================================
void RT_HW_OLED::testDevicePacket(RT_HW_OLED_TEST &t, uint8_t EN){
	if (!checkDev(t.num)){return;} auto& base=RT_HW_Base; auto& d=*dev[t.num];(void)base; (void)d;		
//-------------------------------------------------------------------------------------------------	
	 testDevice(t, EN);   
	 d.sendPacket(0,0,t.run); //----Отправляем буфер в дисплей	 
};

//=================================================================================================
// 6.xx Тест: блуждающая иконка (32x32)
//=================================================================================================
void RT_HW_OLED::testIconBounce(RT_HW_OLED_TEST &t, uint16_t period, uint16_t timeTask, uint16_t timeStep){
    if(!checkDev(t.num)){return;}
    auto& base=RT_HW_Base; auto& d=*dev[t.num]; (void)base; (void)d;

    static int16_t x=0,y=0,vx=1,vy=1;
    const int16_t w=32,h=32;

    if(t.step==200){if(!base.timeDelay(t.startDelay,t.workDelay,t.sizeDelay)){return;} t.step=t.pointDelay;}
    if(t.step==0)  {t.ok=1; t.timeBegin=millis(); t.run=0; t.ok=0; t.step=10;  return;}
    if(t.step==10){
        d.clear(0,RT_HW_OLED_FILL_BK); // очистить экран в цвете bkColor
        d.icon     (0,x,y,w,h,RT_HW_OLED_TEST_icon1_32x32,RT_HW_OLED_FILL_ON); // выводим иконку
        //d.iconInvert(0,x,y,w,h,RT_HW_OLED_TEST_icon1_32x32);
       //d.iconColor(0,x,y,w,h,RT_HW_OLED_TEST_icon1_32x32,RT_HW_OLED_FILL_BLACK );	   
        t.run=1;
        // обновляем позицию
        x+=vx; y+=vy;
        if(x<0 || x+w>=d.width){vx=-vx;}
        if(y<0 || y+h>=d.height){vy=-vy;}
        if(base.getIsTimerMs(t.timeBegin,timeTask)){t.step=20; return;}
        t.sizeDelay=timeStep; t.pointDelay=10; t.step=200; return;
    }
    if(t.step==20){d.clear(0,RT_HW_OLED_FILL_OFF); t.run=1; t.sizeDelay=period; t.pointDelay=30; t.step=200; return;}
    if(t.step==30){t.ok=1; t.step=0; return;}
}
//=================================================================================================
// 						7.1 Базовые: CLEAR, BLINK, SCAN_CHESS
//=================================================================================================
void  RT_HW_OLED::testIconBounceSend(RT_HW_OLED_TEST &t, uint16_t period, uint16_t timeTask, uint16_t timeStep){
	if (!checkDev(t.num)){return;} auto& base=RT_HW_Base; auto& d=*dev[t.num];(void)base; (void)d;		
//-------------------------------------------------------------------------------------------------
	testIconBounce(t, period, timeTask, timeStep);
//  d.sendPacket(0,0,t.run); 			//----Отправляем буфер в дисплей 
    d.sendBuffer (0,0,t.run); 			//----Отправляем буфер в дисплей 	
};	


//=================================================================================================
// 190.x demoText(): статический заголовок + динамика Speed/Timt/Nn + управление стилем кнопкой
// Управление (t.selectButton): 0 — нет; 1 — следующий стиль; 2 — смена выравнивания
//2) Подсказки по интеграции
//Поля 1 и 2 я «занимаю» под динамику. Если у тебя другой менеджмент — замени блоки с getFieldPointer(1/2) на свои allocField....
//
//Формат/выравнивание читаются из поля (единый подход): f->format и f->align.
//Стиль перебирается по кнопке: TXT_FMT_NONE → BOLD → ITALIC → UNDER → STRIKE → BOLD+ITALIC → BOLD+UNDER → ….
//Выравнивание перебирается: L → C → R.
//Обновление раз в 200 мс (см. t.sizeDelay), поменяй на вкус.
//=================================================================================================
/*
void RT_HW_OLED::testDemoText(RT_HW_OLED_TEST &t){
	if(!checkDev(t.num)){return;}
	auto& d=*dev[t.num]; auto& base=RT_HW_Base;

	// локальные пресеты стиля (перебираем по кнопке=1)
	static const uint16_t kStyles[]={TXT_FMT_NONE,TXT_FMT_BOLD,TXT_FMT_ITALIC,TXT_FMT_UNDER,TXT_FMT_STRIKE,TXT_FMT_BOLD|TXT_FMT_ITALIC,TXT_FMT_BOLD|TXT_FMT_UNDER};
	static const uint8_t  kNS=sizeof(kStyles)/sizeof(kStyles[0]);

	// пресеты выравнивания (перебираем по кнопке=2)
	static const char kAligns[]={'L','C','R'};
	static const uint8_t kNA=sizeof(kAligns)/sizeof(kAligns[0]);

	// step: 0=init, 10=loop
	if(t.step==0){
		d.clear(0,0);
		// поле 0 — весь экран уже есть; поле 1 — строка динамики, поле 2 — подпись
		// если у тебя уже есть менеджер полей — поменяй на свои alloc-функции
		// Здесь — компактная ручная настройка
		{auto* f=d.getFieldPointer(1); if(f){*f={}; f->x=0; f->y=18; f->w=d.width; f->h=12; f->scale=1; f->align='L'; f->format=TXT_FMT_BOLD;}}
		{auto* f=d.getFieldPointer(2); if(f){*f={}; f->x=0; f->y=30; f->w=d.width; f->h=12; f->scale=1; f->align='L'; f->format=TXT_FMT_NONE;}}
		// статический заголовок
		print(t.num,"Привет FLProg+EIS",1);
		printXY(t.num,0,10,"Привет EIS++",1);
		// стартовые параметры
		t.a=0; t.b=0; t.p1=0; t.p2=0; t.cntQnt=0;   //--p1=idx стиля; p2=idx выравнивания
		t.workDelay=0; t.sizeDelay=200; t.pointDelay=10; t.startDelay=base.shed.ms; // период обновления динамики=200мс
		t.step=10; t.run=1; return;
	}

	// обновление раз в t.sizeDelay, плюс обработка кнопки
	if(t.step==200){if(!base.timeDelay(t.startDelay,t.workDelay,t.sizeDelay)){return;} t.step=t.pointDelay;}

	if(t.step==10){
		// обработка кнопки: 1 — стиль; 2 — выравнивание
		if(t.selectButton==1){ if(++t.p1>=kNS){t.p1=0;} auto* f=d.getFieldPointer(1); if(f){f->format=kStyles[t.p1];} t.run=1; }
		if(t.selectButton==2){ if(++t.p2>=kNA){t.p2=0;} auto* f=d.getFieldPointer(1); if(f){f->align=kAligns[t.p2];} auto* f2=d.getFieldPointer(2); if(f2){f2->align=kAligns[t.p2];} t.run=1; }

		// динамика
		char buf[64];
		uint32_t spd=RT_HW_Base.getShedSpeed();
		uint32_t tim=RT_HW_Base.getShedMotoSec();
		uint8_t  N  =RT_HW_oled.getNumDev(d.num);
		uint8_t  n  =RT_HW_oled.getNumDev(d.num);

		snprintf(buf,sizeof(buf),"Speed=%lu  Timt=%lu",(unsigned long)spd,(unsigned long)tim);
		printField(t.num,1,buf,1);

		snprintf(buf,sizeof(buf),"N=%u  n=%u",(unsigned)N,(unsigned)n);
		printField(t.num,2,buf,1);

		// помечаем поля на отправку и планируем следующий тик
		d.setFieldRun(0,1); d.setFieldRun(1,1); d.setFieldRun(2,1);
		t.run=1; t.sizeDelay=200; t.pointDelay=10; t.step=200; return;
	}
}
*/