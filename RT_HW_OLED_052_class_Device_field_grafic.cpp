#include "RT_HW_OLED.h"
#include "RT_HW_CONSOLE.h"
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//
//											1.Базовая графика
//
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//=================================================================================================
// 											1.1.Горизонтальная линия
//=================================================================================================
void RT_HW_OLED_Device::lineH(uint8_t id,int16_t y,int16_t x0,int16_t x1,uint8_t fill){
    if(x0>x1){int16_t tmp=x0;x0=x1;x1=tmp;}
    for(int16_t x=x0;x<=x1;x++){dot(id,x,y,fill);}
};
//=================================================================================================
// 											1.2.Вертикальная линия
//=================================================================================================
void RT_HW_OLED_Device::lineV(uint8_t id,int16_t x,int16_t y0,int16_t y1,uint8_t fill){
    if(y0>y1){int16_t tmp=y0;y0=y1;y1=tmp;}
    for(int16_t y=y0;y<=y1;y++){dot(id,x,y,fill);}
};
//=================================================================================================
//											1.3.Линия
//================================================================================================= 
void RT_HW_OLED_Device::line(uint8_t id, int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint8_t fill) {
	(void)id; (void)x0; (void)y0; (void)x1; (void)y1; (void)fill;					
    if(x0==x1){lineV(id, x0, y0, y1, fill);  return;}
    if(y0==y1){lineH(id, y0, x0, x1, fill);  return;}
//-------------------------------------------------------------------------------------------------	
    int16_t dx =abs(x1-x0); 		int16_t dy =abs(y1-y0);
    int16_t sx =(x0<x1) ? 1 : -1;	int16_t sy =(y0<y1) ? 1 : -1;
    int16_t err=dx-dy;
    for(;;){
		dot(id,x0,y0,fill);
        if((x0==x1) && (y0==y1)) {return;}
        int16_t e2=err<<1;
        if(e2>-dy){err-=dy; x0+=sx;}
        if(e2< dx){err+=dx; y0+=sy;}		
    }
};
//=================================================================================================
// 											1.4.Прямоугольник
//=================================================================================================
void RT_HW_OLED_Device::rect(uint8_t id,int16_t x0,int16_t y0,int16_t x1,int16_t y1, uint8_t fillFigure, uint8_t fillBorders){
    if(x0>x1){int16_t tmp=x0;x0=x1;x1=tmp;}		if(y0>y1){int16_t tmp=y0;y0=y1;y1=tmp;}
//------------------------------------------------------------------------------------- 
	if(fillFigure!=RT_HW_OLED_FILL_NO){for(int16_t y=y0;y<=y1;y++){for(int16_t x=x0;x<=x1;x++){dot(id,x,y,fillFigure);}}}
//------------------------------------------------------------------------------------- 
    if(fillBorders!=RT_HW_OLED_FILL_NO){
        lineH(id,y0,x0,x1,fillBorders);
        lineH(id,y1,x0,x1,fillBorders);
        lineV(id,x0,y0,y1,fillBorders);
        lineV(id,x1,y0,y1,fillBorders);
    }
};
//=================================================================================================
//											1.5.Прямоугольник скругленный
//	x0,y0 - левый верхний угол; 
//  x1,y1 - правый нижний угол; 
//  r     - радиус скругления
//	fill-заливка:
//		RT_HW_OLED_FILL_OFF 	=0	Очистить  область;
//		RT_HW_OLED_FILL_ON		=1 	Заполнить область полностью;
//		RT_HW_OLED_FILL_BORDERS	=2	Заполнить границы области;
//================================================================================================= 
void RT_HW_OLED_Device::roundRect(uint8_t id, int16_t x0,int16_t y0,int16_t x1,int16_t y1,int16_t r, uint8_t fillFigure, uint8_t fillBorders){
    if(x0>x1){int16_t t=x0;x0=x1;x1=t;}
    if(y0>y1){int16_t t=y0;y0=y1;y1=t;}
    if(r<0){r=0;}
    int16_t w=x1-x0+1,h=y1-y0+1; if(w<=0||h<=0){return;}
    if(r*2>w){r=w/2;} if(r*2>h){r=h/2;}
    // заливка
    if(fillFigure!=RT_HW_OLED_FILL_NO){
        // верхняя «крышка» со скруглением
        for(int16_t y=y0;y<y0+r;y++){
            int16_t dy=(y0+r)-y;                    // расстояние от центра дуги
            int32_t rr=r*r, dd=dy*dy;
            int16_t dx=(int16_t)floorf(sqrtf((float)(rr-dd))); // допуск ok
            int16_t xs = x0 + (r - dx);
            int16_t xe = x1 - (r - dx);
            lineH(id,y,xs,xe,fillFigure);
        }
        // центральная часть
        for(int16_t y=y0+r;y<=y1-r;y++){
            lineH(id,y,x0,x1,fillFigure);
        }
        // нижняя «крышка» со скруглением
        for(int16_t y=y1-r+1;y<=y1;y++){
            int16_t dy=y-(y1-r);
            int32_t rr=r*r, dd=dy*dy;
            int16_t dx=(int16_t)floorf(sqrtf((float)(rr-dd)));
            int16_t xs = x0 + (r - dx);
            int16_t xe = x1 - (r - dx);
            lineH(id,y,xs,xe,fillFigure);
        }
    }
    // обводка
    if(fillBorders!=RT_HW_OLED_FILL_NO){
		uint8_t fillB=fillFigure;
        // прямые участки сторон
        if(r>0){
            lineH(id,y0,x0+r,x1-r,fillB);
            lineH(id,y1,x0+r,x1-r,fillB);
            lineV(id,x0,y0+r,y1-r,fillB);
            lineV(id,x1,y0+r,y1-r,fillB);
        }else{
            lineH(id,y0,x0,x1,fillB);
            lineH(id,y1,x0,x1,fillB);
            lineV(id,x0,y0,y1,fillB);
            lineV(id,x1,y0,y1,fillB);
        }
        // дуги углов (только границы)
        if(r>0){
            // используем окружность с пустой заливкой и нужной обводкой
            circle(id,x0+r,y0+r,r,RT_HW_OLED_FILL_NO,fillB);
            circle(id,x1-r,y0+r,r,RT_HW_OLED_FILL_NO,fillB);
            circle(id,x0+r,y1-r,r,RT_HW_OLED_FILL_NO,fillB);
            circle(id,x1-r,y1-r,r,RT_HW_OLED_FILL_NO,fillB);
        }
    }
};
//================================================================================================= 
// 											1.6.Круг / окружность
//================================================================================================= 
void RT_HW_OLED_Device::circle(uint8_t id, int16_t xc,int16_t yc, int16_t r, uint8_t fillFigure, uint8_t fillBorders){
    if(r<0){return;}
    //uint32_t colFig = pickColor(fillFigure); uint32_t colBor = pickColor(fillBorders);
    int16_t x=0, y=r;	int16_t d=3-(2*r);
//-------------------------------------------------------------------------------------------------
    while(y>=x){
        //-----------заливка
        if(fillFigure!=RT_HW_OLED_FILL_NO){
            lineH(id,yc+y,xc-x,xc+x,fillFigure);
            lineH(id,yc-y,xc-x,xc+x,fillFigure);
            lineH(id,yc+x,xc-y,xc+y,fillFigure);
            lineH(id,yc-x,xc-y,xc+y,fillFigure);
        }
		//-----------границы
        if(fillBorders!=RT_HW_OLED_FILL_NO){
            dot(id,xc+x,yc+y,fillBorders);
            dot(id,xc-x,yc+y,fillBorders);
            dot(id,xc+x,yc-y,fillBorders);
            dot(id,xc-x,yc-y,fillBorders);
            dot(id,xc+y,yc+x,fillBorders);
            dot(id,xc-y,yc+x,fillBorders);
            dot(id,xc+y,yc-x,fillBorders);
            dot(id,xc-y,yc-x,fillBorders);
        }
        if(d<0){d+=4*x+6;} else {d+=4*(x-y)+10; y--;}
        x++;
    }
};
//=================================================================================================
// 												1.7.Дуга / сектор окружности
// xc,yc – центр; r – радиус
// startDeg..endDeg – углы (в градусах, 0 = вправо, по часовой)
// fillFigure – чем заполняем сектор
// fillBorders – чем рисуем границу
//==================================================================================================
void RT_HW_OLED_Device::arc(uint8_t id,int16_t xc,int16_t yc,int16_t r, uint16_t startDeg,uint16_t endDeg, uint8_t fillFigure,uint8_t fillBorders){
    if(r<=0){return;}  if(startDeg>=endDeg){return;}
//-------------------------------------------------------------------------------------------------
    for(int16_t y=-r;y<=r;y++){
        for(int16_t x=-r;x<=r;x++){
            int32_t d=x*x+y*y;
            if(d>r*r){continue;} // вне круга
            float ang=atan2f((float)y,(float)x)*57.2958f; // в градусы
            if(ang<0) ang+=360.0f;
            if(ang<startDeg || ang>endDeg){continue;} // вне дуги
            if(fillFigure!=RT_HW_OLED_FILL_NO){dot(id,xc+x,yc+y,fillFigure);}
        }
    }
//-------------------------------------------------------------------------------------------------
    if(fillBorders!=RT_HW_OLED_FILL_NO){
        // граница по окружности
        int16_t x=0,y=r; int32_t d=3-(2*r);
        while(y>=x){
            auto draw=[&](int16_t px,int16_t py){
                float ang=atan2f((float)py,(float)px)*57.2958f;
                if(ang<0) ang+=360.0f;
                if(ang>=startDeg && ang<=endDeg){
                    dot(id,xc+px,yc+py,fillBorders);
                }
            };
            draw( x, y); draw(-x, y); draw( x,-y); draw(-x,-y);
            draw( y, x); draw(-y, x); draw( y,-x); draw(-y,-x);
            x++;
            if(d>0){y--; d=d+4*(x-y)+10;} else {d=d+4*x+6;}
        }
    }
}
//=====================================================================================
// 									1.8.Дуга / сектор окружности 
//упрощенная версия для четвертей (quadArc)
// xc,yc – центр; r – радиус
// startDeg..endDeg – углы (в градусах, 0 = вправо, по часовой)
// fillFigure – чем заполняем сектор
// fillBorders – чем рисуем границу
//=====================================================================================
void RT_HW_OLED_Device::arcQuad(uint8_t id,int16_t xc,int16_t yc,int16_t r, uint8_t quad, uint8_t fillFigure,uint8_t fillBorders){
    switch(quad){
        case RT_HW_OLED_ARC_0_90:    arc(id,xc,yc,r,  0, 90, fillFigure,fillBorders); break;
        case RT_HW_OLED_ARC_90_180:  arc(id,xc,yc,r, 90,180, fillFigure,fillBorders); break;
        case RT_HW_OLED_ARC_180_270: arc(id,xc,yc,r,180,270, fillFigure,fillBorders); break;
        case RT_HW_OLED_ARC_270_360: arc(id,xc,yc,r,270,360, fillFigure,fillBorders); break;
    }
};	
//=====================================================================================
// 									1.9.Треугольник
//  x0,y0 — первая вершина
//  x1,y1 — вторая вершина
//  x2,y2 — третья вершина
//=====================================================================================
void RT_HW_OLED_Device::triangle(uint8_t id,int16_t x0,int16_t y0, int16_t x1,int16_t y1, int16_t x2, int16_t y2, uint8_t fillFigure, uint8_t fillBorders){

    // сортировка вершин по Y
    if(y0>y1){std::swap(y0,y1); std::swap(x0,x1);}
    if(y1>y2){std::swap(y1,y2); std::swap(x1,x2);}
    if(y0>y1){std::swap(y0,y1); std::swap(x0,x1);}

    if(fillFigure!=RT_HW_OLED_FILL_NO){
        for(int16_t y=y0;y<=y2;y++){
            bool secondHalf=y>y1 || y1==y0;
            int16_t segmentHeight=secondHalf?(y2-y1):(y1-y0);
            float alpha=(float)(y-y0)/(float)(y2-y0);
            float beta =(float)(y-(secondHalf?y1:y0))/(float)segmentHeight;

            int16_t A=x0+(int16_t)((x2-x0)*alpha);
            int16_t B=secondHalf? x1+(int16_t)((x2-x1)*beta) : x0+(int16_t)((x1-x0)*beta);
            if(A>B) std::swap(A,B);
            lineH(id,y,A,B,fillFigure);
        }
    }
    if(fillBorders!=RT_HW_OLED_FILL_NO){
        line(id,x0,y0,x1,y1,fillBorders);
        line(id,x1,y1,x2,y2,fillBorders);
        line(id,x2,y2,x0,y0,fillBorders);
    }
}
//=====================================================================================
// 							Ромб (diamond) — без артефактов справа/снизу
//=====================================================================================
void RT_HW_OLED_Device::diamond(uint8_t id,
        int16_t xc,int16_t yc,int16_t w,int16_t h,
        uint8_t fillFigure,uint8_t fillBorders){

    if(w<=0||h<=0){return;}
    int16_t x0=xc-(w/2);
    int16_t x1=xc+(w/2);
    int16_t y0=yc-(h/2);
    int16_t y1=yc+(h/2);

    int16_t vx0=xc, vy0=y0; // верх
    int16_t vx1=x1, vy1=yc; // право
    int16_t vx2=xc, vy2=y1; // низ
    int16_t vx3=x0, vy3=yc; // лево

    // ---- заливка ----
    if(fillFigure!=RT_HW_OLED_FILL_NO){
        // верхняя половина
        for(int16_t y=vy0;y<=yc;y++){
            int16_t xl = vx0 + (vx3-vx0)*(y-vy0)/(yc-vy0==0?1:yc-vy0);
            int16_t xr = vx0 + (vx1-vx0)*(y-vy0)/(yc-vy0==0?1:yc-vy0);
            if(xl>xr) std::swap(xl,xr);
            lineH(id,y,xl,xr,fillFigure);
        }
        // нижняя половина
        for(int16_t y=yc+1;y<=vy2;y++){
            if(y==vy2){
                // самая нижняя строка → только одна точка в центре
                dot(id,xc,y,fillFigure);
            }else{
                int16_t xl = vx3 + (vx2-vx3)*(y-yc)/(vy2-yc==0?1:vy2-yc);
                int16_t xr = vx1 + (vx2-vx1)*(y-yc)/(vy2-yc==0?1:vy2-yc);
                if(xl>xr) std::swap(xl,xr);
                lineH(id,y,xl,xr,fillFigure);
            }
        }
    }

    // ---- границы ----
    if(fillBorders!=RT_HW_OLED_FILL_NO){
        line(id,vx0,vy0,vx1,vy1,fillBorders);
        line(id,vx1,vy1,vx2,vy2,fillBorders);
        line(id,vx2,vy2,vx3,vy3,fillBorders);
        line(id,vx3,vy3,vx0,vy0,fillBorders);
    }
}
//=================================================================================================
// 1.x Эллипс
// xc,yc – центр
// rx,ry – радиусы по X и Y
// fillFigure  – заливка (RT_HW_OLED_FILL_NO / _ON / _OFF / …)
// fillBorders – границы (RT_HW_OLED_FILL_NO / _ON / _OFF / …)
//=================================================================================================
void RT_HW_OLED_Device::ellipse(uint8_t id,int16_t xc,int16_t yc,int16_t rx,int16_t ry, uint8_t fillFigure,uint8_t fillBorders){
    if(rx<=0 || ry<=0){return;}
    // квадрат радиусов для формулы эллипса
    int32_t rx2 = (int32_t)rx*rx;
    int32_t ry2 = (int32_t)ry*ry;

    // --- заливка ---
    if(fillFigure!=RT_HW_OLED_FILL_NO){
        for(int16_t y=-ry;y<=ry;y++){
            int32_t yy = (int32_t)y*y;
            // для данного y ищем максимально возможный x (границы эллипса)
            int32_t dx = (int32_t)(rx*sqrtf(1.0f - (float)yy/ry2));
            int16_t x1 = xc - dx;
            int16_t x2 = xc + dx;
            lineH(id,yc+y,x1,x2,fillFigure);
        }
    }

    // --- границы ---
    if(fillBorders!=RT_HW_OLED_FILL_NO){
        // классический алгоритм midpoint ellipse
        int32_t x=0, y=ry;
        int32_t rx2y=rx2*y;
        int32_t ry2x=ry2*x;
        int32_t p1 = ry2 - rx2*y + (rx2>>2);
        while(ry2x <= rx2y){
            dot(id,xc+x,yc+y,fill);
            dot(id,xc-x,yc+y,fill);
            dot(id,xc+x,yc-y,fill);
            dot(id,xc-x,yc-y,fill);
            x++;
            ry2x += ry2;
            if(p1<0){p1 += ry2x + ry2;}
            else {y--; rx2y -= rx2; p1 += ry2x - rx2y + ry2;}
        }
        int32_t p2 = (int32_t)(ry2*(x+0.5f)*(x+0.5f)+rx2*(y-1)*(y-1)-rx2*ry2);
        while(y>=0){
            dot(id,xc+x,yc+y,fill);
            dot(id,xc-x,yc+y,fill);
            dot(id,xc+x,yc-y,fill);
            dot(id,xc-x,yc-y,fill);
            y--;
            rx2y -= rx2;
            if(p2>0){p2 += rx2 - rx2y;}
            else {x++; ry2x += ry2; p2 += ry2x - rx2y + rx2;}
        }
    }
}
//=================================================================================================
//  Иконка (цветная версия)
//  id   – номер поля (0 = весь экран)
//  x,y  – координаты верхнего левого угла
//  w,h  – ширина и высота иконки в пикселях
//  data – указатель на массив PROGMEM (размер w * ((h+7)/8) байт)
//  fill – RT_HW_OLED_FILL_ON  → пиксель = fgColor
//         RT_HW_OLED_FILL_OFF → пиксель = bgColor
//=================================================================================================
void RT_HW_OLED_Device::icon(uint8_t id,int16_t x,int16_t y, int16_t w,int16_t h,const uint8_t *data,uint8_t fill){
    if(!bitMap){return;} 
    uint8_t byteRowHeight=(h+7)/8;  
    for(int16_t col=0; col<w; col++){for(int16_t rowByte=0; rowByte<byteRowHeight; rowByte++){uint8_t byte=pgm_read_byte(data+col+rowByte*w);
        for(uint8_t bit=0; bit<8; bit++){int16_t py=y+rowByte*8+bit; if(py<0 || py>=height){continue;} bool pixel=byte&(1<<bit); if(pixel){dot(id,x+col,py,fill);}}}}
};
//=================================================================================================
void RT_HW_OLED_Device::iconInvert(uint8_t id,int16_t x,int16_t y, int16_t w,int16_t h,const uint8_t *data){
    if(!bitMap || !data){return;}
    uint8_t bytesPerCol=(h+7)/8;
    int16_t yEnd=y+h;

    for(int16_t col=0; col<w; ++col){
        for(int16_t by=0; by<bytesPerCol; ++by){
            uint8_t byte = pgm_read_byte(data + col + by*w);
            for(uint8_t b=0; b<8; ++b){
                int16_t py = y + by*8 + b;
                if(py<y || py>=yEnd){continue;}
                if(byte & (1<<b)){
                    dot(id, x+col, py, RT_HW_OLED_FILL_OFF); // стираем там, где «1»
                }
            }
        }
    }
}
//=================================================================================================
void RT_HW_OLED_Device::iconColor(uint8_t id,int16_t x,int16_t y,
                                  int16_t w,int16_t h,const uint8_t *data,
                                  uint8_t fillFg /*обычно RT_HW_OLED_FILL_FG*/){
    if(!bitMap || !data){return;}
    uint8_t bytesPerCol=(h+7)/8;
    int16_t yEnd=y+h;

    for(int16_t col=0; col<w; ++col){
        for(int16_t by=0; by<bytesPerCol; ++by){
            uint8_t byte = pgm_read_byte(data + col + by*w);
            for(uint8_t b=0; b<8; ++b){
                int16_t py = y + by*8 + b;
                if(py<y || py>=yEnd){continue;}
                if(byte & (1<<b)){
                    dot(id, x+col, py, fillFg);           // fgColor (или WHITE и т.п.)
                }
                // фон не трогаем → прозрачная иконка
            }
        }
    }
}
//=================================================================================================
// 1.x. Кривая Безье (целочисленная версия, алгоритм Де Кастельжо)
// arr   = массив точек {x0,y0, x1,y1, x2,y2, ...}
// size  = количество контрольных точек (2..16)
// steps = число сегментов (чем больше, тем плавнее кривая)
// fill  = цвет (fgColor/bgColor/т.п.)

