#include "RT_HW_OLED.h"
//#include "RT_HW_CONSOLE.h"
//=================================================================================================
//                Инициализация ST7735 (SPI)
//=================================================================================================
/*
void RT_HW_OLED_Device::initDev_ST7735(){
    // программный сброс
    if(pinRST){digitalWrite(pinRST,LOW); delay(50); digitalWrite(pinRST,HIGH); delay(120);}

    // базовый init-последовательность ST7735 (короткая версия)
    wrCmd1(0x01); delay(150); // SWRESET
    wrCmd1(0x11); delay(150); // SLPOUT
    wrCmd1(0x3A); wrData1(0x05); // COLMOD=16-bit
    wrCmd1(0x36); wrData1(0x00); // MADCTL = default
    wrCmd1(0x29); // DISPON
}
*/
//=================================================================================================
//									7.2.SSD1306 (i2c,SPI)
//struct RT_HW_OLED_PHASE{uint8_t step=0, work=0, point; uint16_t size; uint32_t start;};
//=================================================================================================
uint8_t RT_HW_OLED_Device::initDev_ST7735(){
	auto& base=RT_HW_Base;	
//-------------------------------------------------------------------------------------------------
	if(phInitDev.step==200){if(!base.timeDelay(phInitDev.start, phInitDev.work, phInitDev.size)){return 0;} phInitDev.step=phInitDev.point;}
//-------------------------------------------------------------------------------------------------
	if(phInitDev.step==0)  	{				phInitDev.step=200; phInitDev.size=120;  phInitDev.point=10; return 0;}
	if(phInitDev.step==10)	{wrCmd1(0x01); 	phInitDev.step=200; phInitDev.size=150;  phInitDev.point=20; return 0;}	//--Soft Reset$
	if(phInitDev.step==20)	{wrCmd1(0x11); 	phInitDev.step=200; phInitDev.size=150;  phInitDev.point=30; return 0;}	//--SLPOUT;
//-------------------------------------------------------------------------------------------------
	if(phInitDev.step==30)  {
		wrCmd1(0x3A); wrData1(0x05); 			//--COLMOD =16-bit;
		wrCmd1(0x36); wrData1(0x00); 			//--MADCTL =default
		wrCmd1(0x29); 							//--DISPON;
		phInitDev.step=0;
		return 1;
	}	
//-------------------------------------------------------------------------------------------------
	return 0;
//-------------------------------------------------------------------------------------------------
};
