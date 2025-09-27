#include "RT_HW_OLED.h"
#include "RT_HW_CONSOLE.h"

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++=	
//
//							1.Создание физического буфера, массива указателей полей [RT_HW_OLED_60_OLED_Device_general.cpp]
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//=================================================================================================
// 							1.1.Cоздание физического буфера и массива полей
//=================================================================================================
uint8_t RT_HW_OLED_Device::allocBuff(){
	if(bitMap){free(bitMap);   bitMap=nullptr;}		//--Освобождаем старый буфер, если он  уже был выделен;
	if(fields){delete[]fields; fields=nullptr;}		//--Освобождаем старые поля,  если они уже были выделены;
//--------------------------- Создание буфера устройства ------------------------------------------
	sizeMap=(width * height * typeBpp) >> 3;		//--Расчет размера буфера w*h*bpp/8;
	if(!sizeMap)				 	{return 0;}		//--Контроль размера буфера;
	bitMap = (uint8_t*)malloc(sizeMap);				//--Выделение памяти под буфер;
	if(!bitMap) 					{return 0;}		//--Контроль указателя на буфер(защита от ошибок);
	memset(bitMap,0,sizeMap);						//--Очистка выделенного буфера;
//--------------------------- Выделение массива указателей полей ----------------------------------
	sztField=qntField+1;							//--qntField может быть изменен до вызова данной функцией;
	if(sztField>32){sztField=32;}					//--Нормализация кол-ва доступных полей:
	fields = new RT_HW_OLED_Field[sztField]{};		//--Выделение массива указателей полей 
	if (!fields) 					{return 0;}		//--Контроль  на массив указателей полей(защита от ошибок);
	offSetY=0;
	RT_HW_OLED_Field& f = fields[0];				//--Получение указателя на виртуальное поле (размеры полей одинаковые);		
	f.id=0; 
	f.x=0; f.y=0; f.w=width; f.h=height; 
	f.custom=1;										//--Флаг установка параметров виртуального поля;	
	busyField=(1UL<<0); usedField = 1;				//--Установка параметров с учетом сформированного виртуального поля; 
	return 1;										//--Успешный выход;
};	
//=================================================================================================
// 							  1.2.Создание поля с возратом присвоенного номера
//=================================================================================================
uint8_t RT_HW_OLED_Device:: allocFieldMain(int16_t x, int16_t y, uint16_t w, uint16_t h) {
	if (!fields || usedField >= sztField) {return 0;}
//------------------------------- Поиск первого свободного ID в пределах 1..31 --------------------
	uint8_t id=0;
	for(uint8_t i=1; i<sztField; ++i){if(!(busyField & (1UL<<i))){id=i; busyField|=(1UL<<i); break;}}
	if(!id) {return 0;}								//--Выход если поле не установлено;
//------------------------------- Установка параметров выбранного поля -----------------------------
	RT_HW_OLED_Field& f = fields[id];				//--Получение указателя на созданное поле;
    f = RT_HW_OLED_Field{};                         //--Обнулить корректно;	
	f.id = id;										//--Сохранение полученного номера поля;	
	f.x=x; f.y=y; f.w=w; f.h=h;						//--Установка параметров;
	f.custom=1;										//--Флаг настройки поля;
	if(usedField <=id){usedField=id+1;}				//--Установка кол-ва занятых полей;
	return id;
};
//=================================================================================================
// 							   1.3.Создание поля номеру
//=================================================================================================
void RT_HW_OLED_Device::allocFieldMain(uint8_t id, int16_t x, int16_t y, uint16_t w, uint16_t h) {
	if(id==0)			{return;}
	if(id>=sztField)	{return;}
	if(checkField(id)) 	{freeField(id);}     		//--Если уже занято — очистить
	busyField |= (1UL << id);  						//--Отмечаем, что поле теперь занято
//------------------------------- Установка параметров выбранного поля -----------------------------
	RT_HW_OLED_Field& f = fields[id];				//--Получение указателя на созданное поле;
    f = RT_HW_OLED_Field{};                         //--Обнулить корректно;
	f.id = id;										//--Сохранение полученного номера поля;	
	f.x=x; f.y=y; f.w=w; f.h=h;						//--Установка параметров;
	if(usedField <=id){usedField=id+1;}				//--Установка кол-ва занятых полей;
	f.custom=1;										//--Флаг настройки поля;
};
//=================================================================================================
// 							  	1.4.Получение указателя на поле устройства
//=================================================================================================
RT_HW_OLED_Field* RT_HW_OLED_Device::getFieldPointer(uint8_t id){return checkField(id) ? &fields[id] : nullptr;};
//=================================================================================================
// 							1.5.Контроль допустимости использования поля
//=================================================================================================	
uint8_t RT_HW_OLED_Device::checkField(uint8_t id) const{
    if(id==0) 						{return 1;}   	//--Разрешаем виртуальное поле 0;
	if(id>=sztField) 				{return 0;}		//--Если поле за пределами допустимого;
	if(id>31) 						{return 0;}  
	if(!(busyField & (1UL << id))) 	{return 0;} 	//--Поле с таким id еще не выделено;
	return 1;
};
//=================================================================================================
// 							1.6.Очистка поля
//=================================================================================================
void RT_HW_OLED_Device::freeField(uint8_t id) {
	if (!checkField(id)) 		{return;}			//--Проверка флага;
	if(id==0)					{return;}			//--Виртуальное поле не очищаем;
	busyField &= ~(1UL << id); 						//--Сброс флага;
	RT_HW_OLED_Field& f = fields[id];				//--Получение указателя на созданное поле; 
	f = RT_HW_OLED_Field{};                         //--Обнулить корректно;	
	if(id+1==usedField){while(usedField>0 && !(busyField & (1UL<<(usedField-1)))){usedField--;}}	//-- Корректировка usedField
};
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++	
//	
//									2.Управляющие утилиты  					
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++	
void 	RT_HW_OLED_Device::changeXY   (int16_t& x,int16_t& y)	{int16_t z=x; x=y; y=z;};	//--Обмен значениями X,Y;		
void 	RT_HW_OLED_Device::setMirrorX (uint8_t en){mirrorX=en;}							 	//--Установка направления отображения по оси X;
void 	RT_HW_OLED_Device::setMirrorY (uint8_t en){mirrorY=en;}							 	//--Установка направления отображения по оси Y;
void 	RT_HW_OLED_Device::setMirrorXY(uint8_t enX, uint8_t enY){mirrorX=enX; mirrorY=enY;}	//--Установка направления отображения по оси X,Y;
//-------------------------------------------------------------------------------------------------
void 	RT_HW_OLED_Device::setGeometry(uint16_t w, uint16_t h){
		width = w; height = h;
		gramWidth  = w;
		gramHeight = h;
		allocBuff();  		//--Размер буфера зависит от height —  поэтому пересоздать;
};
//-------------------------------------------------------------------------------------------------
uint8_t RT_HW_OLED_Device::writeCmd1 (uint8_t c)                       {						   	return bus->writeCmd (&c,1);};
uint8_t RT_HW_OLED_Device::writeCmd2 (uint8_t c1,uint8_t c2)           {uint8_t a[2]={c1,c2};    	return bus->writeCmd ( a,2);};
uint8_t RT_HW_OLED_Device::writeCmd3 (uint8_t c1,uint8_t c2,uint8_t c3){uint8_t a[3]={c1,c2,c3}; 	return bus->writeCmd ( a,3);};
//-------------------------------------------------------------------------------------------------
uint8_t RT_HW_OLED_Device::writeData1(uint8_t c)                       {							return bus->writeData(&c,1);};
uint8_t RT_HW_OLED_Device::writeData2(uint8_t c1,uint8_t c2)           {uint8_t a[2]={c1,c2};    	return bus->writeData( a,2);};
uint8_t RT_HW_OLED_Device::writeData3(uint8_t c1,uint8_t c2,uint8_t c3){uint8_t a[3]={c1,c2,c3}; 	return bus->writeData( a,3);};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
uint8_t RT_HW_OLED_Device::wrCmd1 (uint8_t c)            			{						 codeErr=bus->writeCmd (&c,1); if(codeErr){return 1;} return 0;};
uint8_t RT_HW_OLED_Device::wrCmd2 (uint8_t c1,uint8_t c2)           {uint8_t a[2]={c1,c2}; 	 codeErr=bus->writeCmd ( a,2); if(codeErr){return 1;} return 0;};
uint8_t RT_HW_OLED_Device::wrCmd3 (uint8_t c1,uint8_t c2,uint8_t c3){uint8_t a[3]={c1,c2,c3};codeErr=bus->writeCmd ( a,3); if(codeErr){return 1;} return 0;};
uint8_t RT_HW_OLED_Device::wrCmdN (uint8_t *a,uint8_t n)			{						 codeErr=bus->writeCmd ( a,n); if(codeErr){return 1;} return 0;};
//-------------------------------------------------------------------------------------------------
uint8_t RT_HW_OLED_Device::wrData1(uint8_t d)            			{						 codeErr=bus->writeData(&d,1); 				  if(codeErr){return 1;} return 0;};
uint8_t RT_HW_OLED_Device::wrData2(uint8_t d1,uint8_t d2)           {uint8_t a[2]={d1,d2}; 	 codeErr=bus->writeData( a,2); 				  if(codeErr){return 1;} return 0;};
uint8_t RT_HW_OLED_Device::wrData3(uint8_t d1,uint8_t d2,uint8_t d3){uint8_t a[3]={d1,d2,d3};codeErr=bus->writeData( a,3); 				  if(codeErr){return 1;} return 0;};
uint8_t RT_HW_OLED_Device::wrData4(uint8_t d1,uint8_t d2,uint8_t d3, uint8_t d4){uint8_t a[4]={d1,d2,d3,d4};codeErr=bus->writeData( a,4); if(codeErr){return 1;} return 0;};
uint8_t RT_HW_OLED_Device::wrDataN(uint8_t *a,uint8_t n)						{						    codeErr=bus->writeData( a,n); if(codeErr){return 1;} return 0;};
//--------------------------------------------------------------------------------------------------------------------------------
uint8_t RT_HW_OLED_Device::wrCmdData1(uint8_t c,uint8_t d)         				  {						 	codeErr=bus->writeCmd (&c,1); if(codeErr){return 1;} 
																											codeErr=bus->writeData(&d,1); if(codeErr){return 1;} return 0;};
