#include "RT_HW_OLED.h"
#include "RT_HW_CONSOLE.h"
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//								1.Вывод текста
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//=================================================================================================
//								1.1.Возвращает указатель char на строку
//=================================================================================================
const char* RT_HW_OLED_Device::strToChar(String str){return str.c_str();};
//=================================================================================================
//								1.2.Конвертирование UTF-8 в код символа из таблицы
//=================================================================================================
uint8_t RT_HW_OLED_Device::utf8toCP1251(uint8_t c1, uint8_t c2){
    if(c1==0xD0 && c2>=0x90 && c2<=0xBF){ return c2-0x90+0xC0; } // А..п
    if(c1==0xD1 && c2>=0x80 && c2<=0x8F){ return c2-0x80+0xF0; } // р..я
    return '?'; 												 // неизвестный;
};
//=================================================================================================
// 							1.3.Получение указателя на глиф (5x8) из RT_HW_OLED_charMap
// 							Поддерживает ASCII и кириллицу (если включена d->cyrillic)
//=================================================================================================
const uint8_t* RT_HW_OLED_Device::getGlyph(char ch){
    if(!charMap){return nullptr;}
//-------------------------------------------------------------------------------------------------
    if(modeCharMap==0) {																				//--Стандартная таблица 5x7 + кириллица;
		if((uint8_t)ch >= 32 && (uint8_t)ch <= 126)	{return charMap[(uint8_t)ch - 32];}    	//--ASCII 32..126;
		if(cyrillic && (uint8_t)ch >= 0xC0)			{return charMap[(uint8_t)ch - 0xC0+95];}	//--Кириллица (в старом коде: 0xC0..0xFF → индекс +95);
		return charMap['?' - 32];
	}
//-------------------------------------------------------------------------------------------------
    if(modeCharMap==1) {return charMap['?' - 32];} 																				//--Другие таблицы: ASCII-only, расширенные, графические и т.п.
//-------------------------------------------------------------------------------------------------
    return charMap['?' - 32];  										//--fallback: «?»;
};
//=====================================================================================
// Таблицы шрифтов (пример: 5x7)
//=====================================================================================
// extern const uint8_t* fontLatin[128];    // см. RT_HW_OLED_212_charMap.hpp
// extern const uint8_t* fontCyrillic[64];  // см. RT_HW_OLED_212_charMap.hpp

//=====================================================================================
// Вернуть глиф по символу
//=====================================================================================
/*
const uint8_t* RT_HW_OLED_Device::getGlyph(char ch){
    uint8_t uc=(uint8_t)ch;
    if(cyrillic && uc>=0xC0 && uc<=0xFF){return fontCyrillic[uc-0xC0];}
    if(uc<128){return fontLatin[uc];}
    return nullptr;
}
*/
//=================================================================================================
// 										Символ (универсальный стиль как у фигур)
//=================================================================================================
void RT_HW_OLED_Device::drawChar(uint8_t id, int16_t x,int16_t y, char ch, uint8_t scale, uint8_t style, uint8_t fillFigure, uint8_t fillBorders){
    if(!bitMap){return;}
    if(scale==0){scale=1;}
//-------------------------------------------------------------------------------------------------
    const uint8_t *glyph = getGlyph(ch);  //-- таблица шрифта (реализуешь сам)
    if(!glyph){return;}
 // --- перебор пикселей глифа ---
    for(uint8_t col=0; col<5; col++){           // 5 столбцов
        uint8_t bits=pgm_read_byte(glyph+col);
        for(uint8_t row=0; row<7; row++){       // 7 строк
            bool pixel=bits & (1<<row); int16_t dx=x+col*scale; int16_t dy=y+row*scale;            
			if(style & RT_HW_OLED_TEXT_ITALIC){dx += (7-row)/2;}	//--ITALIC: смещение по X //if(style & RT_HW_OLED_TEXT_ITALIC){dx+=row/2;}			
				for(uint8_t sx=0;sx<scale;sx++){
					for(uint8_t sy=0;sy<scale;sy++){
						if(fillFigure==RT_HW_OLED_FILL_NO && !pixel){continue;} // фон отключён
						uint32_t color = pixel ? pickColor(fillFigure) : pickColor(fillBorders);	dot(id, dx+sx, dy+sy, color);
					if((style & RT_HW_OLED_TEXT_BOLD) && pixel){dot(id, dx+sx+1, dy+sy, color);}} //--BOLD → дублируем по X	
	}}}
};
//=================================================================================================
// Строка
//=================================================================================================
void RT_HW_OLED_Device::drawString(uint8_t id,int16_t x,int16_t y, const char *txt,uint8_t scale,uint8_t style,uint8_t fillFigure,uint8_t fillBorders){
    int16_t cx=x;
    while(*txt){
        uint8_t c1=(uint8_t)*txt++;
        if(c1<0x80)	{drawChar(id,cx,y,(char)c1,scale,style,fillFigure,fillBorders);}	//--ASCII;
        else		{uint8_t c2=(uint8_t)*txt++;	uint8_t idx=utf8toCP1251(c1,c2); drawChar(id,cx,y,(char)idx,scale,style,fillFigure,fillBorders);}
        cx+=(6*scale);
    }
};
//=================================================================================================
