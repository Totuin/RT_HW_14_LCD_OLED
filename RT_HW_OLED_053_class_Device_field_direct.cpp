#include "RT_HW_OLED.h"
#include "RT_HW_CONSOLE.h"
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
// 										20.Управление				
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//=================================================================================================
//										20.1.Получение флага run
//=================================================================================================
uint8_t RT_HW_OLED_Device::getFieldRun(uint8_t id){
	if(checkField(id)){return fields[id].run;}  return 0;}; 
//=================================================================================================
//										20.2.Установка флага run
//=================================================================================================
void    RT_HW_OLED_Device::setFieldRun(uint8_t id, uint8_t run){
	if(checkField(id)){fields[id].run=run;}
};
//=================================================================================================
//										20.3.Сброс флага run
//=================================================================================================
void    RT_HW_OLED_Device::rstFieldRun(uint8_t id){
	if(checkField(id)){fields[id].run=0;}
};
//=================================================================================================
//										20.4.++++++++++++ ????
//=================================================================================================
void RT_HW_OLED_Device::invalidateField(uint8_t id){
    if(!checkField(id)) return;
    fields[id].run  = 1;
    fields[id].step = 0;      // сброс внутреннего шага на отрисовку/подготовку
};

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
// 										21.Обновление и запуск полей				
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//=================================================================================================
// 										21.1.База: клип прямоугольника к экрану и перевод в страницы
//=================================================================================================
RT_HW_OLED_PageSpan RT_HW_OLED_Device::rectToPageSpan(int16_t W, int16_t H, int16_t x, int16_t y, int16_t w, int16_t h){
    RT_HW_OLED_PageSpan s{};
    s.empty = true;
    if (w <= 0 || h <= 0) {return s;}

    int16_t rx0 = x;
    int16_t ry0 = y;
    int16_t rx1 = x + w - 1;
    int16_t ry1 = y + h - 1;

    // клип к экрану
    if (rx0 < 0)      {rx0 = 0;}
    if (ry0 < 0)      {ry0 = 0;}
    if (rx1 >= W)     {rx1 = W - 1;}
    if (ry1 >= H)     {ry1 = H - 1;}

    if ((rx0 > rx1 || ry0 > ry1)) {return s;}  // пусто

    s.x0 = (uint16_t)rx0;
    s.x1 = (uint16_t)rx1;
    s.p0 = (uint8_t)(ry0 >> 3);
    s.p1 = (uint8_t)(ry1 >> 3);
    s.empty = false;
    return s;
};
//=================================================================================================
// 										21.2. Удобная обёртка: по полю
//=================================================================================================
RT_HW_OLED_PageSpan RT_HW_OLED_Device::fieldToPageSpan(uint8_t id) const {
    RT_HW_OLED_PageSpan s{};
    s.empty = true;
    if (!checkField(id)) return s;
    const auto& f = fields[id];
    if (!f.custom || f.w == 0 || f.h == 0) return s;
    return rectToPageSpan(width, height, f.x, f.y, f.w, f.h);
};

