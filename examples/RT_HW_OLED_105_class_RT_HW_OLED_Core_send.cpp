#include "RT_HW_OLED.h"
#include "RT_HW_CONSOLE.h"


//=================================================================================================
//								Полный   вывод фрагмента буфера			
//=================================================================================================
void RT_HW_OLED::sendBuffer(uint8_t num, uint16_t start, uint16_t len, uint8_t &run){
	if(!checkDev(num)) 		{return;}	
    auto& d = *dev[num]; 
//-------------------------------------------------------------------------------------------------
	if(d.typeWin===RT_HW_OLED_TYPE_WIN_2122)	{sendBuffer_2122(num,start,len,run); return;}
/*
	if(d.typeDev==RT_HW_OLED_TYPE_DEV_SSD1306) 	{sendBuffer_SSD1306 (start,len,run);  return;}	
	if(d.typeDev==RT_HW_OLED_TYPE_DEV_SSD1309) 	{sendBuffer_SSD1306 (start,len,run);  return;}
	if(d.typeDev==RT_HW_OLED_TYPE_DEV_SSD1312) 	{sendBuffer_SSD1306 (start,len,run);  return;}
	if(typeDev==RT_HW_OLED_TYPE_DEV_SSD1315) 	{sendBuffer_SSD1306 (start,len,run);  return;}	
	if(typeDev==RT_HW_OLED_TYPE_DEV_SSD1322) 	{sendBuffer_SSD1306 (start,len,run);  return;}		
	if(typeDev==RT_HW_OLED_TYPE_DEV_SH1106) 	{sendBuffer_SSD1306 (start,len,run);  return;}
	if(typeDev==RT_HW_OLED_TYPE_DEV_CH1107) 	{sendBuffer_SSD1306 (start,len,run);  return;}
	if(typeDev==RT_HW_OLED_TYPE_DEV_CH1115) 	{sendBuffer_SSD1306 (start,len,run);  return;}	
	if(typeDev==RT_HW_OLED_TYPE_DEV_ST7565) 	{sendBuffer_ST7565  (start,len,run);  return;}
	if(typeDev==RT_HW_OLED_TYPE_DEV_ST7567S) 	{sendBuffer_ST7567S (start,len,run);  return;}
*/	
//-------------------------------------------------------------------------------------------------	

};



/*
//=================================================================================================
//								Пакетный вывод фрагмента буфера						
//=================================================================================================
void RT_HW_OLED::sendPacket(uint16_t start, uint16_t len, uint8_t &run){
	auto& oled = RT_HW_oled;	(void)oled;	
	uint8_t typeDev=RT_HW_oled.getTypeDev(this->num); 
//-------------------------------------------------------------------------------------------------
	if(typeDev==RT_HW_OLED_TYPE_DEV_SSD1306) 	{sendPacket_SSD1306 (start,len,run);  return;}	
	if(typeDev==RT_HW_OLED_TYPE_DEV_SSD1309) 	{sendPacket_SSD1306 (start,len,run);  return;}
	if(typeDev==RT_HW_OLED_TYPE_DEV_SSD1312) 	{sendPacket_SSD1306 (start,len,run);  return;}	
	if(typeDev==RT_HW_OLED_TYPE_DEV_SSD1315) 	{sendPacket_SSD1306 (start,len,run);  return;}
	if(typeDev==RT_HW_OLED_TYPE_DEV_SH1106) 	{sendPacket_SSD1306 (start,len,run);  return;}
	if(typeDev==RT_HW_OLED_TYPE_DEV_CH1107) 	{sendPacket_SSD1306 (start,len,run);  return;}	
	if(typeDev==RT_HW_OLED_TYPE_DEV_CH1115) 	{sendPacket_SSD1306 (start,len,run);  return;}	
	if(typeDev==RT_HW_OLED_TYPE_DEV_ST7567S) 	{sendPacket_ST7567S (start,len,run);  return;}
//-------------------------------------------------------------------------------------------------
	sendPacket_SSD1306 (start,len,run);  return;	//--Если базовый контроллер;	
//-------------------------------------------------------------------------------------------------
};
*/

