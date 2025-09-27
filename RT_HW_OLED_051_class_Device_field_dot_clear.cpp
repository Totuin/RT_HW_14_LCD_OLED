#include "RT_HW_OLED.h"
#include "RT_HW_CONSOLE.h"
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//									10.Универсальная выборка цвета по fill	
//
//     RT_HW_OLED_FILL_OFF     		= 0, 		//--Чистим:         цвет = bkColor;
//     RT_HW_OLED_FILL_ON       	= 1, 		//--Заполняем:      цвет = fgColor;
//     RT_HW_OLED_FILL_BORDERS  	= 2, 		//--Только границы: цвет = fgColor;
//     RT_HW_OLED_FILL_COMBO    	= 3, 		//--Комбинированно: заливка bkColor + границы fgColor;
//     RT_HW_OLED_FILL_BLACK    		= 4,  		//--Абсолютный чёрный;
//     RT_HW_OLED_FILL_WHITE    		= 5,  		//--Абсолютный белый/максимум;	
//     RT_HW_OLED_FILL_FG    			= 7,   		//--Перо  фигуры (контур);
//     RT_HW_OLED_FILL_BG    			= 6,  		//--Кисть фигуры (заполнение);
//     RT_HW_OLED_FILL_BK    			= 8,  		//--Фон   по
//  То есть fill всегда определяет режим, а цвет берётся из текущих переменных (fgColor, bgColor, bkColor).
//	Пример использования после унификации:
//	d.setFrColor(0x0F);        // серый
/// d.setBkColor(0x00);        // чёрный
//	d.clear (id,             RT_HW_OLED_FILL_ON);       // экран = серый
//  d.circle(id, 64, 32, 20, RT_HW_OLED_FILL_BORDERS);  // окружность серым
//  d.circle(id, 64, 32, 10, RT_HW_OLED_FILL_OFF);      // внутри очистка чёрным
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//=================================================================================================
// 									10.1.Универсальная выборка цвета по fill
//=================================================================================================
uint32_t RT_HW_OLED_Device::pickColor(uint8_t fill){
    if(fill==RT_HW_OLED_FILL_OFF)     {return bkColor;}
    if(fill==RT_HW_OLED_FILL_ON)      {return fgColor;}
    if(fill==RT_HW_OLED_FILL_BORDERS) {return fgColor;}
    if(fill==RT_HW_OLED_FILL_BLACK)   {return 0x000000;}
    if(fill==RT_HW_OLED_FILL_WHITE)   {return 0xFFFFFFFF;}
    if(fill==RT_HW_OLED_FILL_FG)   	  {return fgColor;}
    if(fill==RT_HW_OLED_FILL_BG)   	  {return bgColor;}
    if(fill==RT_HW_OLED_FILL_BK)   	  {return bkColor;}	
    return fgColor; //-- по умолчанию
}
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
// 							  		11.Вывод точки
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//=================================================================================================
//                  			11.1.Универсальная функция вывода точки
//=================================================================================================
void RT_HW_OLED_Device::dot(uint8_t id, int16_t x, int16_t y, uint8_t fill){
//-------------------------------------------------------------------------------------------------    
    if(!checkField(id)) 	{return;}	//--Выход если поле недопустимо;
    RT_HW_OLED_Field &f = fields[id];	//--Получение указателя на поле;	 		
	if(mirrorX){x=width-1  -x;}			//--Поворот координаты по оси X;
	if(mirrorY){y=height-1 -y;}			//--Поворот координаты по оси Y;
	if(x<0){x=0;} if(y<0){y=0;}			//--Ограничение на отрицательные координаты
	if(x<f.x || y<f.y || x>=f.x+f.w || y>=f.y+f.h) {return;}	
//------------------------------------------------------------------------------------------------- 	
	dotColor(x,y,pickColor(fill));							
};
//=================================================================================================
// 								11.2.Точка с явным цветом
//=================================================================================================
void RT_HW_OLED_Device::dotColor(uint16_t x, uint16_t y,uint32_t color){
    if(typeBpp==RT_HW_OLED_TYPE_BPP_MONO)  {if(color>1)       {color=1;}       	dotMono  (x,y,(uint8_t)color);  return;}
    if(typeBpp==RT_HW_OLED_TYPE_BPP_GRAY)  {if(color>0x0F)    {color=0x0F;} 	dotGray  (x,y,(uint8_t)color);  return;}
    if(typeBpp==RT_HW_OLED_TYPE_BPP_RGB332){if(color>0xFF)    {color=0xFF;} 	dotRGB332(x,y,(uint8_t)color);  return;}
    if(typeBpp==RT_HW_OLED_TYPE_BPP_RGB565){if(color>0xFFFF)  {color=0xFFFF;}	dotRGB565(x,y,(uint16_t)color); return;}
    if(typeBpp==RT_HW_OLED_TYPE_BPP_RGB888){if(color>0xFFFFFF){color=0xFFFFFF;} dotRGB888(x,y,(uint32_t)color); return;}
										    if(color>1)       {color=1;}       	dotMono  (x,y,(uint8_t)color);
};
//=================================================================================================
//                  			11.2.Функция вывода точки MONO (1 бит на пиксель)
//=================================================================================================
void RT_HW_OLED_Device::dotMono(uint16_t x, uint16_t y, uint8_t color){		
	(void)x; (void)y;
	uint32_t idx=0; uint8_t mask=0;
    if(typeAddr==RT_HW_OLED_TYPE_ADDR_H){idx=(y*gramWidth)+(x>>3);	  mask=(1<<(x&7));} //--Горизонтальная адресация;
    if(typeAddr==RT_HW_OLED_TYPE_ADDR_V){idx=(x*gramHeight)+(y>>3);   mask=(1<<(y&7));} //--Вертикальная адресация;
    if(typeAddr==RT_HW_OLED_TYPE_ADDR_P){idx=(x)+((y>>3)*gramWidth ); mask=(1<<(y&7));}
    if(idx>sizeMap){return;}	 if(color){bitMap[idx]|=mask;} else{bitMap[idx]&=~mask;}
};
//=================================================================================================
//                  			11.3.Функция вывода точки GRAY (4 бита на пиксель)
//=================================================================================================
void RT_HW_OLED_Device::dotGray(uint16_t x, uint16_t y, uint8_t color){
	(void)x; (void)y; uint32_t idx=0;
	idx=(y*gramWidth)+(x>>1);
    if(idx>sizeMap){return;}	
	if(x&1){ bitMap[idx]=(bitMap[idx]&0xF0)|(color&0x0F); }
    else   { bitMap[idx]=(bitMap[idx]&0x0F)|((color&0x0F)<<4);}
};
//=================================================================================================
//                  			11.4.Функция вывода точки RGB322 (8 бит на пиксель)
//=================================================================================================
void RT_HW_OLED_Device::dotRGB332(uint16_t x, uint16_t y,  uint8_t color){	
	uint32_t idx = y * width + x;	if(idx>=sizeMap){return;}
	bitMap[idx] = color;	//--Передаётся сразу готовый цвет
};
//=================================================================================================
//                  			11.5.Функция вывода точки RGB565 (16 бит на пиксель)
//=================================================================================================
void RT_HW_OLED_Device::dotRGB565(uint16_t x, uint16_t y,  uint16_t color){
	uint32_t idx = (y * width + x) << 1;	if((idx+1)>=sizeMap) {return;}
	bitMap[idx]   = (color>>8) & 0xFF;	//--MSB
	bitMap[idx+1] =  color     & 0xFF;	//--LSB
};
//=================================================================================================
//                  			11.6.Функция вывода точки RGB888 (24 бит на пиксель)
//=================================================================================================
void RT_HW_OLED_Device::dotRGB888(uint16_t x, uint16_t y,  uint32_t color){	
	uint32_t idx = (y * width + x) * 3;	if((idx+2)>=sizeMap){return;}
	bitMap[idx]   = (color>>16)&0xFF;	//--R
	bitMap[idx+1] = (color>>8) &0xFF;	//--G
	bitMap[idx+2] =  color     &0xFF;	//--B
};
//=================================================================================================

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
// 							  		12.Очистка/заполнение поля
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//=================================================================================================
// 							  	12.1.Универсальная выборка цвета по fill
//=================================================================================================
void RT_HW_OLED_Device::clear(uint8_t id, uint8_t fill){clearColor(id,pickColor(fill));};
//=================================================================================================
// 								12.2.Очистка явным цветом (универсальная)
//=================================================================================================
void RT_HW_OLED_Device::clearColor(uint8_t id,uint32_t color){
    if(typeBpp==RT_HW_OLED_TYPE_BPP_MONO)   {clearMono  (id,(uint8_t)color);   return;}
    if(typeBpp==RT_HW_OLED_TYPE_BPP_GRAY)   {clearGray  (id,(uint8_t)color);   return;}
    if(typeBpp==RT_HW_OLED_TYPE_BPP_RGB332) {clearRGB332(id,(uint8_t)color);   return;}
    if(typeBpp==RT_HW_OLED_TYPE_BPP_RGB565) {clearRGB565(id,(uint16_t)color);  return;}
    if(typeBpp==RT_HW_OLED_TYPE_BPP_RGB888) {clearRGB888(id,(uint32_t)color);  return;}
}
//=================================================================================================
// 									11.3.Очистка/заполнение MONO (1 бит на пиксель)		 		
//=================================================================================================
void RT_HW_OLED_Device::clearMono(uint8_t id,uint8_t color){
    color = (color ? 1 : 0);
    if(id==0){for(uint32_t i=0; i<sizeMap; i++){bitMap[i]= (color?0xFF:0x00);} return;}
    if(!checkField(id)){return;}
    RT_HW_OLED_Field &f=fields[id];
    for(int16_t y=f.y;y<f.y+f.h && y<height;y++){for(int16_t x=f.x;x<f.x+f.w && x<width;x++){dotMono(x,y,color);}}
}
//=================================================================================================
// 									11.4.Очистка/заполнение GRAY (4 бита на пиксель)		 		
//=================================================================================================
void RT_HW_OLED_Device::clearGray(uint8_t id,uint8_t color){
    if(color>0x0F){color=0x0F;} 
    if(id==0){uint8_t v=(uint8_t)((color<<4)|color); for(uint32_t i=0;i<sizeMap;i++){bitMap[i]=v;} return;}
    RT_HW_OLED_Field &f=fields[id];
    for(int16_t y=f.y; y<f.y+f.h; y++) {for(int16_t x=f.x; x<f.x+f.w; x++){dotGray(x,y,color);}}
};
//=================================================================================================
// 									11.5.Очистка/заполнение RGB332	(1 байт на пиксель) 		
//=================================================================================================
void RT_HW_OLED_Device::clearRGB332(uint8_t id, uint8_t color){
    if(id==0){for(uint32_t i=0;i<sizeMap;i+=2){bitMap[i]  =(uint8_t)(color>>8); bitMap[i+1]=(uint8_t)(color&0xFF);} return;}
    RT_HW_OLED_Field &f=fields[id];
    for(int16_t y=f.y; y<f.y+f.h; y++){ for(int16_t x=f.x; x<f.x+f.w; x++){ dotRGB332(x,y,color);}}
};
//=================================================================================================
// 									11.6.Очистка/заполнение RGB565	(2 байт на пиксель) 		
//=================================================================================================
void RT_HW_OLED_Device::clearRGB565(uint8_t id,uint16_t color){   
	if(id==0){for(uint32_t i=0; i<sizeMap; i+=2){bitMap[i]=color>>8; bitMap[i+1]=color&0xFF;} return;}
    RT_HW_OLED_Field &f=fields[id];
    for(int16_t y=f.y; y<f.y+f.h; y++){ for(int16_t x=f.x; x<f.x+f.w; x++){dotRGB565(x,y,color);}}
};
//=================================================================================================
// 									11.7.Очистка/заполнение RGB888	(3 байт на пиксель) 		
//=================================================================================================
void RT_HW_OLED_Device::clearRGB888(uint8_t id,uint32_t color){
    if(color>0x0FFFFFF){color=0x0FFFFFF;}    
	if(id==0){for(uint32_t i=0;i<sizeMap;i+=3) {bitMap[i]=color>>16; bitMap[i+1]=(color>>8)&0xFF; bitMap[i+2]=color&0xFF;} return;}
    RT_HW_OLED_Field &f=fields[id];
    for(int16_t y=f.y; y<f.y+f.h; y++) {for(int16_t x=f.x; x<f.x+f.w; x++){dotRGB888(x,y,color);}}
};
//=================================================================================================

