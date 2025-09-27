#include "RT_HW_OLED.h"
#include "RT_HW_CONSOLE.h"

//=================================================================================================
//                  		Вывод горизонтальной линии в поле
//=================================================================================================
void RT_HW_OLED::lineH(uint8_t num, uint8_t id, int16_t y, int16_t x0, int16_t x1, uint32_t fill){
		(void)id; (void)y; (void)x0; (void)x1; (void)fill;
		if(checkDev(num)) {dev[num]->lineH(id,y,x0,x1,fill);}};
//=================================================================================================
//                  		Вывод вертикальной линии в поле
//=================================================================================================
void RT_HW_OLED::lineV(uint8_t num, uint8_t id, int16_t x, int16_t y0, int16_t y1, uint32_t fill){(void)id; (void)x; (void)y0; (void)y1; (void)fill;
				if(checkDev(num)){dev[num]->lineV(id,x,y0,y1,fill);}};	


				
		
		
//=================================================================================================
//                  		Вывод графики в буфер
//=================================================================================================
void RT_HW_OLED::lineH(uint8_t num, int16_t y, int16_t x0, int16_t x1, uint32_t fill){lineH(num,0,y,x0,x1,fill);}	//--Вывод горизонтальной линии в буфер;
void RT_HW_OLED::lineV(uint8_t num, int16_t x, int16_t y0, int16_t y1, uint32_t fill){lineV(num,0,x,y0,y1,fill);}	//--Вывод вертикальной   линии в буфер;






//=================================================================================================
//              				Заполнение/очистка области буфера 
//	RT_HW_OLED_FILL_OFF 	=0	Очистить  область;
//	RT_HW_OLED_FILL_ON		=1 	Заполнить область полностью;
//	RT_HW_OLED_FILL_BORDERS	=2	Заполнить границы области;
//=================================================================================================
void RT_HW_OLED::clear(uint8_t num, int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint32_t fill) {
	(void)x0; (void)y0; (void)x1; (void)y1; (void)fill;
	if(!checkDev(num))				{return;}
 	auto d=dev[num];		
	rect(d->num, x0, y0, x1, y1, fill);
};
//=================================================================================================
//											Линия
//================================================================================================= 
void RT_HW_OLED::line(uint8_t num, int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint8_t fill) {
	(void)x0; (void)y0; (void)x1; (void)y1; (void)fill;
	if(!checkDev(num))					{return;}	//--Контроль допустимости устройства;	
	auto d=dev[num];	(void)d;							//--Указатель на устройство
	//--------------------------------------------------------------------------------------------
    if(x0==x1){lineV(num, x0, y0, y1, fill);  return;}
    if(y0==y1){lineH(num, y0, x0, x1, fill);  return;}
    int16_t dx =abs(x1-x0);
    int16_t dy =abs(y1-y0);
    int16_t sx =(x0<x1) ? 1 : -1;
    int16_t sy =(y0<y1) ? 1 : -1;
    int16_t err=dx-dy;
	int16_t e2 =0;
    for(;;){
		dot(num,x0,y0,fill);
        if((x0==x1) && (y0==y1))		{return;}
        e2=err<<1;
        if(e2>-dy){err-=dy; x0+=sx;}
        if(e2< dx){err+=dx; y0+=sy;}		
    }
};