/*
//=================================================================================================
//               	SSD1306->Отправка единым блоком фрагмента буфера (частями по sizePacket)
//=================================================================================================
void RT_HW_OLED::sendBuffer_2122(uint16_t start, uint16_t len, uint8_t &run) {
 auto& oled = RT_HW_oled;
    if(!oled.checkDev(this->num)) 	{return;}
    if(!run) 						{return;}
    run=0;
    RT_HW_OLED_Device* d = oled.dev[this->num];
	//---------------------------------------------------------------------------------------------
    if(!d || !d->bitMap) 			{return;}		//--!!! Это наверное лишнее (проверяется в checkDev()) ???
	//---------------------------------------------------------------------------------------------
    if((start+len)> d->sizeMap) len = d->sizeMap - start;
    if(!len) 						{return;}
    const uint8_t* data = static_cast<const uint8_t*>(d->bitMap);
    uint32_t idx = 0, qnt = len;
	//---------------------------------------------------------------------------------------------
    while(qnt>0){
        //---- Локальные координаты из линейного индекса (page-major) -----------------------------
        uint32_t psize = d->width;                      //--Кол-во байт на одну страницу
        uint32_t gi    = start + idx;
        uint8_t  page  = (uint8_t)(gi / psize);
        uint8_t  col   = (uint8_t)(gi % psize);
     //---- Адресная установка под текущий пакет ------------------------------------------------
	if (d->typeWin == RT_HW_OLED_TYPE_WIN_2122) {
		uint8_t set[6];
		set[0] = 0x21; set[1] = (uint8_t)col;  set[2] = 0x7F;   // Column range [col..127]
		set[3] = 0x22; set[4] = page;          set[5] = 0x07;   // Page   range [page..7]
		writeCmd(set, 6);
		if(!checkErr()) { return; }

    // Пакет не должен пересекать конец страницы 128-пикс ширины
		uint8_t n = (qnt > sizePacket) ? sizePacket : qnt;
		uint16_t left_in_page = (uint16_t)(d->width - col);
		if(n > left_in_page) n = (uint8_t)left_in_page;

		writeData(const_cast<uint8_t*>(data + gi), n);
		if(!checkErr()) { return; }

		idx += n; qnt -= n;
	} 
	else {
    // Page_HiLo: B0|page; 0x10|(colOff>>4); 0x00|(colOff&0x0F), c учётом окна 132 и effOffSetX
		int16_t colOff = (int16_t)col + (int16_t)d->effOffSetX;
		int16_t GW = (int16_t)d->gramWidth;          // у SH1106/CH1115 как правило 132
		if(colOff < 0)      colOff += GW;
		else if(colOff >= GW) colOff -= GW;

		uint8_t set[3];
		set[0] = (uint8_t)(0xB0 | (page & 0x07));
		set[1] = (uint8_t)(0x10 | ((colOff >> 4) & 0x0F));
		set[2] = (uint8_t)(0x00 | ( colOff       & 0x0F));
		writeCmd(set, 3);
		if(!checkErr()) { return; }

    // Ограничения: 1) не выходить за видимую часть 128, 2) не перепрыгивать через границу 132
		uint8_t n = (qnt > sizePacket) ? sizePacket : qnt;
		uint16_t left_vis  = (uint16_t)(d->width - col);           // до конца видимой страницы (128)
		if(n > left_vis) n = (uint8_t)left_vis;
		uint16_t left_gram = (uint16_t)(GW - colOff);              // до конца физической строки (132)
		if(n > left_gram) n = (uint8_t)left_gram;
	
		writeData(const_cast<uint8_t*>(data + gi), n);
		if(!checkErr()) { return; }

		idx += n; qnt -= n;	
	}   
  }
};
*/

/*
//=================================================================================================
//                  SSD1309->Отправка единым блоком фрагмента буфера (частями по sizePacket)
//=================================================================================================
void RT_HW_OLED::sendBuffer_SSD1309(uint16_t start, uint16_t len, uint8_t &run){sendBuffer_SSD1306(start, len, run);};
*/

