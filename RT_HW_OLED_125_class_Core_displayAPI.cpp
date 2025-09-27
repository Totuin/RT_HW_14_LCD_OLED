#include "RT_HW_OLED.h"
#include "RT_HW_CONSOLE.h"

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

//=================================================================================================
//                                       Очистка прямоугольника
//=================================================================================================
void RT_HW_OLED::clearRect(uint8_t num, int16_t x, int16_t y, int16_t w, int16_t h, uint8_t color){
	if(!checkDev(num))	{return;}
	for(int16_t i = x; i < x + w; i++){
		for(int16_t j = y; j < y + h; j++){
			dot(num, i, j, color);
		}
	}
};

//=================================================================================================
//                              Вывод текста в прямоугольник с выравниванием
//=================================================================================================
void RT_HW_OLED::drawTextInRect(uint8_t num, int16_t x, int16_t y, int16_t w, int16_t h,
		const char* str, uint8_t scale, char hAlign, char vAlign, uint8_t color, uint8_t format){
	(void)color; (void)format;
	if(!checkDev(num)||!str)	{return;}
	int16_t textWidth = getTextWidth(num, str, scale);	//--Определи позже
	int16_t textHeight = 8 * scale;				//--Пока базово, уточни при необходимости

	int16_t dx; (void)dx;  dx = x;
	if(hAlign=='C')		{dx = x + (w - textWidth) / 2;}
	else if(hAlign=='R'){dx = x + (w - textWidth);}

	int16_t dy; (void)dy; dy = y;
	if(vAlign=='M')		{dy = y + (h - textHeight) / 2;}
	else if(vAlign=='B'){dy = y + (h - textHeight);}

	//drawStr(num, dx, dy, str, scale, color, format);
};

//=================================================================================================
//                                      Рисование рамки
//=================================================================================================
void RT_HW_OLED::drawFrame(uint8_t num, int16_t x, int16_t y, int16_t w, int16_t h,
		uint8_t color, uint8_t frameFmt){

	if(!checkDev(num))	{return;}
	if(frameFmt==RT_HW_OLED_FRAME_NONE) {return;}

	for(int16_t i = x; i < x + w; i++){
		dot(num, i, y, color);				//--Верх
		dot(num, i, y + h - 1, color);		//--Низ
	}
	for(int16_t j = y; j < y + h; j++){
		dot(num, x, j, color);				//--Лево
		dot(num, x + w - 1, j, color);		//--Право
	}
};

//=================================================================================================
//                             Заполнение прямоугольника цветом
//=================================================================================================
void RT_HW_OLED::fillRect(uint8_t num, int16_t x, int16_t y, int16_t w, int16_t h, uint8_t color){
	clearRect(num, x, y, w, h, color);	//--Пока переиспользуем
};

//=================================================================================================
//                                     Вывод иконки (bitmap)
//=================================================================================================
/*
void RT_HW_OLED::drawIcon(uint8_t num, int16_t x, int16_t y, uint16_t iconIndex,
		uint8_t fg, uint8_t bg){
(void)x; (void)y; (void)iconIndex; (void)fg; (void)bg;
	if(!checkDev(num))	{return;}
	//-- Предполагаем, что у тебя заранее определена таблица иконок или массив с иконками:
//	const uint8_t* icon = getIconByIndex(iconIndex); //-- Определи где-нибудь заранее
//	if(icon){ drawBitmap(num, x, y, icon, fg, bg); }
};
*/

/*
//=================================================================================================
//                                  Отправка буфера пакетно
//=================================================================================================
void RT_HW_OLED::sendPacket(uint8_t num, uint16_t pos, uint16_t size){
	(void)pos; (void)size;
	if(!checkDev(num))	{return;}

	switch(dev[num]->typeDev){
		case RT_HW_OLED_TYPE_DEV_SSD1306:
		case RT_HW_OLED_TYPE_DEV_SSD1309:
		case RT_HW_OLED_TYPE_DEV_SH1106:{
//			sendPacket_SSD1306(num, pos, size);	//--Ты их уже реализовываешь
			break;
		}
		case RT_HW_OLED_TYPE_DEV_SSD1322:{
//			sendPacket_SSD1322(num, pos, size);
			break;
		}
		//-- Можно добавить другие дисплеи здесь
		default: break;
	}
};
*/