//=================================================================================================
//											Прямоугольник
//	x0,y0 - левый верхний угол; 
//  x1,y1 - правый нижний угол; 
//	fill-заливка:
//		RT_HW_OLED_FILL_OFF 	=0	Очистить  область;
//		RT_HW_OLED_FILL_ON		=1 	Заполнить область полностью;
//		RT_HW_OLED_FILL_BORDERS	=2	Заполнить границы области;
//================================================================================================= 
void RT_HW_OLED::rect(uint8_t num, int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint8_t fill) {
	(void)x0; (void)y0; (void)x1; (void)y1; (void)fill;
	if(!checkDev(num))					{return;}	//--Контроль допустимости устройства;	
	auto d=dev[num];								//--Указатель на устройство
	//---------------------------------------------------------------------------------------------
	if(x0 > x1) {changeXY(x0, x1);}    
	if(y0 > y1) {changeXY(y0, y1);}
 	//-----------------------------Заполнение по координатам это линия-----------------------------    
	if((x0==x1) && (y0==y1)){dot  (num,x0,y0,   fill); return;}	//--Вывод точки при совпадающих координатах x,y;
    if (x0==x1) 		   	{lineV(num,x0,y0,y1,fill); return;}	//--Вывод вертикальной   линии при совпадающих координатах x;
    if (y0==y1) 			{lineH(num,y0,x0,x1,fill); return;}  //--Вывод горизонтальной линии при совпадающих координатах y;
	//---------------------------------Заполнение если вывод только границы фигуры-----------------
    if(fill == RT_HW_OLED_FILL_BORDERS) {
        lineH(num,y0, x0+1, x1-1, fill);
        lineH(num,y1, x0+1, x1-1, fill);
        lineV(num,x0, y0,   y1,   fill);
        lineV(num,x1, y0,   y1,   fill);
		return;
	}	
 	//-------------------------------------Заполнение всей фигуры-----------------------------------	
    x0=constrain(x0,0, d->width);
    x1=constrain(x1,0, d->width);
	for(uint16_t x=x0; x<=x1; x++){lineV(num,x,y0,y1,fill);}//--Заполнение/очистка фигуры;
};
//=================================================================================================
//											Прямоугольник скругленный
//	x0,y0 - левый верхний угол; 
//  x1,y1 - правый нижний угол; 
//	fill-заливка:
//		RT_HW_OLED_FILL_OFF 	=0	Очистить  область;
//		RT_HW_OLED_FILL_ON		=1 	Заполнить область полностью;
//		RT_HW_OLED_FILL_BORDERS	=2	Заполнить границы области;
//================================================================================================= 
void RT_HW_OLED::roundRect(uint8_t num, int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint8_t fill) {
	(void)x0; (void)y0; (void)x1; (void)y1; (void)fill;
	if(!checkDev(num))					{return;}	//--Контроль допустимости устройства;	
	//---------------------------------Заполнение границ фигуры------------------------------------
    if(fill == RT_HW_OLED_FILL_BORDERS) {
        lineV(num,x0, y0+2, y1-2, fill);
        lineV(num,x1, y0+2, y1-2, fill);
        lineH(num,y0, x0+2, x1-2, fill);
        lineH(num,y1, x0+2, x1-2, fill);
        dot  (num,    x0+1, y0+1, fill);
        dot  (num,    x1-1, y0+1, fill);
        dot  (num,    x1-1, y1-1, fill);
        dot  (num,    x0+1, y1-1, fill);
		return;
	} 
 	//---------------------------------Заполнение всей фигуры-------------------------------------- 		
	lineV(num,x0,   y0+2, y1-2,     fill);
    lineV(num,x0+1, y0+1, y1-1,     fill);
    lineV(num,x1-1, y0+1, y1-1,     fill);
    lineV(num,x1,   y0+2, y1-2,     fill);
    rect (num,x0+2, y0,   x1-2, y1, fill);
};
//=================================================================================================
//											Окружность
//	x,y 	- центр; 
//  radius 	- радиус; 
//	fill-заливка:
//		RT_HW_OLED_FILL_OFF 	=0	Очистить  область;
//		RT_HW_OLED_FILL_ON		=1 	Заполнить область полностью;
//		RT_HW_OLED_FILL_BORDERS	=2	Заполнить границы области;
//================================================================================================= 
void RT_HW_OLED::circle(uint8_t num, int16_t xc, int16_t yc, int16_t radius, uint8_t fill) {
	if (!checkDev(num)) return;

	int16_t x = 0, y = radius;
	int16_t f = 1 - radius;
	int16_t ddF_x = 1, ddF_y = -2 * radius;

	auto drawHLine = [&](int16_t y, int16_t xa, int16_t xb) {
		if (xa > xb) std::swap(xa, xb);
		lineH(num, y, xa, xb, fill);
	};

	auto drawCirclePoints = [&](int16_t x, int16_t y) {
		if (fill == RT_HW_OLED_FILL_BORDERS) {
			dot(num, xc + x, yc + y, fill);
			dot(num, xc - x, yc + y, fill);
			dot(num, xc + x, yc - y, fill);
			dot(num, xc - x, yc - y, fill);
			dot(num, xc + y, yc + x, fill);
			dot(num, xc - y, yc + x, fill);
			dot(num, xc + y, yc - x, fill);
			dot(num, xc - y, yc - x, fill);
		} else {
			drawHLine(yc + y, xc - x, xc + x);
			drawHLine(yc - y, xc - x, xc + x);
			drawHLine(yc + x, xc - y, xc + y);
			drawHLine(yc - x, xc - y, xc + y);
		}
	};

	drawCirclePoints(x, y);
	while (x < y) {
		if (f >= 0) {
			y--;
			ddF_y += 2;
			f += ddF_y;
		}
		x++;
		ddF_x += 2;
		f += ddF_x;
		drawCirclePoints(x, y);
	}
}
//=================================================================================================
//											Кривая Безье
//								
//================================================================================================= 
void RT_HW_OLED::bezier(uint8_t num, int16_t* arr, uint8_t size, uint8_t dense, uint8_t fill) {
 	(void)arr; (void)size;  (void)size;  (void)dense;  (void)fill;
	if(!checkDev(num))					{return;}	//--Контроль допустимости устройства;	
//	auto d=dev[num];								//--Указатель на устройство
	//-------------------------------------------------------------------------------------------- 
	int16_t a[size * 2];
    for(int16_t i = 0; i < (1 << dense); i++) {
        for (int16_t j = 0; j < size * 2; j++) a[j] = arr[j];
            for (int16_t j = (size - 1) * 2 - 1; j > 0; j -= 2)
                for (int16_t k = 0; k <= j; k++)
                    a[k] = a[k] + (((a[k + 2] - a[k]) * i) >> dense);
            dot(num, a[0], a[1], fill);
    }
};