/*
//=================================================================================================
//              	ST7567S: непрерывная отправка буфера постранично
//=================================================================================================
void RT_HW_OLED::sendBuffer_ST7567S(uint16_t start, uint16_t len, uint8_t &run){
    (void)start; (void)len; (void)run;
    auto& oled = RT_HW_oled;
    auto& base = RT_HW_Base; (void)base;
	
    if(!oled.checkDev(this->num)){return;}
    
	if(!run){return;}
    run=0;

    RT_HW_OLED_Device* d = oled.dev[this->num];
    if(!d || !d->bitMap){return;}

    if((start+len)>d->sizeMap){len=d->sizeMap-start;}
    if(!len){return;}

    const uint8_t* data = static_cast<const uint8_t*>(d->bitMap) + start;
    uint16_t qnt = len;
	//---------------------------------------------------------------------------------------------
    // Мы обязаны устанавливать страницу и колонку при переходах через границы.
    // Для простоты: если отправляется весь экран — прогоняем последовательно все 8 страниц.
    // Если фрагмент — делаем «тупой» поток: перед каждой пачкой устанавливаем адрес (это недорого).
	//---------------------------------------------------------------------------------------------
    uint16_t idx = 0;
    uint8_t page = 0;
    uint16_t col  = 0;

    while(qnt>0){
        // Вычисляем текущую страничку и колонку по глобальному индексу (если буфер линейный по страницам)
        uint32_t psize = d->width;                          //-- ширина в байтах на страницу
        page = (uint8_t)((start + idx) / psize);
        col  = (uint16_t)((start + idx) % psize);

        uint8_t set[3];
        set[0] = 0xB0 | (page & 0x07);                  //-- Set Page       
		set[1] = 0x10 | ((col >> 4) & 0x0F);            //-- Column high
        set[2] = 0x00 | ( col       & 0x0F);            //-- Column low
        writeCmd(set,3);
        if(!checkErr()){return;}

        uint8_t n = (qnt > sizePacket) ? sizePacket : qnt;
        // Ограничим пачку до конца страницы
        uint16_t left_in_page = d->width - col;
        if(n > left_in_page) n = left_in_page;

        writeData(const_cast<uint8_t*>(data+idx), n);
        if(!checkErr()){return;}

        idx += n;
        qnt -= n;
    }
};
*/

/*
//=================================================================================================
//                  SSD1306->Пошаговая (асинхронная) отправка фрагмента буфера (частями по sizePacket)
//=================================================================================================
void RT_HW_OLED::sendPacket_SSD1306(uint16_t start, uint16_t len, uint8_t &run) {
	(void)start; (void)len; (void)run; 
	auto& oled = RT_HW_oled;
	auto& base = RT_HW_Base;	(void)base;	
	//------------------------------ Контроль корректности устройства -----------------------------
	if(!oled.checkDev(this->num))	{step = 0; return;}
    RT_HW_OLED_Device* d = oled.dev[this->num];
	if(!d || !d->bitMap)    		{step = 0; return;}				//--Это не избыточно ???			
	//------------------------------ Настройка ----------------------------------------------------
	const uint8_t* data=static_cast<const uint8_t*>(d->bitMap);	//--Базовый указатель на буфер;
	//---------------------------- Первая инициализация (run != 0) -------------------------------
	if(d->sendStep==0){
		if (!run) 						{return;}	//--Выход, если не дана команда на старт;
		run=0;										//--Сброс внешней переменной запуска; 
		if (start >= d->sizeMap) 		{return;}
		if((start+len)> d->sizeMap){len = d->sizeMap-start;}
		if (!len) 						{return;}
		d->sendIndex  = start;
		d->sendRemain = len;
		d->sendStep   = 1;
	}	
if(d->sendStep==1) {
    uint32_t psize = d->width;
    uint32_t gi    = d->sendIndex;
    uint8_t  page  = (uint8_t)(gi / psize);
    uint16_t col   = (uint16_t)(gi % psize);

    if (d->typeWin == RT_HW_OLED_TYPE_WIN_2122){
        uint8_t set[6] = { 0x21, (uint8_t)col, 0x7F, 0x22, page, 0x07 };
        writeCmd(set, 6);
        if(!checkErr()){ d->sendStep=0; return; }

        // размер пачки
        uint8_t n = (d->sendRemain > sizePacket) ? sizePacket : (uint8_t)d->sendRemain;
        uint16_t left_in_page = (uint16_t)(d->width - col);
        if(n > left_in_page) n = (uint8_t)left_in_page;

        writeData(const_cast<uint8_t*>(data + gi), n);
        if(!checkErr()){ d->sendStep=0; return; }

        d->sendIndex  += n;
        d->sendRemain -= n;
        if(d->sendRemain==0) d->sendStep=0;
    } else {
        // Page_HiLo (SH1106/CH1115)
        int16_t GW = (int16_t)(d->gramWidth ? d->gramWidth : d->width); // fallback
        int16_t colOff = (int16_t)col + (int16_t)d->effOffSetX;
        if(colOff < 0) colOff += GW; else if(colOff >= GW) colOff -= GW;

        uint8_t set[3] = {
            (uint8_t)(0xB0 | (page & 0x07)),
            (uint8_t)(0x10 | ((colOff >> 4) & 0x0F)),
            (uint8_t)(0x00 | ( colOff       & 0x0F))
        };
        writeCmd(set, 3);
        if(!checkErr()){ d->sendStep=0; return; }

        uint8_t n = (d->sendRemain > sizePacket) ? sizePacket : (uint8_t)d->sendRemain;
        uint16_t left_vis  = (uint16_t)(d->width - col);     // видимая часть (128)
        if(n > left_vis) n = (uint8_t)left_vis;
        uint16_t left_gram = (uint16_t)(GW - colOff);        // до конца физ. строки (132)
        if(n > left_gram) n = (uint8_t)left_gram;

        writeData(const_cast<uint8_t*>(data + gi), n);
        if(!checkErr()){ d->sendStep=0; return; }

        d->sendIndex  += n;
        d->sendRemain -= n;
        if(d->sendRemain==0) d->sendStep=0;
    }		
  }
};
*/