//=================================================================================================
// 										21.3.Запуск обновления поля  
//	Любая функция, которая изменила содержимое в буфере заданного поля, в конце просто вызывает:
//     fields[id].run = 1; fields[id].step = 0; // или обёртку invalidateField(id);
//  и update() довезёт всё постранично.
//=================================================================================================
void RT_HW_OLED_Device::update(){
    auto& oled = RT_HW_oled;
    if(sendStep != 0) {return;}    	//--Если сейчас идёт передача пакета — дожидаемся завершения;
//-------------------------------------------------------------------------------------------------
// 					21.3.1.Если есть активное поле в процессе — продолжить следующую страницу
//-------------------------------------------------------------------------------------------------	
    if(updActive){
// условие завершения зависит от режима
        if(!updUseRows){if(updPage > updP1){fields[updFieldId].run = 0; fields[updFieldId].step = 0; updActive = 0; return;}}
		else           {if(updRow  > updY1){fields[updFieldId].run = 0; fields[updFieldId].step = 0; updActive = 0; return;}}		
		//-------------------- Если поле договорено — сбросить флаги и выйти ----------------------
        //if(updPage > updP1){
		//	fields[updFieldId].run  = 0; fields[updFieldId].step = 0;
        //   updActive = 0; return;
        //}
        //-------------------- Отправляем следующую страницу (одну «полосу» по ширине прямоугольника)
		//auto unitKind = pickUpdateUnit();                // Page или Row
		//uint16_t unit = (unitKind==UpdateUnit::Page) ? updPage : updRow;		
		
		uint16_t unit = (!updUseRows) ? (uint16_t)updPage : (uint16_t)updRow;
		
		uint32_t start; uint16_t len;
	    calcStartLen(updX0, updX1, unit, start, len); 		
		//calcStartLen(updX0, updX1, updPage, start, len);   	
		//uint16_t start = (uint16_t) (updX0 + (uint16_t)updPage * width);
        //uint16_t len   = (uint16_t) (updX1 - updX0 + 1);
        uint8_t  run   = 1;
        oled.sendPacket(num, start, len, run);        		//--Шина сама порубит на sizePacket и т.д.;
		//------------------------------------------------------------------------------------------
		//--Если отправка не стартовала (sendStep остался 0) — не двигаем указатель.
		//  Следующий вызов update() попробует ещё раз.
		//------------------------------------------------------------------------------------------
		if(sendStep == 0) {return;}		
		//------------------------------------------------------------------------------------------
        if(!updUseRows) { updPage++; } else { updRow++; }	//--Переходим к следующей единице;			
		//--- Если не стартанули (например, ошибка) — просто выйдем; попробуем в следующий тик ----      
		//if(sendStep == 0){return;}
        //---- В следующий тик, когда sendStep снова станет 0 — пойдём на следующую страницу ------
        //updPage++;
        return;
    }
//-------------------------------------------------------------------------------------------------
// 						21.3.2.Поиск следующего «грязного» поля
//-------------------------------------------------------------------------------------------------	
    for(uint8_t id = 0; id < sztField; ++id){
        auto& f = fields[id];
        if(!f.custom || !f.run) continue;     
        
		auto span = fieldToPageSpan(id);
        if(span.empty){ f.run = 0; continue; } // за экраном — сбросить флаг и дальше
       //------------------ Сохраняем контекст ---------------------------------------------------
        updActive  = 1;
        updFieldId = id;
        updX0 = span.x0; updX1 = span.x1;
        updP0 = span.p0; updP1 = span.p1;
        updPage = updP0;
        // выбираем режим сканирования (Page или Row)
        auto unitKind = pickUpdateUnit();
        updUseRows = (unitKind == UpdateUnit::Row);

        if(!updUseRows){updPage = updP0;}		//--Постранично;
		else{									//--Построчно: нужно знать y0..y1 (в пикселях)
            int16_t y0 = f.y;
            int16_t y1 = f.y + (int16_t)f.h - 1;
            if(y0 < 0) y0 = 0;
            if(y1 >= (int16_t)height) y1 = (int16_t)height - 1;
            if(y0 > y1){ f.run = 0; updActive = 0; continue; }

            updY0 = (uint16_t)y0;
            updY1 = (uint16_t)y1;
            updRow = updY0;
        }
        // на этом тике не шлём — следующий вызов зайдёт в ветку updActive
        return;
    }
};