//=================================================================================================
//                            Рисование треугольника
//  x0,y0 — первая вершина
//  x1,y1 — вторая вершина
//  x2,y2 — третья вершина
//  fill  — тип заливки:
//      RT_HW_OLED_FILL_OFF     = 0 — очистить область (по границам)
//      RT_HW_OLED_FILL_ON      = 1 — заполнить (закрасить) треугольник
//      RT_HW_OLED_FILL_BORDERS = 2 — только границы
//=================================================================================================
void RT_HW_OLED::triangle(uint8_t num, int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t fill) {
    if (!checkDev(num)) return;
    //--------------------------------Вывод только контура-----------------------------------------
    if(fill == RT_HW_OLED_FILL_BORDERS){	
        line(num, x0, y0, x1, y1, fill);
        line(num, x1, y1, x2, y2, fill);
        line(num, x2, y2, x0, y0, fill);
        return;
    }
	//---------------------------------------------------------------------------------------------
	if(fill==RT_HW_OLED_FILL_OFF) {	
        line(num, x0, y0, x1, y1, fill);
        line(num, x1, y1, x2, y2, fill);
        line(num, x2, y2, x0, y0, fill);
    }
    //--------------Заполненный треугольник (алгоритм сортировки по Y + горизонтальные линии)------
    // Сортировка вершин по Y
    if (y0 > y1) { changeXY(x0, x1); changeXY(y0, y1); }
    if (y1 > y2) { changeXY(x1, x2); changeXY(y1, y2); }
    if (y0 > y1) { changeXY(x0, x1); changeXY(y0, y1); }
		auto drawScanline = [&](int16_t xa, int16_t xb, int16_t y) {
        if (xa > xb) changeXY(xa, xb);
        lineH(num, y, xa, xb, fill);
    };
    int16_t totalHeight = y2 - y0;
    if (totalHeight == 0) {return;}

    for (int16_t i = 0; i < totalHeight; i++) {
        bool secondHalf = i > (y1 - y0) || y1 == y0;
        int16_t segmentHeight = secondHalf ? y2 - y1 : y1 - y0;
        if (segmentHeight == 0) continue;

        float alpha = (float)i / totalHeight;
        float beta  = (float)(i - (secondHalf ? y1 - y0 : 0)) / segmentHeight;

        int16_t ax = x0 + (x2 - x0) * alpha;
        int16_t bx = secondHalf ? x1 + (x2 - x1) * beta : x0 + (x1 - x0) * beta;
        int16_t y = y0 + i;
		
		if(fill == RT_HW_OLED_FILL_OFF) {
			if (ax > bx) changeXY(ax, bx);
            line(num, ax, y, bx, y, fill);  	//--Очистка через обычную линию
        } 
		else {drawScanline(ax, bx, y);}        	//--Стандартная заливка
    }
};
//=================================================================================================
//                            			Ромб
//  x,y 			— координаты центра
//  width, height 	- размеры фигуры (ширина по горизонтали и высота по вертикали)
//  fill  			— тип заливки:
//      RT_HW_OLED_FILL_OFF     = 0 — очистить область (по границам)
//      RT_HW_OLED_FILL_ON      = 1 — заполнить (закрасить) треугольник
//      RT_HW_OLED_FILL_BORDERS = 2 — только границы
//=================================================================================================
void RT_HW_OLED::diamond(uint8_t num, int16_t x, int16_t y, int16_t width, int16_t height, uint8_t fill) {
	if (!checkDev(num)) return;
	auto d = dev[num]; (void)d;

	int16_t halfW = width / 2;
	int16_t halfH = height / 2;

	int16_t x0 = x,        y0 = y - halfH;  // верх
	int16_t x1 = x + halfW, y1 = y;         // право
	int16_t x2 = x,        y2 = y + halfH;  // низ
	int16_t x3 = x - halfW, y3 = y;         // лево

	//-------------------- Только границы --------------------
	if (fill == RT_HW_OLED_FILL_BORDERS) {
		line(num, x0, y0, x1, y1, fill);
		line(num, x1, y1, x2, y2, fill);
		line(num, x2, y2, x3, y3, fill);
		line(num, x3, y3, x0, y0, fill);
		return;
	}
	//------------------- Заливка или очистка -------------------
	for (int16_t i = 0; i <= halfH; i++) {
		int16_t dx = (halfW * (halfH - i)) / halfH;

		int16_t xa = x - dx;
		int16_t xb = x + dx;

		int16_t yt = y - i;
		int16_t yb = y + i;

		if (fill == RT_HW_OLED_FILL_OFF) {
			line(num, xa, yt, xb, yt, fill);
			if (i != 0) line(num, xa, yb, xb, yb, fill);  // нижняя линия не дублируется в центре
		} else {
			lineH(num, yt, xa, xb, fill);
			if (i != 0) lineH(num, yb, xa, xb, fill);
		}
	}
	//----------------- Очистка контура при fill = OFF -----------------
	if (fill == RT_HW_OLED_FILL_OFF) {
		line(num, x0, y0, x1, y1, fill);
		line(num, x1, y1, x2, y2, fill);
		line(num, x2, y2, x3, y3, fill);
		line(num, x3, y3, x0, y0, fill);
	}
};
//=================================================================================================
//                            			Элипс
//  x,y 			— координаты центра
//  width, height 	- размеры фигуры (ширина по горизонтали и высота по вертикали)
//  fill  			— тип заливки:
//      RT_HW_OLED_FILL_OFF     = 0 — очистить область (по границам)
//      RT_HW_OLED_FILL_ON      = 1 — заполнить (закрасить) треугольник
//      RT_HW_OLED_FILL_BORDERS = 2 — только границы
//=================================================================================================
void RT_HW_OLED::ellipse(uint8_t num, int16_t xc, int16_t yc, int16_t width, int16_t height, uint8_t fill) {
	if (!checkDev(num)) return;
	int16_t a = width / 2;
	int16_t b = height / 2;
	int32_t a2 = a * a, b2 = b * b;
	int32_t fa2 = 4 * a2, fb2 = 4 * b2;
	int32_t x = 0, y = b;
	int32_t sigma = 2 * b2 + a2 * (1 - 2 * b);
	//---------------------------------------------------------------------------------------------
	auto draw = [&](int16_t x_, int16_t y_) {
		if (fill == RT_HW_OLED_FILL_BORDERS) {
			dot(num, xc + x_, yc + y_, 1);
			dot(num, xc - x_, yc + y_, 1);
			dot(num, xc + x_, yc - y_, 1);
			dot(num, xc - x_, yc - y_, 1);
		} else {
			lineH(num, yc + y_, xc - x_, xc + x_, fill);
			lineH(num, yc - y_, xc - x_, xc + x_, fill);
		}
	};
	//----------------------------------------Первая часть-----------------------------------------
	while (b2 * x <= a2 * y) {
		draw(x, y);
		if (sigma >= 0) {
			sigma += fa2 * (1 - y);
			y--;
		}
		sigma += b2 * ((4 * x) + 6);
		x++;
	}
	//----------------------------------------Вторая часть-----------------------------------------
	x = a; y = 0;
	sigma = 2 * a2 + b2 * (1 - 2 * a);
	while (a2 * y <= b2 * x) {
		draw(x, y);
		if (sigma >= 0) {
			sigma += fb2 * (1 - x);
			x--;
		}
		sigma += a2 * ((4 * y) + 6);
		y++;
	}
};
//=================================================================================================
//											Вывод иконки
//================================================================================================= 
void RT_HW_OLED::drawIcon(uint8_t num, int16_t x, int16_t y, int16_t width, int16_t height, uint8_t fill, const uint8_t* frame) {
	(void)x; (void)y; (void)frame; (void)width; (void)height;  (void)fill;
	if(!checkDev(num)) return;
	auto d=dev[num];  (void)d;
	if (!d || !d->bitMap) return;
	uint8_t byteRowHeight = (height + 7) / 8;
	if(fill>1){fill=1;}
	for (int col = 0; col < width; col++) {
		for (int rowByte = 0; rowByte < byteRowHeight; rowByte++) {
			uint8_t byte = pgm_read_byte(frame + col + rowByte * width);
			if(fill==0) {byte = ~byte;}

			for (int bit = 0; bit < 8; bit++) {
				int py = y + rowByte * 8 + bit;
				if (py >= d->height) {continue;}
				if (py < 0) 		 {continue;}			
				bool pixel = byte & (1 << bit);
				dot(num, x + col, py, pixel ? 1 : 0);
			}
		}
	}
};
//=================================================================================================
//        				Очистка или заполнение области под иконку
//        x, y         — координаты левого верхнего угла
//        width, height — размеры иконки
//        fill          — тип заливки (0 — очистка, 1 — заливка, 2 — границы)
//=================================================================================================
void RT_HW_OLED::clearIcon(uint8_t num, int16_t x, int16_t y, int16_t width, int16_t height, uint8_t fill) {
	if (!checkDev(num)) return;
	int x0 = x;
	int y0 = y;
	int x1 = x + width - 1;
	int y1 = y + height - 1;
	rect(num, x0, y0, x1, y1, fill);
};
//=================================================================================================



