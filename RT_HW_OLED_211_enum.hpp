//-------------------------------------------------------------------------------------------------
//  										ПЕРЕЧИСЛЕНИЯ
//-------------------------------------------------------------------------------------------------
enum RT_HW_OLED_TYPE_DEV : 			uint8_t {
     RT_HW_OLED_TYPE_DEV_NO 		= 0,	
 
     RT_HW_OLED_TYPE_DEV_SSD1306 	=  1, 	 
     RT_HW_OLED_TYPE_DEV_SSD1309 	= 2,	
     RT_HW_OLED_TYPE_DEV_SSD1312 	= 3, 
     RT_HW_OLED_TYPE_DEV_SSD1315 	= 4,  
	 RT_HW_OLED_TYPE_DEV_SSD1322 	= 5,	 
     RT_HW_OLED_TYPE_DEV_SH1106 	= 10,	 
     RT_HW_OLED_TYPE_DEV_CH1107 	= 11,
     RT_HW_OLED_TYPE_DEV_CH1115 	= 12,	
	 RT_HW_OLED_TYPE_DEV_ST7735  	= 20,  //--TFT
	 RT_HW_OLED_TYPE_DEV_ST7565  	= 81,
	 RT_HW_OLED_TYPE_DEV_ST7567S  	= 82,	 
     RT_HW_OLED_TYPE_DEV_ST7920  	= 82,	// и т.п. 
};
//-------------------------------------------------------------------------------------------------
enum RT_HW_OLED_TYPE_BPP : 			uint8_t {
     RT_HW_OLED_TYPE_BPP_NO			= 0,
     RT_HW_OLED_TYPE_BPP_MONO 		= 1,	
     RT_HW_OLED_TYPE_BPP_GRAY 		= 4,
     RT_HW_OLED_TYPE_BPP_RGB332 	= 8,
     RT_HW_OLED_TYPE_BPP_RGB565 	= 16,	
     RT_HW_OLED_TYPE_BPP_RGB888 	= 24		 
};
//-------------------------------------------------------------------------------------------------
enum RT_HW_OLED_TYPE_BUS : 		uint8_t {
     RT_HW_OLED_TYPE_BUS_NO 		= 0,	
     RT_HW_OLED_TYPE_BUS_I2C   	= 10,
     RT_HW_OLED_TYPE_BUS_SPI   	= 20,
     RT_HW_OLED_TYPE_BUS_SPN   	= 30,
     RT_HW_OLED_TYPE_BUS_BUS8  	= 40,
	 RT_HW_OLED_TYPE_BUS_BUS4  	= 41	// и т.п.
};
//-------------------------------------------------------------------------------------------------
enum RT_HW_OLED_TYPE_ADDR :			uint8_t {
	 RT_HW_OLED_TYPE_ADDR_NO		= 0,
	 RT_HW_OLED_TYPE_ADDR_H     	= 1,		//--Горизотальная адресация;
	 RT_HW_OLED_TYPE_ADDR_V			= 2, 		//--Вертикальная адресация;
	 RT_HW_OLED_TYPE_ADDR_P  		= 3			//--Постраничная адресация;
};
//-------------------------------------------------------------------------------------------------
enum RT_HW_OLED_TYPE_ADDRMODE :		uint8_t {
	 RT_HW_OLED_TYPE_ADDRMODE_NO	= 0,
	 RT_HW_OLED_TYPE_ADDRMODE_H     = 1,		//--Горизотальная адресация;
	 RT_HW_OLED_TYPE_ADDRMODE_V		= 2, 		//--Вертикальная адресация;
	 RT_HW_OLED_TYPE_ADDRMODE_P  	= 3			//--Постраничная адресация;
};
//-------------------------------------------------------------------------------------------------
enum RT_HW_OLED_TYPE_RORATE : 		uint8_t {
	 RT_HW_OLED_TYPE_ROTATE_NO		= 0,		//--Без поворота;
	 RT_HW_OLED_TYPE_ROTATE_0		= 0,		//--Поворот   0 градусов;	 
	 RT_HW_OLED_TYPE_ROTATE_90  	= 1,		//--Поворот  90 градусов;
	 RT_HW_OLED_TYPE_ROTATE_180		= 2, 		//--Поворот 180 градусов;
	 RT_HW_OLED_TYPE_ROTATE_270 	= 3			//--Поворот 270 градусов;
};
//-------------------------------------------------------------------------------------------------
enum RT_HW_OLED_TYPE_WIN : 		    uint8_t { 	//--алгоритма выбора окна
	 RT_HW_OLED_TYPE_WIN_NO			= 0,		//--не определен;
	 RT_HW_OLED_TYPE_WIN_2122		= 1,		//--использовать 0x21 (Columns), 0x22 (Pages) (SSD1306/1309/1312/1315/1322);
	 RT_HW_OLED_TYPE_WIN_PAGE    	= 2,		//--B0+page, затем 0x10|(col>>4), 0x00|(col&0x0F) (ST7565,SH1106/CH1115);	 
	 RT_HW_OLED_TYPE_WIN_1322    	= 3,			//--Cmd=0x15, Data=0x1C,0x5B; Cmd=0x07, Data=y,y; Cmd=0x5C, DataN(line,128);
	 RT_HW_OLED_TYPE_WIN_ST7735    	= 4			//--Cmd=0x15, Data=0x1C,0x5B; Cmd=0x07, Data=y,y; Cmd=0x5C, DataN(line,128);	 
};
//-------------------------------------------------------------------------------------------------
enum RT_HW_OLED_FILL : 				uint8_t {
     RT_HW_OLED_FILL_NO     		= 100, 		//--Без заполнения;
     RT_HW_OLED_FILL_OFF     		= 0, 		//--Чистим:         цвет = bkColor;
     RT_HW_OLED_FILL_ON       		= 1, 		//--Заполняем:      цвет = fgColor;
     RT_HW_OLED_FILL_BORDERS  		= 2, 		//--Только границы: цвет = fgColor;
     RT_HW_OLED_FILL_BLACK    		= 3,  		//--Абсолютный чёрный;
     RT_HW_OLED_FILL_WHITE    		= 4,  		//--Абсолютный белый/максимум;	
     RT_HW_OLED_FILL_FG    			= 5,   		//--Перо  фигуры (контур);
     RT_HW_OLED_FILL_BG    			= 6,  		//--Кисть фигуры (заполнение);
     RT_HW_OLED_FILL_BK    			= 7,  		//--Фон   поля;	 
};
//--------------------------------------------------------------------------------------------------
enum RT_HW_OLED_ARC_QUAD : uint8_t {
    RT_HW_OLED_ARC_0_90   			= 0,  		//--Четверть справа сверху;
    RT_HW_OLED_ARC_90_180 			= 1,  		//--Четверть слева  сверху;
    RT_HW_OLED_ARC_180_270			= 2,  		//--Четверть слева  снизу;
    RT_HW_OLED_ARC_270_360			= 3   		//--Четверть справа снизу;
};
//=================================================================================================
//     СТИЛИ ПОЛЕЙ (typeField) — определяют типы полей
//=================================================================================================
enum RT_HW_OLED_TYPE_FIELD : 		uint8_t {
	 RT_HW_OLED_TYPE_FIELD_NONE    	= 0,		//--Не определено;
	 RT_HW_OLED_TYPE_FIELD_TEXT	 	= 1, 		//--Текст;
	 RT_HW_OLED_TYPE_FIELD_FIGURE  	= 2,		//--Геометрическая фигура;
	 RT_HW_OLED_TYPE_FIELD_ICON  	= 3,		//--Иконка;	 
	 RT_HW_OLED_TYPE_FIELD_DRIVE  	= 4,		//--Анимация;	 
	 RT_HW_OLED_TYPE_FIELD_GRAFIC  	= 5,		//--Графики;	 	 
	 RT_HW_OLED_TYPE_FIELD_CUSTOM  	= 9			//--Кастомный;	 	 
};
//=================================================================================================
//     СТИЛИ ВЫВОДА ПОЛЯ (typeOut) — определяют форму, заливку, контур и т.д.
//=================================================================================================
enum RT_HW_OLED_TYPE_STYLE : uint8_t {
	 RT_HW_OLED_TYPE_STYLE_NONE         = 0,  //-- Без оформления (или не задано)	
	//-------------------------- Контур (рамка, линия) --------------------------------------------
	 RT_HW_OLED_TYPE_STYLE_FRAME        = 1,  //-- Рамка (только контур)
	 RT_HW_OLED_TYPE_STYLE_LINE         = 2,  //-- Линия (для выделения)	
	//------------------------------ Заливка ------------------------------------------------------
	RT_HW_OLED_TYPE_STYLE_FILL         = 3,  //-- Заливка полностью (без контура)
	RT_HW_OLED_TYPE_STYLE_FILL_FRAME   = 4,  //-- Заливка + рамка
	//------------------------------ Фигуры -------------------------------------------------------
	RT_HW_OLED_TYPE_STYLE_CIRCLE       = 5,  //-- Окружность (контур)
	RT_HW_OLED_TYPE_STYLE_CIRCLE_FILL  = 6,  //-- Окружность (заливка)
	RT_HW_OLED_TYPE_STYLE_DIAMOND      = 7,  //-- Ромб (контур)
	RT_HW_OLED_TYPE_STYLE_DIAMOND_FILL = 8,  //-- Ромб (заливка)
	RT_HW_OLED_TYPE_STYLE_TRIANGLE     = 9,  //-- Треугольник (контур)
	RT_HW_OLED_TYPE_STYLE_TRIANGLE_FILL = 10,//-- Треугольник (заливка)	
	//------------------------------ Специальные стили ---------------------------------------------
	RT_HW_OLED_TYPE_STYLE_ICON         = 11, //-- Иконка (bitmap)
	RT_HW_OLED_TYPE_STYLE_BAR          = 12, //-- Прогресс-бар / шкала	
	//-------------------- В перспективе: стили с оттенками (для SSD1322) --------------------------
	RT_HW_OLED_TYPE_STYLE_GRAY_1       = 13, //-- Серый (яркость 1)
	RT_HW_OLED_TYPE_STYLE_GRAY_2       = 14, //-- Серый (яркость 2)
	RT_HW_OLED_TYPE_STYLE_GRAY_3       = 15, //-- Серый (яркость 3)
	RT_HW_OLED_TYPE_STYLE_GRAY_4       = 16  //-- Серый (яркость 4)
};
//-------------------------------------------------------------------------------------------------
enum RT_HW_OLED_FIELD:				uint8_t {	// Тип данных переменной (взято из RT_HW_BASE, адаптировано)
	 RT_HW_OLED_FIELD_NONE    		= 0x00,  	//--Нет переменной;
	 RT_HW_OLED_FIELD_BOOL     		= 0x01,  	//--Булев тип
	 RT_HW_OLED_FIELD_INT      		= 0x02,  	//--int8/16/32
	 RT_HW_OLED_FIELD_UINT     		= 0x03,  	//--uint8/16/32
	 RT_HW_OLED_FIELD_FLOAT    		= 0x04,  	//--float
	 RT_HW_OLED_FIELD_CHAR     		= 0x05,  	//--Символ
	 RT_HW_OLED_FIELD_STRING   		= 0x06,  	//--C-строка
	 RT_HW_OLED_FIELD_PERCENT  		= 0x07,  	//--Проценты
	 RT_HW_OLED_FIELD_TIME     		= 0x08,  	//--Время
	 RT_HW_OLED_FIELD_TEMP     		= 0x09,  	//--Температура
	 RT_HW_OLED_FIELD_ICON     		= 0x0A,  	//--Иконка
	 RT_HW_OLED_FIELD_IP       		= 0x0B,  	//--IP-адрес
	 RT_HW_OLED_FIELD_HEX      		= 0x0C,  	//--Шестнадтеричный
	 RT_HW_OLED_FIELD_BIN      		= 0x0D,  	//--Двоичный;
	 RT_HW_OLED_FIELD_BAR			= 0x0E   	//--Шкала;
};
//-------------------------------------------------------------------------------------------------
enum RT_HW_OLED_TEXT : uint8_t {
	 RT_HW_OLED_TEXT_NORMAL     	= 0,
	 RT_HW_OLED_TEXT_BOLD       	= 1,
	 RT_HW_OLED_TEXT_ITALIC     	= 2,	 
	 RT_HW_OLED_TEXT_UNDER 			= 3,
	 RT_HW_OLED_TEXT_STRIKE     	= 4,
	 RT_HW_OLED_TEXT_SHADOW      	= 5
};
//-------------------------------------------------------------------------------------------------
enum RT_HW_OLED_FRAME: uint8_t {
	 RT_HW_OLED_FRAME_NONE      = 0x00,
	 RT_HW_OLED_FRAME_RECT      = 0x01,
	 RT_HW_OLED_FRAME_ROUNDED   = 0x02,
	 RT_HW_OLED_FRAME_CIRCLE    = 0x03,
	 RT_HW_OLED_FRAME_UNDERLINE = 0x04,
	 RT_HW_OLED_FRAME_ICON      = 0x05
};
//-------------------------------------------------------------------------------------------------
enum RT_HW_OLED_ALIG: uint8_t {
	 RT_HW_OLED_ALIG_NONE      		= 0x00,
	 RT_HW_OLED_ALIG_L     			= 0x01,
	 RT_HW_OLED_ALIG_LEFT     		= 0x01,	 
	 RT_HW_OLED_ALIG_R   			= 0x02,
	 RT_HW_OLED_ALIG_RIGHT   		= 0x02,
	 RT_HW_OLED_ALIG_C    			= 0x03,
	 RT_HW_OLED_ALIG_CENTER    		= 0x03,
	 RT_HW_OLED_VALIG_NONE 			= 0x11,
	 RT_HW_OLED_VALIG_T 			= 0x11,
	 RT_HW_OLED_VALIG_TOP 			= 0x11,	 
	 RT_HW_OLED_VALIG_B      		= 0x12,
	 RT_HW_OLED_VALIG_BOTTOM      	= 0x12,	 
	 RT_HW_OLED_VALIG_M      		= 0x13,
	 RT_HW_OLED_VALIG_MEDIUM      	= 0x13		 
};
//=================================================================================================
//     											TECT
//=================================================================================================
enum RT_HW_OLED_TYPE_TEST: uint8_t {
  RT_HW_OLED_TEST_CLEAR				= 0,
  RT_HW_OLED_TEST_BLINK        		= 1, 	//--Заливка чередованием очистки (со сканированием градации серого или цвета);
  RT_HW_OLED_TEST_SCAN_LINEH	  	= 2, 	//--Сканер горизонтальной линии  (сверху вниз);
  RT_HW_OLED_TEST_SCAN_LINEV		= 3,	//--Сканер вертикальной   линии  (слева направо);
  RT_HW_OLED_TEST_FILL_DOT        	= 4, 	//--Заливка точками с шагом (например 4) от верхнего левого угла, до нижнего правого;
  RT_HW_OLED_TEST_SCAN_CIRCLE		= 5, 	//--Сканер концетрирующих окружностей(от центра  к краям); 
  RT_HW_OLED_TEST_SCAN_CHESS	 	= 6, 	//--Переключающая шахматка (инверсия полей) со сканированием размера 1x1 - 1x8;
  RT_HW_OLED_TEST_LINES_H       	= 7, 	//--Горизонтальные гребёнки;
  RT_HW_OLED_TEST_LINES_V       	= 8, 	//--Вертикальные   гребёнки;
  RT_HW_OLED_TEST_RUN_BOUNCE        = 9  	//--«Бегающий» прямоугольник
};
//-------------------------------------------------------------------------------------------------