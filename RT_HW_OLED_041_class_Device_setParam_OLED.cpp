#include "RT_HW_OLED.h"
//=================================================================================================
//								SSD1306 (i2c, SPI)
//=================================================================================================	
void RT_HW_OLED_Device::setParamDev_SSD1306(uint8_t _num, uint8_t _numDev){	    
	num			=_num;
	numDev    	=_numDev;
	typeDev 	=RT_HW_OLED_TYPE_DEV_SSD1306; 
	typeAddr  	=RT_HW_OLED_TYPE_ADDR_P;   
	typeAddrMode=RT_HW_OLED_TYPE_ADDRMODE_H;   
	typeRotate	=RT_HW_OLED_TYPE_ROTATE_0;
	typeBpp   	=RT_HW_OLED_TYPE_BPP_MONO;  
	typeWin  	=RT_HW_OLED_TYPE_WIN_2122;  		
	width     	=128;
	height     	=64; 
    gramWidth   =128;              	//--явный GRAM=128;		
    gramHeight  =64;              	//--явный GRAM=64;
	sizePacket	=30;
	if(typeBus==RT_HW_OLED_TYPE_BUS_SPI){sizePacket=120;}
	allocBuff();	//--Cоздание физического буфера и массива указателей(настраиваемый параметр);		
};	
//=================================================================================================
//								SSD1309
//=================================================================================================
void RT_HW_OLED_Device::setParamDev_SSD1309(uint8_t _num, uint8_t _numDev){	  
	num			=_num;
	numDev    	=_numDev;
	typeDev 	=RT_HW_OLED_TYPE_DEV_SSD1309; 
	typeAddr  	=RT_HW_OLED_TYPE_ADDR_P;   
	typeAddrMode=RT_HW_OLED_TYPE_ADDRMODE_H;   
	typeRotate	=RT_HW_OLED_TYPE_ROTATE_0;
	typeBpp   	=RT_HW_OLED_TYPE_BPP_MONO;  
	typeWin  	=RT_HW_OLED_TYPE_WIN_2122;  		
	width     	=128;
	height     	=64; 
    gramWidth   =128;              	//--явный GRAM=128;		
    gramHeight  =64;              	//--явный GRAM=64;
	sizePacket	=30;
	if(typeBus==RT_HW_OLED_TYPE_BUS_SPI){sizePacket=120;}
	allocBuff();	//--Cоздание физического буфера и массива указателей(настраиваемый параметр);			
};		
//=================================================================================================
//								SSD1312
//=================================================================================================
void RT_HW_OLED_Device::setParamDev_SSD1312(uint8_t _num, uint8_t _numDev){	  
	num			=_num;
	numDev    	=_numDev;
	typeDev 	=RT_HW_OLED_TYPE_DEV_SSD1312; 
	typeAddr  	=RT_HW_OLED_TYPE_ADDR_P;   
	typeAddrMode=RT_HW_OLED_TYPE_ADDRMODE_H;   
	typeRotate	=RT_HW_OLED_TYPE_ROTATE_0;
	typeBpp   	=RT_HW_OLED_TYPE_BPP_MONO;  
	typeWin  	=RT_HW_OLED_TYPE_WIN_2122;  		
	width     	=128;
	height     	=64; 
    gramWidth   =128;              	//--явный GRAM=128;		
    gramHeight  =64;              	//--явный GRAM=64;
	sizePacket	=30;
	if(typeBus==RT_HW_OLED_TYPE_BUS_SPI){sizePacket=120;}
	allocBuff();	//--Cоздание физического буфера и массива указателей(настраиваемый параметр);			
};
//=================================================================================================
//								SSD1315
//=================================================================================================
void RT_HW_OLED_Device::setParamDev_SSD1315(uint8_t _num, uint8_t _numDev){	  
	num			=_num;
	numDev    	=_numDev;
	typeDev 	=RT_HW_OLED_TYPE_DEV_SSD1315; 
	typeAddr  	=RT_HW_OLED_TYPE_ADDR_P;   
	typeAddrMode=RT_HW_OLED_TYPE_ADDRMODE_H;   
	typeRotate	=RT_HW_OLED_TYPE_ROTATE_0;
	typeBpp   	=RT_HW_OLED_TYPE_BPP_MONO;  
	typeWin  	=RT_HW_OLED_TYPE_WIN_2122;  		
	width     	=128;
	height     	=64; 
    gramWidth   =128;              	//--явный GRAM=128;		
    gramHeight  =64;              	//--явный GRAM=64;
	sizePacket	=30;
	if(typeBus==RT_HW_OLED_TYPE_BUS_SPI){sizePacket=120;}
	allocBuff();	//--Cоздание физического буфера и массива указателей(настраиваемый параметр);			
};	
//=================================================================================================
//								SH1106
//=================================================================================================
void RT_HW_OLED_Device::setParamDev_SH1106(uint8_t _num, uint8_t _numDev){	  
	num			=_num;
	numDev    	=_numDev;
	typeDev 	=RT_HW_OLED_TYPE_DEV_SH1106; 
	typeAddr  	=RT_HW_OLED_TYPE_ADDR_P;   
	typeAddrMode=RT_HW_OLED_TYPE_ADDRMODE_P;   
	typeRotate	=RT_HW_OLED_TYPE_ROTATE_0;
	typeBpp   	=RT_HW_OLED_TYPE_BPP_MONO;  
	typeWin  	=RT_HW_OLED_TYPE_WIN_PAGE;  		
	width     	=128;
	height     	=64; 
    gramWidth   =128;              	//--явный GRAM=128;		
    gramHeight  =64;              	//--явный GRAM=64;
	sizePacket	=30;
	if(typeBus==RT_HW_OLED_TYPE_BUS_SPI){sizePacket=120;}
	allocBuff();	//--Cоздание физического буфера и массива указателей(настраиваемый параметр);			
};	

