#include "RT_HW_OLED.h"
//=================================================================================================
//                                ST7735 (SPI, 128x160, RGB565)
//=================================================================================================
void RT_HW_OLED_Device::setParamDev_ST7735(uint8_t _num, uint8_t _numDev){  
    numDev       = _numDev;
    typeDev      = RT_HW_OLED_TYPE_DEV_ST7735;
    typeBus      = RT_HW_OLED_TYPE_BUS_SPI;
    typeAddr     = RT_HW_OLED_TYPE_ADDR_V;
    typeAddrMode = RT_HW_OLED_TYPE_ADDRMODE_V;
    typeRotate   = RT_HW_OLED_TYPE_ROTATE_0;
    typeBpp      = RT_HW_OLED_TYPE_BPP_RGB565;
    typeWin      = RT_HW_OLED_TYPE_WIN_ST7735;

    width        = 128;
    height       = 160;
    gramWidth    = 128;
    gramHeight   = 160;
	timeLowRST	 = 120;
	timeHighRST	 = 50;
    sizePacket   = 120;
    if(typeBus==RT_HW_OLED_TYPE_BUS_SPI){sizePacket=240;}

    allocBuff();  //-- создаём буфер (используем твой стандартный метод)
}
//=================================================================================================