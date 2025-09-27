//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//							Библиотека для дисплеев типа (OLED)
//		Адаптирована для использования в системе визуального проектирования FLProg
//		Исследуется возможность адаптации для других типов графических дисплеев(ЖКИ,TFT и др).
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef RT_HW_OLED_DEBUG_H
#define RT_HW_OLED_DEBUG_H
	#include "RT_HW_OLED.h"
	#include "RT_HW_CONSOLE.h"                //--Библиотека для работы с консолью(вывод в монитор порта);	
//------------------------------------------- DEBUG -----------------------------------------------



//=================================================================================================
//										Вывод тестовых параметров
//=================================================================================================
void RT_HW_OLED_DEBUG_outParam(uint8_t num){
    auto& cns  = RT_HW_console;  (void)cns;              
	auto& oled = RT_HW_oled;     (void)oled;	
    auto& d    =*oled.dev[num];  (void)d;
//-------------------------------------------------------------------------------------------------
	if(!oled.checkDev(num))		{return;}
	if(d.debug!=0)				{return;}
	if(!cns.getOk())			{return;}
	if(d.customBus<2)			{return;}
	d.debug=1;
	String str; uint8_t v, szHead=0;
//-------------------------------------------------------------------------------------------------
//									Вывод заголовка параметров
//-------------------------------------------------------------------------------------------------
	v=d.numDev; 
	str=String(F("Dev N"))+String(v)+String(':');
	szHead=str.length();
	cns.outTest(str,'~');
//--------------------------------------------------------------------------------------------------	
//									Вывод параметров 1
//--------------------------------------------------------------------------------------------------
	v=d.typeDev;	
	str=String("num=") + String(num)+ String(" Dev=");		
	if(v==RT_HW_OLED_TYPE_DEV_NO)     	{str+=String("no Name");}
	if(v==RT_HW_OLED_TYPE_DEV_SSD1306)	{str+=String("SSD1306");}
	if(v==RT_HW_OLED_TYPE_DEV_SSD1309)	{str+=String("SSD1309");}
	if(v==RT_HW_OLED_TYPE_DEV_SSD1312)	{str+=String("SSD1312");}
	if(v==RT_HW_OLED_TYPE_DEV_SSD1315)	{str+=String("SSD1315");}		
	if(v==RT_HW_OLED_TYPE_DEV_SSD1322)	{str+=String("SSD1322");}	
	if(v==RT_HW_OLED_TYPE_DEV_SH1106)	{str+=String("SH1106");}	
	if(v==RT_HW_OLED_TYPE_DEV_CH1107)	{str+=String("CH1107");}
	if(v==RT_HW_OLED_TYPE_DEV_CH1115)	{str+=String("CH1115");}	
	if(v==RT_HW_OLED_TYPE_DEV_ST7565) 	{str+=String("ST7565");}
	if(v==RT_HW_OLED_TYPE_DEV_ST7567S) 	{str+=String("ST7567S");}

	if(v==RT_HW_OLED_TYPE_DEV_ST7735) 	{str+=String("ST7735");}		
	str+=String('/')+String(v) + String(";");
	cns.outTest(str,'~');
	//---------------------------------------------------------------------------------------------	
	v=d.typeBus;
	str=String(" Bus=");			
	if(v==RT_HW_OLED_TYPE_BUS_NO)  		{str+=String("no");}
	if(v==RT_HW_OLED_TYPE_BUS_I2C)		{str+=String("i2c");}
	if(v==RT_HW_OLED_TYPE_BUS_SPI)		{str+=String("SPI");}
	if(v==RT_HW_OLED_TYPE_BUS_SPN)		{str+=String("SPN");}
	if(v==RT_HW_OLED_TYPE_BUS_BUS8)		{str+=String("BUS8");}
	if(v==RT_HW_OLED_TYPE_BUS_BUS4)		{str+=String("BUS4");}		
	str+=String('/')+String(v) + String(";");	
	cns.outTest(str,'~');	
	//---------------------------------------------------------------------------------------------			
	v=d.typeAddr;	
	str=String(" Addr=");
	if(v==RT_HW_OLED_TYPE_ADDR_NO)   	{str+=String("no");}
	if(v==RT_HW_OLED_TYPE_ADDR_H)	    {str+=String("horz");}
	if(v==RT_HW_OLED_TYPE_ADDR_V)		{str+=String("vert");}
	if(v==RT_HW_OLED_TYPE_ADDR_P)		{str+=String("page");}	
	str+=String('/')+String(v) + String(";");
	cns.outTest(str,'~');
	//---------------------------------------------------------------------------------------------			
	v=d.typeAddrMode;	
	str=String(" Mode=");
	if(v==RT_HW_OLED_TYPE_ADDRMODE_NO)  {str+=String("no");}
	if(v==RT_HW_OLED_TYPE_ADDRMODE_H)	{str+=String("horz");}
	if(v==RT_HW_OLED_TYPE_ADDRMODE_V)	{str+=String("vert");}
	if(v==RT_HW_OLED_TYPE_ADDRMODE_P)	{str+=String("page");}	
	str+=String('/')+String(v) + String(";");
	cns.outTest(str,'~');	
	//---------------------------------------------------------------------------------------------			
	v=d.typeRotate;	
	str=String(" rotate=");
	if(v==RT_HW_OLED_TYPE_ROTATE_NO)	{str+=String("no");}
	if(v==RT_HW_OLED_TYPE_ROTATE_90)	{str+=String("90");}
	if(v==RT_HW_OLED_TYPE_ROTATE_180)	{str+=String("180");}
	if(v==RT_HW_OLED_TYPE_ROTATE_270)	{str+=String("270");}	
	str+=String('/')+String(v) + String(";");
	cns.outTest(str,'~');
	//---------------------------------------------------------------------------------------------				
	v=d.typeBpp;	
	str=String(" bpp=");
	if(v==RT_HW_OLED_TYPE_BPP_NO)   	{str+=String("no");}
	if(v==RT_HW_OLED_TYPE_BPP_MONO)		{str+=String("Mono");}
	if(v==RT_HW_OLED_TYPE_BPP_GRAY)		{str+=String("Gray");}
	if(v==RT_HW_OLED_TYPE_BPP_RGB332)	{str+=String("RGB332");}
	if(v==RT_HW_OLED_TYPE_BPP_RGB565)	{str+=String("RGB565");}
	if(v==RT_HW_OLED_TYPE_BPP_RGB888)	{str+=String("RGB888");}		
	str+=String('/')+String(v) + String(";");	
	cns.outTest(str,'~');	
	//---------------------------------------------------------------------------------------------				
	v=d.typeWin;	
	str=String(" win=");
	if(v==RT_HW_OLED_TYPE_WIN_NO)   	{str+=String("no");}
	if(v==RT_HW_OLED_TYPE_WIN_2122)		{str+=String("2122");}
	if(v==RT_HW_OLED_TYPE_WIN_PAGE)		{str+=String("PAGE");}
	if(v==RT_HW_OLED_TYPE_WIN_ST7735)	{str+=String("ST7735");}			
	str+=String('/')+String(v) + String(";");	
	cns.outTest(str,'~');	


	cns.outCR();
//-------------------------------------------------------------------------------------------------	
//									Вывод параметров 2
//-------------------------------------------------------------------------------------------------	
	cns.outBlank(szHead); 
	str=String("w=")+String(d.width) + String("; h=") + String(d.height) +
		String("; gW=")+String(d.gramWidth) + String("; gH=") + String(d.gramHeight) +	
		String("; sizeMap=") + String(d.sizeMap) + String("; sizePacket=") + String(d.sizePacket) + String(';');	
	str+=String(" qntDev=")	 + String(oled.usedDev) + String(";"); 	
	str+=String(" qntField=")+ String(d.qntField) + String(";"); 	
		str+=String(" customBus=")+String(d.customBus) + String(";"); 	
	cns.outTest(str,'~');
	cns.outCR()	;	
//-------------------------------------------------------------------------------------------------	
//									Вывод параметров 3
//-------------------------------------------------------------------------------------------------					
	cns.outBlank(szHead); 		
	str =("offSetX=")   +String(d.offSetX)   + String(';');	
	str+=(" offSetY=")  +String(d.offSetY)   + String(';');	
	str+=(" startLine=")+String(d.startLine) + String(';');		
	str+=(" contrast->Raw1,Raw2=")+String(d.contrast) + String(',')+
	      String(d.contrastRaw1)  + String(',')       + String(d.contrastRaw2) + String(';');
	cns.outTest(str,'~');
	cns.outCR();										   
//-------------------------------------------------------------------------------------------------	
//									Вывод параметров интерфейса
//-------------------------------------------------------------------------------------------------	
	cns.outBlank(szHead); 	
	if(d.typeBus!=RT_HW_OLED_TYPE_BUS_NO){cns.outVar(d.bus->getStrParamBus(),';');}
	str=String(" timeLowRST=")+String(d.timeLowRST)+String(" timeHighRST=")+String(d.timeHighRST)+String(';');
	cns.outTest(str,'L');	
//-------------------------------------------------------------------------------------------------
	cns.outLine('+');
};
//=================================================================================================
#endif	