//=================================================================================================
// 								21.4.Выбор единицы сканирования под текущий формат буфера/цветности
//=================================================================================================
RT_HW_OLED_Device::UpdateUnit RT_HW_OLED_Device::pickUpdateUnit() const {
    // Моно в страничной/вертикальной упаковке: сканируем по СТРАНИЦАМ (y>>3)
    if((typeBpp==RT_HW_OLED_TYPE_BPP_MONO)&&(typeAddr==RT_HW_OLED_TYPE_ADDR_P)) {return UpdateUnit::Page;}
    // Всё остальное (GRAY4, RGB565/888 и т.п.) — сканируем по СТРОКАМ (y)
    return UpdateUnit::Row;
}
//=================================================================================================
// 								21.5.Универсальный расчёт start/len для очередной «полосы» (страницы/строки)
// x0..x1 — горизонтальные границы в пикселях
// unit   — номер страницы (для MONO Page/Vertical) или номер строки (для GRAY/RGB)
//=================================================================================================
void RT_HW_OLED_Device::calcStartLen(uint16_t x0, uint16_t x1, uint16_t unit, uint32_t &start, uint16_t &len) const{
	(void)unit; (void)start; (void)len;
    if (x1 < x0) { start = 0; len = 0; return; } 		// Защита от «пустых» диапазонов
    if((typeBpp==RT_HW_OLED_TYPE_BPP_MONO)&&(typeAddr == RT_HW_OLED_TYPE_ADDR_P))
    {
        // Страничная упаковка (SSD1306/1309/CH1115/ST7565...):
        // байт — колонка по X, 8 пикселей по Y; линейный индекс page-major
        // Cканируем по СТРАНИЦАМ: unit = page = (y>>3)
        start = (uint32_t)x0 + (uint32_t)unit * (uint32_t)width;
        len   = (uint16_t)(x1 - x0 + 1);
        return;
    }

    if (typeBpp == RT_HW_OLED_TYPE_BPP_GRAY) {
        // SSD1322 (4 бита на пиксель): 2 пикселя в байте по X, сканируем по СТРОКАМ
        // Байт строки: ((y*width) + x) >> 1
        uint32_t strideBytes = ((uint32_t)width) >> 1;       // width / 2 байт на строку
        uint32_t xB0 = ((uint32_t)x0) >> 1;                  // левый байт
        uint32_t xB1 = ((uint32_t)x1) >> 1;                  // правый байт
        start = unit * strideBytes + xB0;
        len   = (uint16_t)(xB1 - xB0 + 1);                   // целые байты (края накрываем по полубайтам)
        return;
    }

    if (typeBpp == RT_HW_OLED_TYPE_BPP_RGB565) {
        // TFT 16-бит (2 байта на пиксель), сканируем по СТРОКАМ
        uint32_t strideBytes = (uint32_t)width * 2u;
        start = unit * strideBytes + (uint32_t)x0 * 2u;
        len   = (uint16_t)((x1 - x0 + 1) * 2u);
        return;
    }

    if (typeBpp == RT_HW_OLED_TYPE_BPP_RGB888) {
        // TFT 24-бит (3 байта на пиксель), сканируем по СТРОКАМ
        uint32_t strideBytes = (uint32_t)width * 3u;
        start = unit * strideBytes + (uint32_t)x0 * 3u;
        len   = (uint16_t)((x1 - x0 + 1) * 3u);
        return;
    }

    // Fallback: считаем как моно-страницы (на всякий случай)
    start = (uint32_t)x0 + (uint32_t)unit * (uint32_t)width;
    len   = (uint16_t)(x1 - x0 + 1);
};

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// 							  		22.Управляющие параметры
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
	