//=================================================================================================
//								СH1107
//=================================================================================================
void RT_HW_OLED_Device::setParamDev_CH1107(uint8_t _num, uint8_t _numDev){	  
	num			=_num;
	numDev    	=_numDev;
	typeDev 	=RT_HW_OLED_TYPE_DEV_CH1107; 
	typeAddr  	=RT_HW_OLED_TYPE_ADDR_P;   
	typeAddrMode=RT_HW_OLED_TYPE_ADDRMODE_P;   
	typeRotate	=RT_HW_OLED_TYPE_ROTATE_0;
	typeBpp   	=RT_HW_OLED_TYPE_BPP_MONO;  
	typeWin  	=RT_HW_OLED_TYPE_WIN_PAGE;  		
	width     	=128;
	height     	=64; 
    gramWidth   =128;              	//--явный GRAM=128;		
    gramHeight  =64;              	//--явный GRAM=64;
	sizePacket	=30;
	if(typeBus==RT_HW_OLED_TYPE_BUS_SPI){sizePacket=120;}
	allocBuff();	//--Cоздание физического буфера и массива указателей(настраиваемый параметр);			
};		
//=================================================================================================
//								СH1115
//=================================================================================================
void RT_HW_OLED_Device::setParamDev_CH1115(uint8_t _num, uint8_t _numDev){	  
	num			=_num;
	numDev    	=_numDev;
	typeDev 	=RT_HW_OLED_TYPE_DEV_CH1115; 
	typeAddr  	=RT_HW_OLED_TYPE_ADDR_P;   
	typeAddrMode=RT_HW_OLED_TYPE_ADDRMODE_P;   
	typeRotate	=RT_HW_OLED_TYPE_ROTATE_0;
	typeBpp   	=RT_HW_OLED_TYPE_BPP_MONO;  
	typeWin  	=RT_HW_OLED_TYPE_WIN_PAGE;  		
	width     	=128;
	height     	=64; 
    gramWidth   =128;              	//--явный GRAM=128;		
    gramHeight  =64;              	//--явный GRAM=64;
	sizePacket	=30;
	if(typeBus==RT_HW_OLED_TYPE_BUS_SPI){sizePacket=120;}
	allocBuff();	//--Cоздание физического буфера и массива указателей(настраиваемый параметр);			
};			
//=================================================================================================
//								SSD1322 (SPI)
//=================================================================================================
void RT_HW_OLED_Device::setParamDev_SSD1322(uint8_t _num, uint8_t _numDev){	  
	numDev    	=_numDev;
	typeDev 	=RT_HW_OLED_TYPE_DEV_SSD1322; 
	typeAddr  	=RT_HW_OLED_TYPE_ADDR_V;   
	typeAddrMode=RT_HW_OLED_TYPE_ADDRMODE_V;   
	typeRotate	=RT_HW_OLED_TYPE_ROTATE_0;
	typeBpp   	=RT_HW_OLED_TYPE_BPP_GRAY;  
	typeWin  	=RT_HW_OLED_TYPE_WIN_1322;  		
	width     	=256;
	height     	=64; 
    gramWidth   =128;              	//--явный GRAM=128;		
    gramHeight  =64;              	//--явный GRAM=64;
	sizePacket	=30;
	if(typeBus==RT_HW_OLED_TYPE_BUS_SPI){sizePacket=120;}
	allocBuff();	//--Cоздание физического буфера и массива указателей(настраиваемый параметр);			
};		
//=================================================================================================
//								ST7565 (SPI)
//=================================================================================================
void RT_HW_OLED_Device::setParamDev_ST7565(uint8_t _num, uint8_t _numDev){	  
	num			=_num;
	numDev    	=_numDev;
	typeDev 	=RT_HW_OLED_TYPE_DEV_ST7565; 
	typeAddr  	=RT_HW_OLED_TYPE_ADDR_P;   
	typeAddrMode=RT_HW_OLED_TYPE_ADDRMODE_P;   
	typeRotate	=RT_HW_OLED_TYPE_ROTATE_0;
	typeBpp   	=RT_HW_OLED_TYPE_BPP_MONO;  
	typeWin  	=RT_HW_OLED_TYPE_WIN_PAGE;  		
	width     	=128;
	height     	=64; 
    gramWidth   =128;              	//--явный GRAM=128;		
    gramHeight  =64;              	//--явный GRAM=64;
	sizePacket	=30;
	if(typeBus==RT_HW_OLED_TYPE_BUS_SPI){sizePacket=120;}
	allocBuff();	//--Cоздание физического буфера и массива указателей(настраиваемый параметр);			
};		
//=================================================================================================
//								ST7567S (i2c)
//=================================================================================================
void RT_HW_OLED_Device::setParamDev_ST7567S(uint8_t _num, uint8_t _numDev){	  
	num			=_num;
	numDev    	=_numDev;
	typeDev 	=RT_HW_OLED_TYPE_DEV_ST7567S; 
	typeAddr  	=RT_HW_OLED_TYPE_ADDR_P;   
	typeAddrMode=RT_HW_OLED_TYPE_ADDRMODE_P;   
	typeRotate	=RT_HW_OLED_TYPE_ROTATE_0;
	typeBpp   	=RT_HW_OLED_TYPE_BPP_MONO;  
	typeWin  	=RT_HW_OLED_TYPE_WIN_PAGE;  		
	width     	=128;
	height     	=64; 
    gramWidth   =128;              	//--явный GRAM=128;		
    gramHeight  =64;              	//--явный GRAM=64;
	sizePacket	=30;
	if(typeBus==RT_HW_OLED_TYPE_BUS_SPI){sizePacket=120;}
	allocBuff();	//--Cоздание физического буфера и массива указателей(настраиваемый параметр);			
};	
//=================================================================================================
//							Универсальная установка параметров
//=================================================================================================
void RT_HW_OLED_Device::setParamDev(uint8_t  _num, uint8_t _numDev,	  
						            uint8_t  _typeDev,	  uint8_t  _typeAddr, uint8_t  _typeAddrMode, 
							        uint8_t  _typeRotate, uint8_t  _typeBpp,  uint8_t  _typeWin,
							        uint16_t _width,      uint16_t _height,   uint16_t _sizePacket){
//-------------------------------------------------------------------------------------------------
	num			=_num;
	numDev    	=_numDev;
	typeDev 	=_typeDev; 
	typeAddr  	=_typeAddr;   
	typeAddrMode=_typeAddrMode;   
	typeRotate	=_typeRotate;
	typeBpp   	=_typeBpp;  
	typeWin  	=_typeWin;  		
	width     	=_width;
	height     	=_height; 
    gramWidth   =_width;              	//--явный GRAM=128;		
    gramHeight  =_height;              	//--явный GRAM=64;
	sizePacket	=_sizePacket;
	if(typeBus==RT_HW_OLED_TYPE_BUS_SPI){sizePacket=120;}
	allocBuff();	//--Cоздание физического буфера и массива указателей(настраиваемый параметр);			
};	
//=================================================================================================