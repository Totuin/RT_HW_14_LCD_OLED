//=================================================================================================
//                                i2c SSD1309  num3
//================================================================================================= 
  #define RT_HW_OLED_PERMIT_3
  static  RT_HW_STRUCT_I2C_DEV i2cDisp3;                  //--Инициализация структуры для работы с i2c;
  static  RT_HW_OLED_I2C_Bus   busDisp3(&i2cDisp3);       //--Абстрактная шина поверх структуры;
  static  RT_HW_OLED_Device       disp3;                  //--Объект дисплей (заполним позже);
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                        НАСТРОЙКА
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++   
void custom3(){   
  auto& d         =       d3; (void)d;  
  auto& busDisp   = busDisp3; (void)busDisp;
  auto& disp      =    disp3; (void)disp; 
  uint8_t numDev =         3; (void)numDev;
  //-----------------------------------------------------------------------------------------------   
  auto& oled = RT_HW_oled;    (void)oled;
  auto& cns  = RT_HW_console; (void)cns;    
  if(d.custom){return;}                                         //--Выход если устройство настроено;    
     d.custom=1;                                                //--Установка флага настройки устройства;
//---------------------------------Добавление устройства-------------------------------------------
  disp.bus=&busDisp;                                            //--Заполнение указателя;   
  d.num=oled.addDevice(&disp);                                  //--Добавление устройства;            
//---------------------------------Настройка устройства--------------------------------------------
  if(d.num){                              
    busDisp.setParamI2C     (d.num,0x3C,0,255,255,400000UL);    //--num,addr,bus,expander,channel,speed;  
    oled.setParamDev_SSD1309(d.num,numDev);                     //--Установка параметров устройства;          
    oled.setOffSetY         (d.num,0);                          //--Корректировка вертикального смещения;
    oled.setContrast        (d.num,0x7F);                       //--Установка контрастности; 
    oled.setQntField        (d.num,10);                         //--Установка лимита полей на устройстве;                      
    oled.setTypeRotate      (d.num,RT_HW_OLED_TYPE_ROTATE_0); //--Установка поворота экрана;
  }                                            
};
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                            ВЫВОД
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void output3(){
  auto& base = RT_HW_Base;     (void)base;            
  auto& oled = RT_HW_oled;     (void)oled;
  auto& d    = d3;             (void)d;        
//-------------------Ожидание настройки устройства и аастройка полей-------------------------------
  if(!d.customField){
    if(!d.custom){return;}                                            //--Выход если устройство настроено;
        d.customField=1;                                              //--Флаг настройки полей; 
      oled.allocFieldMain(d.num, 1, 0, 0, 90, 10);                    //--x,y(левая верхняя точка),width,height;
      oled.allocFieldMain(d.num, 5, 0, 20, oled.getWidth(d.num), 10); //--
  }     
//-------------------------------------------------------------------------------------------------
    d.genCnt(2, 40, 0);                           //--Генератор: параметры: делитель 250ms,top,bottom); 
    if(d.run){   
  // --------------------------Выбор выводимого объекта--------------------------------------------
     if(d.cnt==0){String str; RT_HW_oled.setCyrillic(d.num,1);
                  RT_HW_oled.clear(d.num,0);
                  RT_HW_oled.setCursor(d.num,0,0);    str=String("C=")+String(RT_HW_Base.getShedSpeed());           RT_HW_oled.print(d.num, str.c_str(),2); 
                  RT_HW_oled.setCursor(d.num,105,4);  str=String(oled.getNumDev(d.num))+String("n=")+String(d.num); RT_HW_oled.print(d.num, str.c_str(),1); 
                  }
     if(d.cnt==1) {RT_HW_oled.lineH    (d.num, 50, 20,127,     1);}         
     if(d.cnt==2) {RT_HW_oled.lineV    (d.num, 20, 10, 50,     1);}   
     if(d.cnt==3) {RT_HW_oled.line     (d.num, 10, 10, 50, 60, 1);}
     if(d.cnt==4) {RT_HW_oled.clear    (d.num, 0);  RT_HW_oled.rect(d.num,  5,  5, 40, 40, 2);}  //--x0,y0 - левый верхний угол; x1,y1 - правый нижний угол; agg-заливка;
     if(d.cnt==5) {RT_HW_oled.rect     (d.num,  5,  5, 40, 40, 0);}          
     if(d.cnt==6) {RT_HW_oled.rect     (d.num,  5,  5, 40, 40, 1);}      
     if(d.cnt==7) {RT_HW_oled.roundRect(d.num, 45, 45, 120,60, 1);} 
     if(d.cnt==8) {RT_HW_oled.clear    (d.num,                 0);}
     if(d.cnt==9) {RT_HW_oled.rect     (d.num,  10,10, 40, 40, 1);}   
     if(d.cnt==10){RT_HW_oled.circle   (d.num,  60, 30,    30, 2);} 
     if(d.cnt==11){RT_HW_oled.circle   (d.num,  60, 30,    30, 1);}  
     if(d.cnt==12){RT_HW_oled.circle   (d.num,  60, 30,     8, 0);}       
     if(d.cnt==13){RT_HW_oled.circle   (d.num,  60, 30,    16, 0);}                             
     if(d.cnt==14){RT_HW_oled.drawIcon (d.num,  80, 10,  32, 32,1,icon1_32x32);} 
     if(d.cnt==15){RT_HW_oled.clear    (d.num,                 1);}   
     if(d.cnt==16){RT_HW_oled.drawIcon (d.num,  80, 10,  32, 32,0, icon1_32x32);}
     if(d.cnt==17){RT_HW_oled.clear    (d.num,                 0);}     
     //--ТРЕУГОЛЬНИК: x0,y0 первая вершина;x1,y1 вторая вершина; x2,y2 третья вершина;
     if(d.cnt==18){RT_HW_oled.triangle (d.num, 50, 5, 10, 30, 40, 60,2);}    //--Только контур;
     if(d.cnt==19){RT_HW_oled.triangle (d.num, 50, 5, 10, 30, 40, 60,1);}    //--Заполнение;
     if(d.cnt==20){RT_HW_oled.triangle (d.num, 50, 5, 10, 30, 40, 60,0);}    //--Очистка;     
     if(d.cnt==22){RT_HW_oled.diamond  (d.num, 60, 30, 80, 40, 2);}    //--Только контур;
     if(d.cnt==23){RT_HW_oled.diamond  (d.num, 60, 30, 80, 40, 1);}     //--Заполнение;
     if(d.cnt==24){RT_HW_oled.diamond  (d.num, 60, 30, 80, 40, 0);}    //--Очистка;
     if(d.cnt==25){RT_HW_oled.ellipse  (d.num, 60, 30, 80, 40, 2);}     //--Только контур;
     if(d.cnt==26){RT_HW_oled.ellipse  (d.num, 60, 30, 80, 40, 1);}   //--Заполнение;
     if(d.cnt==27){RT_HW_oled.ellipse  (d.num, 60, 30, 80, 40, 0);}    //--Очистка; 
     if(d.cnt==29){RT_HW_oled.clear    (d.num,0);   RT_HW_oled.circle(d.num,60,30,30,1);   RT_HW_oled.circle(d.num,60,30,10,0);}              
     if(d.cnt==31){RT_HW_oled.clear    (d.num,0); RT_HW_oled.setCursor(d.num,0,0);  RT_HW_oled.print(d.num,"Hello",2); RT_HW_oled.setCursor(d.num,0,16); RT_HW_oled.print(d.num,"  Давид!",2);} 
     if(d.cnt==32){String str=String("time,speed=")+String(RT_HW_Base.getShedMotoSec())+String(',')+String(RT_HW_Base.getShedSpeed());
                   RT_HW_oled.setCursor(d.num,0,40); RT_HW_oled.print(d.num, str.c_str(),1);}  
     if(d.cnt==33){RT_HW_oled.setCursor(d.num,0,56); RT_HW_oled.print(d.num, "Привет FLProg",1); } 
     if(d.cnt==34){RT_HW_oled.drawIcon (d.num,  94, 0,  32, 32,1,icon1_32x32);} 
//     if(d.cnt==40){RT_HW_oled.clear    (d.num, 0);}                 

  }  
//   RT_HW_oled.sendBuffer(d.num,0,0,d.run); //----Отправляем буфер в дисплей  
     RT_HW_oled.sendPacket(d.num,0,0,d.run); //----Отправляем буфер в дисплей  
}
//=================================================================================================
/*
     if(d.cnt==0){String str; RT_HW_oled.setCyrillic(d.num,1);
                  RT_HW_oled.clear(d.num,0);
                  RT_HW_oled.setCursor(d.num,0,0);    str=String("C=")+String(RT_HW_Base.getShedSpeed());           RT_HW_oled.print(d.num, str.c_str(),2); 
                  RT_HW_oled.setCursor(d.num,105,4);  str=String(oled.getNumDev(d.num))+String("n=")+String(d.num); RT_HW_oled.print(d.num, str.c_str(),1); 
                  RT_HW_oled.setCursor(d.num,0,16);   str=String("t=")+String(d.test++);                            RT_HW_oled.print(d.num, str.c_str(),1);
                 }
     if(d.cnt==1){RT_HW_oled.circle   (d.num,  60, 32,    15, 2);} 
     if(d.cnt==2){RT_HW_oled.circle   (d.num,  60, 32,    15, 1);}  
     if(d.cnt==3){RT_HW_oled.circle   (d.num,  60, 32,     6, 0);}       
     if(d.cnt==4){RT_HW_oled.circle   (d.num,  60, 32,    10, 0);}   
     if(d.cnt==5){RT_HW_oled.setCursor(d.num,0,56); RT_HW_oled.print(d.num, "Привет SSD1309++",1);}
                  
*/