//=================================================================================================
// 									21.1.Заполнение поля (в разработке) 		 		
//=================================================================================================
void RT_HW_OLED_Device::updateField(uint8_t id){
	auto& oled = RT_HW_oled;	(void)oled;
	if(id==0||id>=32)	{return;}		//--Выход если номер поля за границами допустимого значения;
	RT_HW_OLED_Field& f = fields[id];	//--Получение указателя на поле;
	if(!f.id)			{return;}		//--Выход, если указатель не заполнен;
	char strBuff[64];
//-------------------------------------------------------------------------------------------------
//								Инициализация: проверка run, установка busy
//-------------------------------------------------------------------------------------------------
	if(f.step==0){
		if(!f.run)		{return;}	//--Ожидание флага запуска вывода поля;
		if(busy)		{return;}	//--Проверка флага занятости вывода устройства;
		busy=1;						//--Захват   флага занятости вывода устройства;
		f.step=1;
	}
//-------------------------------------------------------------------------------------------------
//								Подготовка к отрисовке по типу
//-------------------------------------------------------------------------------------------------
	if(f.step==1){
		f.step=0;
		if(f.typeField==RT_HW_OLED_TYPE_FIELD_TEXT)  {f.step=10;}	//--Вывод  текста;
		if(f.typeField==RT_HW_OLED_TYPE_FIELD_FIGURE){f.step=20;}	//--Выводa фигуры;
		if(f.typeField==RT_HW_OLED_TYPE_FIELD_ICON)  {f.step=30;}	//--Выводa иконы;		
		if(f.typeField==RT_HW_OLED_TYPE_FIELD_CUSTOM){f.step=70;}	//--Выводa кастомной отрисовки;	
		if(f.step==0){f.run=0; busy=0;}
	}
//-------------------------------------------------------------------------------------------------
//								Подготовка к отрисовке текста
//-------------------------------------------------------------------------------------------------
	if(f.step==10){	
		const char* str = f.getValue ? f.getValue() : "";
		snprintf(strBuff,sizeof(strBuff),"%s%s%s",f.prefix ? f.prefix : "", str, f.postfix ? f.postfix : "");
		oled.clearRect(num, f.x, f.y, f.w, f.h, f.backColor);
//		oled.drawTextInRect(num, f.x, f.y, f.w, f.h, strBuff, f.scale, f.alig, f.valig, f.fgColor, f.textFmt);
//		if(f.frameFmt!=RT_HW_OLED_FRAME_NONE){oled.drawFrame(num, f.x, f.y, f.w, f.h, f.frameColor, f.frameFmt);}
		f.step=80;
		return;
	}	
//-------------------------------------------------------------------------------------------------
//								Подготовка к отрисовке фигуры
//-------------------------------------------------------------------------------------------------
	if(f.step==20){	
//		oled.fillRect(num, f.x, f.y, f.w, f.h, f.fgColor);
//		if(f.frameFmt!=RT_HW_OLED_FRAME_NONE){oled.drawFrame(num, f.x, f.y, f.w, f.h, f.frameColor, f.frameFmt);}
		f.step=80;
		return;
	}
//-------------------------------------------------------------------------------------------------
//								Подготовка к отрисовке иконки
//-------------------------------------------------------------------------------------------------
	if(f.step==30){	
//		oled.drawIcon(num, f.x, f.y, f.custom, f.fgColor, f.bgColor);
		f.step=80;
		return;
	}
//-------------------------------------------------------------------------------------------------
//								Подготовка к отрисовке пользовательской
//-------------------------------------------------------------------------------------------------
	if(f.step==70){	
//		if(f.getValue){ ((void(*)(uint8_t))f.getValue)(num); }
		f.step=90;
		return;
	}
//-------------------------------------------------------------------------------------------------
//										Подготовка к отправке
//-------------------------------------------------------------------------------------------------
	if(f.step==80){
		uint16_t max = sizeMap;
		uint16_t pos = f.pos;
		uint16_t remain=(pos<max) ? (max - pos) : 0;
		uint16_t size = (remain > sizePacket) ? sizePacket : remain;
		if(size>0){
//			oled.sendPacket(num,pos,size);
			f.pos+=size;
			return;
		}
		f.step=90;
	}
//-------------------------------------------------------------------------------------------------
//											Завершение
//-------------------------------------------------------------------------------------------------
	if(f.step==90){
		f.run = 0;
		f.busy= 0;
		f.step= 0;
		busy= 0;
		return;
	}
};
//=================================================================================================

/*
		if(fill){
			auto& cns  = RT_HW_console;	(void)cns;	
			cns.outTest(String("id="),id,';');
			cns.outTest(String(" dotMono addr="),typeAddr,';');			
			cns.outTest(String(" w="), fields[id].w,';');
			cns.outTest(String(" h="), fields[id].h,';');			
			cns.outTest(String(" x="), x,';');
			cns.outTest(String(" y="),y,';');
			cns.outTest(String(" fill="),fill,';');					
			cns.outCR();
		}
*/	

	/*
		if(v){
			auto& cns  = RT_HW_console;	(void)cns;	
			cns.outTest(String("id="),id,';');
			cns.outTest(String(" dotMono addr="),typeAddr,';');			
			cns.outTest(String(" w="), fields[id].w,';');
			cns.outTest(String(" h="), fields[id].h,';');			
			cns.outTest(String(" x="), x,';');
			cns.outTest(String(" y="),y,';');
			cns.outTest(String(" fill="),fill,';');					
			cns.outTest(String(" index="),index,'E');	
		}
	*/	
	/*
		if(v){
			auto& cns  = RT_HW_console;	(void)cns;	
			cns.outTest(String("id="),id,';');
			cns.outTest(String(" dotMono addr="),typeAddr,';');			
			cns.outTest(String(" w="), fields[id].w,';');
			cns.outTest(String(" h="), fields[id].h,';');			
			cns.outTest(String(" x="), x,';');
			cns.outTest(String(" y="),y,';');
			cns.outTest(String(" fill="),fill,';');					
			cns.outTest(String(" index="),index,'E');	
		}
	*/	
	