//--------------------------------------------------------------------------------------------------------------------------------
uint8_t RT_HW_OLED_Device::wrCmdData2(uint8_t c,uint8_t d1,uint8_t d2)            {						 	codeErr=bus->writeCmd (&c,1); if(codeErr){return 1;} 
																					uint8_t a[2]={d1,d2};	codeErr=bus->writeData( a,2); if(codeErr){return 1;} return 0;};																							 
//--------------------------------------------------------------------------------------------------------------------------------
uint8_t RT_HW_OLED_Device::wrCmdData3(uint8_t c,uint8_t d1,uint8_t d2, uint8_t d3){						 	codeErr=bus->writeCmd (&c,1); if(codeErr){return 1;} 
																					uint8_t a[3]={d1,d2,d3};codeErr=bus->writeData( a,3); if(codeErr){return 1;} return 0;};	
//--------------------------------------------------------------------------------------------------------------------------------
uint8_t RT_HW_OLED_Device::wrCmdData4(uint8_t c,uint8_t d1,uint8_t d2, uint8_t d3, uint8_t d4){				codeErr=bus->writeCmd (&c,1); if(codeErr){return 1;} 
																				 uint8_t a[4]={d1,d2,d3,d4};codeErr=bus->writeData( a,4); if(codeErr){return 1;} return 0;};
