//=================================================================================================
//                                    i2c SSD1306  num8
//================================================================================================= 
  #define RT_HW_OLED_PERMIT_8
  static  RT_HW_STRUCT_I2C_DEV i2cDisp8;                  //--Инициализация структуры для работы с i2c;
  static  RT_HW_OLED_I2C_Bus   busDisp8(&i2cDisp8);       //--Абстрактная шина поверх структуры;
  static  RT_HW_OLED_Device       disp8;                  //--Объект дисплей (заполним позже);
//-------------------------------------------------------------------------------------------------
  RT_HW_DIRECT_TASK_A d8_taskSpeed(2500,5);   //--Управление выводом скорости;
  RT_HW_DIRECT_TASK_A d8_timeSpeed(2500,5);   //--Управление выводом времени работы;    
  RT_HW_DIRECT_TASK_A d8_timeCnt(2500,5);     //--Управление выводом счетчика;
  RT_HW_OLED_TEST     d8_test1;
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                        НАСТРОЙКА
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++  
void custom8(){   
  auto& d         =       d8; (void)d;  
  auto& busDisp   = busDisp8; (void)busDisp;
  auto& disp      =    disp8; (void)disp; 
  uint8_t numDev =         8; (void)numDev;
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
  //oled.setParamDev_SSD1306V(d.num,numDev);                     //--Установка параметров устройства;          
    oled.setParamDev_SSD1306(d.num,numDev);                     //--Установка параметров устройства; 
    oled.setOffSetY         (d.num,0);                          //--Корректировка вертикального смещения;
    oled.setHeight          (d.num,32);                         //--Установка параметров устройства;    
    oled.setContrast        (d.num,0xFF);                       //--Установка контрастности; 
    oled.setQntField        (d.num,10);                         //--Установка лимита полей на устройстве;                      
    oled.setTypeRotate      (d.num,RT_HW_OLED_TYPE_ROTATE_180); //--Установка поворота экрана;
  }                                            
};
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                            ВЫВОД
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void output8(){
  auto& base = RT_HW_Base;    (void)base;            
  auto& cns  = RT_HW_console; (void)cns;
  auto& oled = RT_HW_oled;    (void)oled;
  auto& d    = d8;            (void)d;        
//-------------------Ожидание настройки устройства и настройка полей-------------------------------
  if(!d.customField){
    if(!d.custom){return;}                                        //--Выход если устройство настроено;
        d.customField=1;                                          //--Флаг настройки полей; 
      uint16_t width=oled.getWidth(d.num);                        //--Ширина дисплея;
      //-------------------------------------------------------------------------------------------
        oled.allocFieldMain(d.num, 1, 0,  0, width, 25);              //--num,id: x,y(левая верхняя точка),width,height;
        oled.allocFieldMain(d.num, 2, 0, 30, width, 25);              //--num,id: x,y(левая верхняя точка),width,height; 
        oled.allocFieldMain(d.num, 3, 50,30, 32, 10);                //--num,id: x,y(левая верхняя точка),width,height;             
  }     
//-------------------------------------------------------------------------------------------------
    d.genCnt(2, 16, 0);                           //--Генератор: параметры: делитель 250ms,top,bottom); 
    if(d.run){   
  // --------------------------Выбор выводимого объекта--------------------------------------------
     if(d.cnt==0) { RT_HW_oled.clear(d.num,0,       0);} //--num,id,    fill; 
     if(d.cnt==2) { RT_HW_oled.clear(d.num,0,       1);} //--num,id,    fill;    
     if(d.cnt==4) { RT_HW_oled.clear(d.num,0,       0);} //--num,id,    fill;   
     if(d.cnt==6) { RT_HW_oled.clear(d.num,3,       1);} //--num,id,    fill; 
     if(d.cnt==8) { RT_HW_oled.clear(d.num,3,       0);} //--num,id,    fill; 
     if(d.cnt==10){ 
                    RT_HW_oled.dot  (d.num,1,    5,20,3);  //--num,   x,y,fill; 
                    RT_HW_oled.dot  (d.num,1,   20,20,3);
                    RT_HW_oled.dot  (d.num,1,   40,20,3);
                    RT_HW_oled.dot  (d.num,1,   60,20,3);
                    RT_HW_oled.dot  (d.num,1,   80,20,3);    
                    RT_HW_oled.dot  (d.num,1,  100,20,3);
                    RT_HW_oled.dot  (d.num,1,  127,20,3);                                                                
     }
     if(d.cnt==12){String str; RT_HW_oled.setCyrillic(d.num,1);
                  RT_HW_oled.clear(d.num,0);
                  RT_HW_oled.setCursor(d.num, 0,0);  str=String("C=")+String(RT_HW_Base.getShedSpeed());           RT_HW_oled.print(d.num, str.c_str(),1); 
                  RT_HW_oled.setCursor(d.num,90,0);  str=String(oled.getNumDev(d.num))+String("n=")+String(d.num); RT_HW_oled.print(d.num, str.c_str(),1); 
                  }
     
     
     if(d.cnt==14){RT_HW_oled.setCursor(d.num,0,22); RT_HW_oled.print(d.num, "Привет FLProg",1); } 
        
  // --------------------------End   выводимого объекта--------------------------------------------              
   }                   
 
//  RT_HW_oled.sendBuffer(d.num,0,0,d.run); //----Отправляем буфер в дисплей  
     RT_HW_oled.sendPacket(d.num,0,0,d.run); //----Отправляем буфер в дисплей  
}
//=================================================================================================
