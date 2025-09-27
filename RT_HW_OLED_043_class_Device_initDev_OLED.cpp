#include "RT_HW_OLED.h"
//#include "RT_HW_CONSOLE.h"
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//								7.Инициализация устройств 
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//=================================================================================================
//								7.1.Инициализация устройств (универсальная функция)
//=================================================================================================
void RT_HW_OLED_Device::init_DEV(){	
  auto& cns  = RT_HW_console;  (void)cns; 
	if(stepInit==0){codeErr=0; err=0; action=1; stepInit=10;}
//-------------------------------------------------------------------------------------------------
	if(stepInit==10){
		uint8_t ok=0;
		if(typeDev==RT_HW_OLED_TYPE_DEV_SSD1306){ok=1; if(!init_SSD1306()) 	return;}
		if(typeDev==RT_HW_OLED_TYPE_DEV_SSD1309){ok=1; if(!init_SSD1309()) 	return;}			
		if(typeDev==RT_HW_OLED_TYPE_DEV_SSD1312){ok=1; if(!init_SSD1312()) 	return;}
		if(typeDev==RT_HW_OLED_TYPE_DEV_SSD1315){ok=1; if(!init_SSD1315()) 	return;}			
		if(typeDev==RT_HW_OLED_TYPE_DEV_SSD1322){ok=1; if(!init_SSD1322()) 	return;}	
		if(typeDev==RT_HW_OLED_TYPE_DEV_SH1106) {ok=1; if(!init_SH1106 ()) 	return;}
		if(typeDev==RT_HW_OLED_TYPE_DEV_CH1107) {ok=1; if(!init_CH1107 ()) 	return;}			
		if(typeDev==RT_HW_OLED_TYPE_DEV_CH1115) {ok=1; if(!init_CH1115 ()) 	return;}
		if(typeDev==RT_HW_OLED_TYPE_DEV_ST7565) {ok=1; if(!init_ST7565 ()) 	return;}			
		if(typeDev==RT_HW_OLED_TYPE_DEV_ST7567S){ok=1; if(!init_ST7567S())	return;}	
		if(!ok)					{codeErr=10; stepInit=0; err=1; action=0; 	return;}	//--Выход по ошибке если устройство не идент.;
		if(codeErr)				{			 stepInit=0; err=1; action=0; 	return;}	//--Выход по ошибке при ошибки транзакции(i2c);
									 custom=1;			 err=0; action=0; 	return;		//--Успешное завершение;		
	}
//-------------------------------------------------------------------------------------------------	
};
//=================================================================================================
//									7.2.SSD1306 (i2c,SPI)
//=================================================================================================
uint8_t RT_HW_OLED_Device::init_SSD1306(){
  auto& base = RT_HW_Base;    (void)base; 
  auto& cns  = RT_HW_console; (void)cns; 
//-------------------------------------------------------------------------------------------------
	if(stepInitDev==0){		
		if(wrCmd1(0xAE))						{return 1;}	//--Display OFF;
		if(wrCmd2(0xD5,0x80))					{return 1;}	//--Clock divide;
		if(wrCmd2(0xD3,offSetY&0x7F))			{return 1;}	//--Display offsetY;		
		if(wrCmd1(0x40 | startLine))			{return 1;}	//--Start line;
		if(wrCmd2(0x8D,0x14))					{return 1;}	//--Charge Pump ON (internal);	
		if(wrCmd2(0x20,0x00))					{return 1;}	//--Memory Mode: Horizontal	(00-горизонтальная; 01-вертикальная; 02-постраничная);			
		stepInitDev = 10;	  	if(checkI2C())	{return 0;}	//--Переход на следующий этап,для i2c поблоковая инциализация;
	}
//-------------------------------------------------------------------------------------------------
	if(stepInitDev==10){	
		uint8_t mux     = (height <= 32) ? 0x1F : 0x3F;   // 32 строки : 64 строки
		uint8_t compins = (height <= 32) ? 0x02 : 0x12;   // alt conf для 32/64			
		if(wrCmd1(comRemap))					{return 1;}	//--SCOM scan C0/C8;		
		if(wrCmd2(0xA8,mux))					{return 1;}	//--MUX 1/64;		
		if(wrCmd2(0xDA,compins))				{return 1;}	//--Установка аппаратной конфигурации COM-контактов; 
		if(wrCmd2(0x81,contrastRaw1))			{return 1;}	//--Установка контрастности дисплея  в следующем байте;	
		if(wrCmd2(0xD9,0xF1))					{return 1;}	//--Установка периода предварительной зарядки в следующем байте;											
		if(wrCmd1(0xA6))						{return 1;}	//--Установка нормального отображения;			
		if(wrCmd1(0x2E))						{return 1;}	//--Деактивация прокрутки, если она была ранее активна;
		if(wrCmd1(0xAF))						{return 1;}	//--Включение  дисплея;	
		stepInitDev = 0;						 return 1;	//--Успешное завершение;
	}	
//-------------------------------------------------------------------------------------------------
	return 0;
//-------------------------------------------------------------------------------------------------
};