//--------------------------------------------------------------------------------------------------------------------------------
//=================================================================================================
//									2.1.Событие по числу тиков
//=================================================================================================
uint8_t RT_HW_OLED_Device::getEventTick(uint16_t qnt){
	if(tickAgo!=tick){tickAgo=tick; 
		if(!qnt)							{return 1;}
		if(++cntTickTest>qnt){cntTickTest=0; return 1;}
	}
	return 0;
};
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++	
//	
//									3.Расчет параметров  					
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++	
//=================================================================================================
//							3.1.Параметр для ST7567S;;
//=================================================================================================
void RT_HW_OLED_Device::setComTarget(uint8_t v){comTarget=v;}
//=================================================================================================
//							3.3.Расчет направления по оси X;
//=================================================================================================
void RT_HW_OLED_Device::setSegRemap(uint8_t v){
	if(v==0){segRemap=0xA0; return;}
	if(v==1){segRemap=0xA8; return;}
			 segRemap=v;		
};
//=================================================================================================
//							3.3.Расчет направления по оси X;
//=================================================================================================
void RT_HW_OLED_Device::setComRemap(uint8_t v){
	if(v==0){comRemap=0xC0; return;}
	if(v==1){comRemap=0xC8; return;}
			 comRemap=v;		
};	
//=================================================================================================
//							3.4.Настройка параметров для выбранной ориентации
//=================================================================================================
void RT_HW_OLED_Device::setRotateRemap(uint8_t rotate){
	if(rotate>3){rotate=0;}
				  segRemap=0xA0;	comRemap=0xC8;		//--  0 градусов; 
	if(rotate==1){segRemap=0xA1;   	comRemap=0xC0;}		//-- 90 градусов;
	if(rotate==2){segRemap=0xA1; 	comRemap=0xC8;}		//--180 градусов;	
	if(rotate==3){segRemap=0xA0; 	comRemap=0xC8;}		//--270 градусов;	
};	
//=================================================================================================
//							3.5.Расчет горизонтального смещения
//=================================================================================================
void RT_HW_OLED_Device::setOffSetX(int8_t v){
	int16_t gw=gramWidth;
	if(v<-gw) {v=-gw;} 
	if(v>gw)  {v=gw;}
	offSetX=v;
};
//=================================================================================================
//							3.6.Расчет вертикального смещения
//=================================================================================================
void RT_HW_OLED_Device::setOffSetY(uint8_t v){
	uint16_t gh=gramHeight;
	if(v>(gh-1)) {v=gh-1;}
	offSetY=v; 
};
//=================================================================================================
//							3.7.Расчет контрастности
//=================================================================================================
void RT_HW_OLED_Device::setContrastRaw(uint8_t v){
	if(typeDev==RT_HW_OLED_TYPE_DEV_ST7567S){				 contrastRaw1=(uint16_t(v)*63u)/255u; return;}
	if(typeDev==RT_HW_OLED_TYPE_DEV_SSD1322){contrastRaw1=v; contrastRaw2=(uint16_t(v)*63u)/255u; return;}
	contrastRaw1=v;
};	
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//								4.Утилиты для инициализации устройств 
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
uint8_t RT_HW_OLED_Device::checkI2C(){if(typeBus==RT_HW_OLED_TYPE_BUS_I2C){return 1;} else{return 0;}}; //--Проверка на шину i2c;
uint8_t RT_HW_OLED_Device::checkSPI(){if(typeBus==RT_HW_OLED_TYPE_BUS_SPI){return 1;} else{return 0;}}; //--Проверка на шину SPI;
uint8_t RT_HW_OLED_Device::devON()   {if((codeErr=writeCmd1(0xAE)))		  {return 1;} else{return 0;}}; //--Выключить дисплей;												//--Включить дисплей;
uint8_t RT_HW_OLED_Device::devOFF()	 {if((codeErr=writeCmd1(0xAF)))		  {return 1;} else{return 0;}}; //--Выключить дисплей;