// Квадратичная Безье (3 точки)
//int16_t pts3[]={10,10,  60,50,  110,10};
//d.bezier(0,pts3,3,64,RT_HW_OLED_FILL_ON);

// Кубическая Безье (4 точки)
//int16_t pts4[]={20,60,  40,10,  80,110, 120,60};
//d.bezier(0,pts4,4,64,RT_HW_OLED_FILL_ON);
// Можно использовать до 16 контрольных точек, всё работает на целых
//=================================================================================================
void RT_HW_OLED_Device::bezier(uint8_t id,int16_t* arr,uint8_t size,uint16_t steps,uint8_t fill){
    if(size<2 || size>16){return;}       //-- минимум 2 точки, максимум 16
    if(steps<1){steps=1;}
    if(!bitMap){return;}

    int16_t prevX=-1, prevY=-1;
    int16_t tmp[16*2]; //-- рабочий буфер (до 16 точек)

    for(uint16_t i=0;i<=steps;i++){
        // копируем исходные точки
        for(uint8_t j=0;j<size*2;j++){ tmp[j]=arr[j]; }

        // алгоритм Де Кастельжо
        for(uint8_t k=size-1;k>0;k--){
            for(uint8_t j=0;j<k*2;j+=2){
                tmp[j]   = (int16_t)(((steps-i)*tmp[j]   + i*tmp[j+2]) / steps);
                tmp[j+1] = (int16_t)(((steps-i)*tmp[j+1] + i*tmp[j+3]) / steps);
            }
        }

        int16_t x=tmp[0], y=tmp[1];
        if(prevX>=0 && prevY>=0){
            line(id,prevX,prevY,x,y,fill); //-- соединяем линии
        }
        prevX=x; prevY=y;
    }
}
//=================================================================================================