/*
void RT_HW_OLED::drawFrame(uint8_t num, int16_t x, int16_t y, int16_t w, int16_t h, uint8_t color, uint8_t frameFmt){
	if(w<2||h<2){return;}
//	drawLine(num,x,y,x+w-1,y,color);			//--Верх
//	drawLine(num,x,y+h-1,x+w-1,y+h-1,color);	//--Низ
//	drawLine(num,x,y,x,y+h-1,color);			//--Лево
//	drawLine(num,x+w-1,y,x+w-1,y+h-1,color);	//--Право
};
*/


/*
void RT_HW_OLED::clear(uint8_t num, uint8_t id, uint32_t fill){
	(void)id; (void)fill;
	if(!checkDev(num))				 	{return;}	//--Контроль допустимости устройства;	
	auto d=dev[num];   (void)d;								//--Указатель на устройство
	uint32_t col = (fill) ? 0xFFFFFF : 0x000000;
	for(int16_t y=0;y<d->height;y++){
		for(int16_t x=0;x<d->width;x++){
			dot(num,id,x,y,col);			
		}
	}
};
*/
/*
//=================================================================================================
//											Линия горизонтальная
//================================================================================================= 
void RT_HW_OLED::lineH(uint8_t num, int16_t y, int16_t x0, int16_t x1, uint8_t fill) {
	(void)y; (void)x0; (void)x1; (void)fill;	
	if(!checkDev(num))				 	{return;}	//--Контроль допустимости устройства;	
	auto d=dev[num];   (void)d;								//--Указатель на устройство
 	//--------------------------------------------------------------------------------------------
    if(x0>x1) {changeXY(x0, x1);}
    if((y <0) || (y >=d->height)) 		{return;}
	if((x1<0) || (x0>=d->width)) 		{return;}
	if(x0==x1) {
		dot(num,x0,y,fill);	
		//dot(num,0,x0,y,fill);		
		return;}
    x1++;
    x0=constrain(x0,0, d->width);
    x1=constrain(x1,0, d->width);	
	for(int16_t x=x0; x<x1; x++) {
		dot(num,x,y,fill);
		//dot(num,0,x,y,fill);		
	}
};
*/
//=================================================================================================
//											Линия вертикальная
//================================================================================================= 
/*
void RT_HW_OLED::lineV(uint8_t num, int16_t x, int16_t y0, int16_t y1, uint8_t fill) {
	(void)x; (void)y0; (void)y1; (void)fill;
	if(!checkDev(num))					{return;}	//--Контроль допустимости устройства;	
	auto d=dev[num];								//--Указатель на устройство
	//--------------------------------------------------------------------------------------------
    if( y0>y1){changeXY(y0,y1);}
    if((x < 0) || (x>=d->width)) 		{return;}
	if((y1< 0) || (y0>=d->height)) 		 return;	
	if(y0==y1) {dot(num,x,y0,fill);		 return;}
	y1++;
    y0 = constrain(y0,0, d->height);
    y1 = constrain(y1,0, d->height);		
	for(int16_t y=y0; y < y1; y++) {dot(num,x,y,fill);}
};
*/
//=================================================================================================
//              				2.4. Заполнение буфера значением (v=0 ->очистка)
//	RT_HW_OLED_FILL_OFF 	=0	Очистить  область;
//	RT_HW_OLED_FILL_ON		=1 	Заполнить область полностью;
//=================================================================================================

/*
void RT_HW_OLED::clear(uint8_t num, uint32_t fill){
	(void)fill;
	if(checkDev(num)){dev[num]->clear(0,fill);} return;

	if(!checkDev(num))				{return;}
	auto d=dev[num];	
	uint8_t blank=0;
	if(fill==1){blank=0xFF;}	
	memset(d->bitMap, blank, d->sizeMap);	
};
*/