/*
//=================================================================================================
//                  SSD1309->Пошаговая (асинхронная) отправка фрагмента буфера (частями по sizePacket)
//=================================================================================================
void RT_HW_OLED::sendPacket_SSD1309(uint16_t start, uint16_t len, uint8_t &run){sendPacket_SSD1306(start, len, run);};
// База для ЛЮБОГО моно I2C-контроллера с page-major буфером.
// Умеет сам ставить окно: 0x21/0x22 (SSD13xx) ИЛИ Page+Hi/Lo (SH1106/CH1115),
// режет по границам страницы и по gramWidth (132 у SH1106).
void RT_HW_OLED_I2C_Bus::sendPacket_Base(uint16_t start, uint16_t len, uint8_t &run){
    auto& oled = RT_HW_oled;
    auto* d = oled.dev[this->num];
    if(!d || !d->bitMap){ return; }

    const uint8_t* data = (const uint8_t*)d->bitMap;

    // Инициализировать контекст, если не активен
    if(d->sendStep == 0){
        if(!run){return;} run = 0;
        if(start >= d->sizeMap) return;
        if(start + len > d->sizeMap) len = d->sizeMap - start;
        if(!len) return;
        d->sendIndex  = start;
        d->sendRemain = len;
        d->sendStep   = 1;
    }

    if(d->sendStep == 1){
        uint32_t gi    = d->sendIndex;
        uint32_t psize = d->width;
        uint8_t  page  = (uint8_t)(gi / psize);
        uint16_t col   = (uint16_t)(gi % psize);

        if(d->typeWin == RT_HW_OLED_TYPE_WIN_2122){
            // Column/Pages: 0x21 col..127, 0x22 page..7
            uint8_t set[6] = {0x21, (uint8_t)col, 0x7F, 0x22, page, 0x07};
            writeCmd(set, 6);
            if(!checkErr()){ d->sendStep=0; return; }

            uint8_t n = (d->sendRemain > sizePacket) ? sizePacket : (uint8_t)d->sendRemain;
            uint16_t left_in_page = (uint16_t)(d->width - col);
            if(n > left_in_page) n = (uint8_t)left_in_page;

            writeData(const_cast<uint8_t*>(data + gi), n);
            if(!checkErr()){ d->sendStep=0; return; }

            d->sendIndex  += n;
            d->sendRemain -= n;
            if(d->sendRemain==0) d->sendStep=0;
        }
		else{
            // Page_HiLo (SH1106/CH1115): B0|page, 0x10|(colOff>>4), 0x00|(colOff&0x0F)
            int16_t gw = (int16_t)(d->gramWidth ? d->gramWidth : d->width); // у SH1106 обычно 132
            int16_t colOff = (int16_t)col + (int16_t)d->effOffSetX;
            if(colOff < 0) colOff += gw; else if(colOff >= gw) colOff -= gw;

            uint8_t set[3] = {
                (uint8_t)(0xB0 | (page & 0x07)),
                (uint8_t)(0x10 | ((colOff >> 4) & 0x0F)),
                (uint8_t)(0x00 | ( colOff       & 0x0F))
            };
            writeCmd(set, 3);
            if(!checkErr()){ d->sendStep=0; return; }

            uint8_t n = (d->sendRemain > sizePacket) ? sizePacket : (uint8_t)d->sendRemain;
            uint16_t left_vis  = (uint16_t)(d->width - col);     // не вылезти за 128 видимых
            if(n > left_vis) n = (uint8_t)left_vis;
            uint16_t left_gram = (uint16_t)(gw - colOff);        // не перескочить 132-окно
            if(n > left_gram) n = (uint8_t)left_gram;

            writeData(const_cast<uint8_t*>(data + gi), n);
            if(!checkErr()){ d->sendStep=0; return; }

            d->sendIndex  += n;
            d->sendRemain -= n;
            if(d->sendRemain==0) d->sendStep=0;
        }
    }
}
*/