//=================================================================================================
//								 	7.3.SSD1309 (i2c,SPI)
//=================================================================================================
uint8_t RT_HW_OLED_Device::init_SSD1309(){return init_SSD1306();}

//=================================================================================================
//									7.4.SSD1312 (i2c,SPI)
//		Эта серия капризна; стартуй с этого, при артефактах уменьшай Precharge и контраст.
//=================================================================================================
uint8_t RT_HW_OLED_Device::init_SSD1312(){
//-------------------------------------------------------------------------------------------------
	if(stepInitDev==0){
		if(wrCmd1(0xAE))						{return 1;}	//--Display OFF;
		if(wrCmd2(0xD5,0x80))					{return 1;}	//--Clock divide 
		if(wrCmd2(0xA8,0x3F))					{return 1;}	//--MUX 1/64;
		if(wrCmd2(0xD3,0x20+offSetY))			{return 1;}	//--Display offsetY;
		if(wrCmd1(0x40 | (startLine & 0x3F)))	{return 1;}	//--Start line;
		if(wrCmd2(0x8D,0x14))					{return 1;}	//--Charge Pump ON (internal);	
		if(wrCmd2(0x20,0x00))					{return 1;}	//--Memory Mode: Horizontal	(00-горизонтальная; 01-вертикальная; 02-постраничная);
		stepInitDev = 10;	  	if(checkI2C())	{return 0;}	//--Переход на следующий этап,для i2c поблоковая инциализация;	
	}
//-------------------------------------------------------------------------------------------------
	if(stepInitDev==10){	
//		if(wrCmd1(segRemap)))					{return 1;}	//--SEG remap A0/A1;
//		if(wrCmd1(comRemap)))					{return 1;}	//--SCOM scan C0/C8;		
		if(wrCmd1(0xA0))						{return 1;}	//--SEG remap A0/A1;
		if(wrCmd1(0xC8))						{return 1;}	//--SCOM scan C0/C8;
		if(wrCmd2(0xDA,0x32))					{return 1;}	//--Установка аппаратной конфигурации COM-контактов; 
		if(wrCmd2(0x81,contrastRaw1))			{return 1;}	//--Установка контрастности дисплея  в следующем байте;	
		if(wrCmd2(0xD9,0xF1))					{return 1;}	//--Установка периода предварительной зарядки в следующем байте;											
		if(wrCmd2(0xDB,0x40))					{return 1;}	//--VCOM ниже;
		if(wrCmd2(0xDB,0x40))					{return 1;}	//--Помпа;
		if(wrCmd2(0x20,0x00))					{return 1;}	//--Адресация;
//#ifndef PAGE_BASE
//#define PAGE_BASE 6            // логические p=0..3 → физические 6,7,0,1
//#endif
//static const uint8_t PAGES  = 4;            //--32px / 8 = 4 страницы
//  setColumn(0, WIDTH-1); //--окно — ТОЛЬКО видимые 32 px: четыре подряд страницы
//  setPage(PAGE_BASE, PAGE_BASE + (PAGES-1));
//void setColumn(uint8_t x0, uint8_t x1){wrCmd3(0x21, x0, x1);} //--Установка колонки;
//void setPage  (uint8_t p0, uint8_t p1){wrCmd3(0x22, p0, p1);} //--Установка страницы;
		if(wrCmd3(0x21, 0, width))				{return 1;}	 //--Установка колонки;
		if(wrCmd3(0x22, 6, 3))					{return 1;}	  //--Установка страницы;
		if(wrCmd1(0xA4))						{return 1;}	//--??? ;	
		if(wrCmd1(0xA6))						{return 1;}	//--Установка нормального отображения;	
		if(wrCmd1(0xAF))						{return 1;}	//--Включение  дисплея;			
		stepInitDev = 0;						 return 1;	//--Успешное завершение;
	}
//-------------------------------------------------------------------------------------------------
	return 0;
//-------------------------------------------------------------------------------------------------
};
//=================================================================================================
//									7.5.SSD1315 (i2c,SPI)
//=================================================================================================
uint8_t RT_HW_OLED_Device::init_SSD1315(){
//-------------------------------------------------------------------------------------------------
	if(stepInitDev==0){
		if(wrCmd1(0xAE))						{return 1;}	//--Display OFF;
		if(wrCmd2(0xD5,0x80))					{return 1;}	//--Clock divide;
		if(wrCmd2(0xA8,0x3F))					{return 1;}	//--MUX 1/64;
		if(wrCmd2(0xD3,offSetY))				{return 1;}	//--Display offsetY;
		if(wrCmd2(0x8D,0x14))					{return 1;}	//--Charge Pump ON (internal);	
		if(wrCmd1(0x40 | (startLine & 0x3F)))	{return 1;}	//--Start line;
		if(wrCmd2(0x20,0x00))					{return 1;}	//--Memory Mode: Horizontal	(00-горизонтальная; 01-вертикальная; 02-постраничная);	
		stepInitDev = 10;	  	if(checkI2C())	{return 0;}	//--Переход на следующий этап,для i2c поблоковая инциализация;		
	}
//-------------------------------------------------------------------------------------------------
	if(stepInitDev==10){	
		if(wrCmd1(segRemap))					{return 1;}	//--SEG remap A0/A1;
		if(wrCmd1(comRemap))					{return 1;}	//--SCOM scan C0/C8;		
		if(wrCmd2(0xDA,0x12))					{return 1;}	//--Установка аппаратной конфигурации COM-контактов; 
		if(wrCmd2(0x81,contrastRaw1))			{return 1;}	//--Установка контрастности дисплея  в следующем байте;	
		if(wrCmd2(0xD9,0xF1))					{return 1;}	//--Установка периода предварительной зарядки в следующем байте;											
		if(wrCmd2(0xDB,0x40))					{return 1;}	//--VCOM ниже;
		if(wrCmd1(0xA4))						{return 1;}	//--??? ;	
		if(wrCmd1(0xA6))						{return 1;}	//--Установка нормального отображения;	
		if(wrCmd1(0xAF))						{return 1;}	//--Включение  дисплея;			
		stepInitDev = 0;						 return 1;	//--Успешное завершение;
	}
//-------------------------------------------------------------------------------------------------
	return 0;
//-------------------------------------------------------------------------------------------------
};
//=================================================================================================
//									7.6.SSD1322 (SPI)
/*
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
*/  
//=================================================================================================
uint8_t RT_HW_OLED_Device::init_SSD1322(){	
//-------------------------------------------------------------------------------------------------
	if(stepInitDev==0){
		if(wrCmd2    (0xFD,0x12))			{return 1;}		//--Unlock;
		if(wrCmd1    (0xAE))				{return 1;}		//--Display OFF;
		if(wrCmdData1(0xB3,0x91))			{return 1;}		//--Clock; (0xB3,0x91)
		if(wrCmdData1(0xCA,0x3F))			{return 1;}		//--Multiplex 1/64;/
		if(wrCmdData1(0xA2,0x00))			{return 1;}		//--Display offset;
		if(wrCmdData1(0xA1,0x00))			{return 1;}		//--Start line;
		if(wrCmdData1(0xA0,0x14))			{return 1;}		//--Remap (1 byte!);	
		stepInitDev = 10;	  if(checkI2C()){return 0;}		//--Переход на следующий этап,для i2c поблоковая инциализация;		
	}
//-------------------------------------------------------------------------------------------------
	if(stepInitDev==10){	
		if(wrCmdData1(0xB5,0x00))			{return 1;}		//--GPIO;
		if(wrCmdData1(0xAB,0x01))			{return 1;}		//--Regulator;
		if(wrCmdData2(0xB4,0xA0,0xFD))		{return 1;}		//--VSL;		
		if(wrCmdData1(0xC1,0x9F))			{return 1;}		//--Contrast Raw1;
		if(wrCmdData1(0xC7,0x0F))			{return 1;}		//--Master contrast (Raw2);
		if(wrCmd1    (0xB9))				{return 1;}		//--Linear grayscale;		
		if(wrCmd1    (0xA6))				{return 1;}		//--Normal;
		if(wrCmd1    (0xAF))				{return 1;}		//--Display ON;	
		stepInitDev = 0;					 return 1;		//--Успешное завершение;
	}	
//-------------------------------------------------------------------------------------------------
	return 0;
};
//=================================================================================================
//									7.7.SH1106 (i2c,SPI)
//=================================================================================================
uint8_t RT_HW_OLED_Device::init_SH1106(){		
//-------------------------------------------------------------------------------------------------
	if(stepInitDev==0){
		if(wrCmd1(0xAE))						{return 1;}	//--Display OFF;
		if(wrCmd2(0xD5,0x80))					{return 1;}	//--Clock divide;
		if(wrCmd2(0xA8,0x3F))					{return 1;}	//--MUX 1/64;
		if(wrCmd2(0xD3,offSetY))				{return 1;}	//--Display offsetY;	
		if(wrCmd1(0x40 | (startLine & 0x3F)))	{return 1;}	//--Start line = 0
		if(wrCmd2(0xAD,0x8A))					{return 1;}	//--DC-DC ON (типично для SH1106 модулей);
		stepInitDev = 10;	  	if(checkI2C())	{return 0;}	//--Переход на следующий этап,для i2c поблоковая инциализация;		
	}
//-------------------------------------------------------------------------------------------------
	if(stepInitDev==10){	
		if(wrCmd1(segRemap))					{return 1;}	//--SEG remap A0/A1;
		if(wrCmd1(comRemap))					{return 1;}	//--SCOM scan C0/C8;		
		if(wrCmd2(0x81,contrastRaw1))			{return 1;}	//--Установка контрастности дисплея 1;										
		if(wrCmd2(0xDA,0x12))					{return 1;}	//--COM PINS;		
		if(wrCmd2(0xDB,0x35))					{return 1;}	//--VCOM;
		if(wrCmd1(0xA4))						{return 1;}	//--Что это за код???;	
		if(wrCmd1(0xA6))						{return 1;}	//--Установка нормального отображения;
		if(wrCmd1(0xAF))						{return 1;}	//--Включение  дисплея;		
		stepInitDev = 0;						 return 1;	//--Успешное завершение;
	}
//-------------------------------------------------------------------------------------------------
	return 0;
};
//=================================================================================================
//									7.8.CH1107 (i2c,SPI)
//=================================================================================================
uint8_t RT_HW_OLED_Device::init_CH1107(){	
//-------------------------------------------------------------------------------------------------
	if(stepInitDev==0){
		if(wrCmd1(0xAE))						{return 1;}	//--Display OFF;
		if(wrCmd2(0xD5,0x51))					{return 1;}	//--Clock divide (рекомендовано);
		if(wrCmd2(0xA8,0x3F))					{return 1;}	//--MUX 1/64;
		if(wrCmd2(0xD3,offSetY))				{return 1;}	//--Display offsetY;
		if(wrCmd2(0xAD,0x8A))					{return 1;}	//--Booster/Reg ON (типовой для CH1115);
		if(wrCmd1(0x40 | (startLine & 0x3F)))	{return 1;}	//--Start line = 0
		stepInitDev = 10;	  	if(checkI2C())	{return 0;}	//--Переход на следующий этап,для i2c поблоковая инциализация;	
	}
//-------------------------------------------------------------------------------------------------
	if(stepInitDev==10){	
		if(wrCmd1(segRemap))					{return 1;}	//--SEG remap A0/A1;
		if(wrCmd1(comRemap))					{return 1;}	//--SCOM scan C0/C8;		
		if(wrCmd2(0xDA,0x12))					{return 1;}	//--Установка аппаратной конфигурации COM-контактов; 
		if(wrCmd2(0x81,contrastRaw1))			{return 1;}	//--Установка контрастности дисплея 1;										
		if(wrCmd2(0xD9,0x22))					{return 1;}	//--Установка периода предварительной зарядки в следующем байте;
		if(wrCmd2(0xDB,0x34))					{return 1;}	//--VCOM;
		if(wrCmd1(0xA4))						{return 1;}	//--Что это за код???;	
		if(wrCmd1(0xA6))						{return 1;}	//--Установка нормального отображения;	
		if(wrCmd1(0xAF))						{return 1;}	//--Включение  дисплея;			
		stepInitDev = 0;						 return 1;	//--Успешное завершение;
	}
//-------------------------------------------------------------------------------------------------
	return 0;
};
//=================================================================================================
//									7.9.CH1115 (i2c,SPI)
//=================================================================================================		
uint8_t RT_HW_OLED_Device::init_CH1115(){	
//-------------------------------------------------------------------------------------------------
	if(stepInitDev==0){
		if(wrCmd1(0xAE))						{return 1;}	//--Display OFF;
		if(wrCmd2(0xD5,0x80))					{return 1;}	//--Clock divide (рекомендовано);
		if(wrCmd2(0xA8,0x3F))					{return 1;}	//--MUX 1/64;
		if(wrCmd2(0xD3,offSetY))				{return 1;}	//--Display offsetY;
//		if(wrCmd2(0xAD,0x8A))					{return 1;}	//--Booster/Reg ON (типовой для CH1115);
		if(wrCmd1(0x40 | (startLine & 0x3F)))	{return 1;}	//--Start line = 0
//		if(wrCmd1(segRemap))					{return 1;}	//--SEG remap A0/A1;
		if(wrCmd1(0xA0))						{return 1;}	//--SEG remap A0/A1;
		if(wrCmd1(comRemap))					{return 1;}	//--SCOM scan C0/C8;
		stepInitDev = 10;	  	  if(checkI2C()){return 0;}		//--Переход на следующий этап,для i2c поблоковая инциализация;			
	}
//-------------------------------------------------------------------------------------------------
	if(stepInitDev==10){	
//		if(wrCmd2(0x81,contrastRaw1))			{return 1;}	//--Установка контрастности дисплея 1;	
		if(wrCmd2(0x81,0x80))					{return 1;}	//--Установка контрастности дисплея 1;			
//		if(wrCmd2(0xDA,0x12))					{return 1;}	//--Установка аппаратной конфигурации COM-контактов; 
		if(wrCmd1(0xA4))						{return 1;}	//--Что это за код???;										
		if(wrCmd1(0xA6))						{return 1;}	//--Установка нормального отображения;		
		if(wrCmd2(0xD9,0x1F))					{return 1;}	//--Установка периода предварительной зарядки в следующем байте;
		if(wrCmd2(0xDB,0x40))					{return 1;}	//--VCOM;
		if(wrCmd2(0x20,0x02))					{return 1;}	//--Addressing mode: Page;
		if(wrCmd1(0xAF))						{return 1;}	//--Включение  дисплея;			
		stepInitDev = 0;						 return 1;	//--Успешное завершение;
	}
//-------------------------------------------------------------------------------------------------
	return 0;
};
//=================================================================================================
//										7.10.ST7565 (SPI)
//=================================================================================================	
uint8_t RT_HW_OLED_Device::init_ST7565(){	
  auto& cns  = RT_HW_console; (void)cns; 
//-------------------------------------------------------------------------------------------------          .
	if(stepInitDev==0){	
		if(wrCmd1(0xAE))						{return 1;}	//--Display OFF: выключаем отображение на время инициализации;
		if(wrCmd1(0xA2))						{return 1;}	//--LCD Bias = 1/9 (A2) или 1/7 (A3) — выбираем под конкретную панель;
		if(wrCmd1(0xA0))						{return 1;}	//--SEG remap A0/A1;
//		if(wr(segRemap))					{return 1;}	//--SEG remap A0/A1;
		if(wrCmd1(comRemap))					{return 1;}	//--SCOM scan C0/C8;
		if(wrCmd1(0x2F))						{return 1;}	//--Включить внутренние генераторы: Booster/Regulator/Follower (если применимо);
	
		stepInitDev = 10;							 					//--Переход на следующий этап;	
		if(checkI2C()){return 0;}										//--Для i2c поблоковая инциализация;		
	}
//-------------------------------------------------------------------------------------------------
	if(stepInitDev==10){	
//		if(wrCmd1(0x26)))						{return 1;}	//--Резисторы подтягивающие;		
		if(wrCmd1(0x40 | (startLine & 0x3F)))	{return 1;}	//--Start Line		
	//---------------------------------------------------------------------------------------------
		uint16_t gw  = gramWidth; if(gw==0){gw=132;} 			//--Native GRAM width
        uint16_t vis = width;
        int16_t base = (segRemap == 0xA1) ? ((int16_t)gw - (int16_t)vis) : 0;
        int16_t eff  = base + (int16_t)offSetX;
        while(eff < 0)   		  {eff += (int16_t)gw;}
        while(eff >= (int16_t)gw) {eff -= (int16_t)gw;}	
		effOffSetX = eff;	
		offSetY= offSetY & 0x3F;
		startLine=(comRemap==0xC0) ? (uint8_t)((height - offSetY) & 0x3F) : offSetY;		
	//---------------------------------------------------------------------------------------------
		if(wrCmd2(0x81,contrastRaw1))			{return 1;}	//--Set Electronic Volume (контраст/яркость панелей ST7565);		
//		if(wrCmd2(0x81,0x3F))			{return 1;}	//--Set Electronic Volume (контраст/яркость панелей ST7565);
		if(wrCmd1(0xAF))						{return 1;}	//--Display ON: включаем отображение;				
		stepInitDev = 0;									 return 1;	//--Успешное завершение;
	}	
//-------------------------------------------------------------------------------------------------
	return 0;
};	
//=================================================================================================
//                             			7.11.ST7567S (i2c,SPI)
// - Контраст ST7567S = Electronic Volume (0..63). Маппим из [0..255] => [0..63].
// - Рекомендуемые настройки для 128x64: bias=1/9, booster=включен, regulator=вкл, follower=вкл,
//   resistor ratio ~ 0x27, booster level F8h/00h (обычно по даташиту).
// - Адресация страничная (B0..B7), колонки через 0x10/0x00 (MSB/LSB).
//=================================================================================================
uint8_t RT_HW_OLED_Device::init_ST7567S(){		
//-------------------------------------------------------------------------------------------------
 	if(stepInitDev==0){
		if(wrCmd1(0xAE))						{return 1;}	//--Display OFF;
		if(wrCmd1(0xA2))						{return 1;}	//--Bias 1/9 (часто лучше, чем 1/7);
		if(wrCmd1(segRemap))					{return 1;}	//--SEG remap A0/A1;
		if(wrCmd1(comRemap))					{return 1;}	//--SCOM scan C0/C8;
		if(wrCmd1(0xA6))						{return 1;}	//--Установка нормального отображения;
		if(wrCmd1(0xA4))						{return 1;}	//--Что это за код???;	
		stepInitDev = 10;							 					//--Переход на следующий этап;
		if(checkI2C()){return 0;}										//--Для i2c поблоковая инциализация;		
	} 
//-------------------------------------------------------------------------------------------------
	if(stepInitDev==10){	
		if(wrCmd1(0x2F))						{return 1;}	//--Power control: Booster/Reg/Follow ON;
		if(wrCmd1(0x27))						{return 1;}	//--Regulator resistor select (настройка контраста, вариант 0x22..0x27);
		if(wrCmd2(0x81,contrastRaw1))			{return 1;}	//--Установка контрастности дисплея 1;	
		if(wrCmd1(0x40 | (startLine & 0x3F)))	{return 1;}	//--Start line = 0
		if(wrCmd1(0xAF))						{return 1;}	//--Включение  дисплея;	
		stepInitDev = 0;						 return 1;	//--Успешное завершение;		
	}
//-------------------------------------------------------------------------------------------------
	return 0;
};
//=================================================================================================