//=================================================================================================	
// 									5.Функции на потом				
//=================================================================================================	
void RT_HW_OLED_Device::setColorKey(uint8_t key){ colorKey = key; } //-- включить
void RT_HW_OLED_Device::rstColorKey(uint8_t key){ colorKey = key; } //-- сброс
//=================================================================================================
// Универсальный цвет по умолчанию для bool-значений (0/1)
//=================================================================================================
uint32_t RT_HW_OLED_Device::colorDefault(uint8_t val){
    switch(typeBpp){
        case RT_HW_OLED_TYPE_BPP_MONO:   return (val?1:0);         //-- 1bpp: 0 или 1
        case RT_HW_OLED_TYPE_BPP_GRAY:   return (val?15:0);        //-- 4bpp: 0..15
        case RT_HW_OLED_TYPE_BPP_RGB332: return (val?0xFF:0x00);   //-- 8bpp: 0xRRGGBB (3-3-2)
        case RT_HW_OLED_TYPE_BPP_RGB565: return (val?0xFFFF:0x0000); //-- 16bpp
        case RT_HW_OLED_TYPE_BPP_RGB888: return (val?0xFFFFFF:0x000000); //-- 24bpp
        default: return (val?1:0);
    }
}
//=================================================================================================
uint32_t RT_HW_OLED_Device::mapColor(uint32_t fill){
    if(colorKey==0){ return fill; }
    uint8_t logicVal = (fill?1:0);
    colorKey=0; //-- одноразовый
    return colorDefault(logicVal);
}




uint8_t RT_HW_OLED_Device::appComTarget()						{return 0;};								
void    RT_HW_OLED_Device::appInitEnd  ()						{;};		
//=================================================================================================	