/*
//=================================================================================================
// База для "непрерывного" диапазона [start, len] (редко нужна, но пусть будет).
// Просто вызывает sendPacket_Base, пока не выгрузит всё.
//=================================================================================================
void RT_HW_OLED_I2C_Bus::sendBuffer_Base(uint16_t start, uint16_t len, uint8_t &run){
    // Инициализируем «псевдо-контекст» прямо в d->send* и повторяем вызовы sendPacket_Base.
    sendPacket_Base(start, len, run);
};
*/

/*
//=================================================================================================
//            		ST7567S-> пошаговая (асинхронная) отправка фрагмента буфера (sizePacket)
//=================================================================================================
void RT_HW_OLED::sendPacket_ST7567S(uint16_t start, uint16_t len, uint8_t &run){
    (void)start; (void)len; (void)run;
    auto& oled = RT_HW_oled;
    auto& base = RT_HW_Base; (void)base;

    if(!oled.checkDev(this->num)) { step = 0; return; }
    RT_HW_OLED_Device* d = oled.dev[this->num];
    if(!d || !d->bitMap)    { step = 0; return; }

    const uint8_t* data = static_cast<const uint8_t*>(d->bitMap);

    // Первая инициализация
    if(d->sendStep==0){
        if(!run){return;}
        run=0;
        if(start >= d->sizeMap){return;}
        if((start+len) > d->sizeMap){len = d->sizeMap - start;}
        if(!len){return;}
        d->sendIndex  = start;
        d->sendRemain = len;
        d->sendStep   = 1;
    }

    // Один пакет за вызов
    if(d->sendStep==1){
        // Страница/колонка из глобального индекса
        uint32_t psize = d->width;                                //-- байт на страницу
        uint32_t idx   = d->sendIndex;
        uint8_t  page  = (uint8_t)(idx / psize);
        uint16_t col   = (uint16_t)(idx % psize);

        uint8_t set[3];
        set[0] = 0xB0 | (page & 0x07);
        set[1] = 0x10 | ((col >> 4) & 0x0F);
        set[2] = 0x00 | ( col       & 0x0F);
        writeCmd(set,3);
        if(!checkErr()){ d->sendStep=0; return; }

        uint8_t size = (d->sendRemain > sizePacket) ? sizePacket : d->sendRemain;
        // Ограничиваем пакетом до конца страницы
        uint16_t left_in_page = d->width - col;
        if(size > left_in_page) size = left_in_page;

        writeData(const_cast<uint8_t*>(data + d->sendIndex), size);
        if(!checkErr()){ d->sendStep=0; return; }

        d->sendIndex  += size;
        d->sendRemain -= size;
        if(d->sendRemain==0){ d->sendStep=0; }
    }
};
//=================================================================================================
*/


