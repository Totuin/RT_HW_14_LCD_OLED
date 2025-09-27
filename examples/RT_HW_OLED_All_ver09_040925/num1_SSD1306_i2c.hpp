//=================================================================================================
//                                    i2c SSD1306  num1
//================================================================================================= 
  #define RT_HW_OLED_PERMIT_1
  static  RT_HW_STRUCT_I2C_DEV i2cDisp1;                  //--Инициализация структуры для работы с i2c;
  static  RT_HW_OLED_I2C_Bus   busDisp1(&i2cDisp1);       //--Абстрактная шина поверх структуры;
  static  RT_HW_OLED_Device       disp1;                  //--Объект дисплей (заполним позже);
//-------------------------------------------------------------------------------------------------
  RT_HW_DIRECT_TASK_A d1_taskSpeed(2500,5);   //--Управление выводом скорости;
  RT_HW_DIRECT_TASK_A d1_timeSpeed(2500,5);   //--Управление выводом времени работы;    
  RT_HW_DIRECT_TASK_A d1_timeCnt(2500,5);     //--Управление выводом счетчика;
  RT_HW_OLED_TEST     d1_test1;
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                        НАСТРОЙКА
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++  
void custom1(){   
  auto& d         =       d1; (void)d;  
  auto& busDisp   = busDisp1; (void)busDisp;
  auto& disp      =    disp1; (void)disp; 
  uint8_t numDev =         1; (void)numDev;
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
    uint8_t bus=0; uint8_t exp=0x70;  uint8_t channel=1;
    busDisp.setParamI2C     (d.num,0x3C,bus,exp,channel,400000UL);  //--num,addr,bus,expander,channel,speed;  
    oled.setParamDev_SSD1306(d.num,numDev);                         //--Установка параметров устройства;          
    oled.setOffSetY         (d.num,0);                              //--Корректировка вертикального смещения;   
    oled.setGramHeight      (d.num,64);                             //--Установка параметров устройства;  
    oled.setContrast        (d.num,0xFF);                           //--Установка контрастности; 
    oled.setQntField        (d.num,10);                             //--Установка лимита полей на устройстве;                      
    oled.setTypeRotate      (d.num,RT_HW_OLED_TYPE_ROTATE_180);     //--Установка поворота экрана;
  }                                            
};
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                            ВЫВОД
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void output1(){
  auto& base = RT_HW_Base;    (void)base;            
  auto& cns  = RT_HW_console; (void)cns;
  auto& oled = RT_HW_oled;    (void)oled;
  auto& d    = d1;            (void)d;        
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
    d.genCnt(2, 12, 0);                           //--Генератор: параметры: делитель 250ms,top,bottom); 
    if(d.run){   
  // --------------------------Выбор выводимого объекта--------------------------------------------
     if(d.cnt==0) { RT_HW_oled.clear(d.num,0,       0);} //--num,id,    fill; 
     if(d.cnt==2) { RT_HW_oled.clear(d.num,0,       1);} //--num,id,    fill;    
     if(d.cnt==4) { RT_HW_oled.clear(d.num,0,       0);} //--num,id,    fill;   
     if(d.cnt==6) { RT_HW_oled.clear(d.num,3,       1);} //--num,id,    fill; 
     if(d.cnt==8) { RT_HW_oled.clear(d.num,3,       0);} //--num,id,    fill; 
     if(d.cnt==10) { 
                    RT_HW_oled.dot  (d.num,1,    5,20,3);  //--num,   x,y,fill; 
                    RT_HW_oled.dot  (d.num,1,   20,20,3);
                    RT_HW_oled.dot  (d.num,1,   40,20,3);
                    RT_HW_oled.dot  (d.num,1,   60,20,3);
                    RT_HW_oled.dot  (d.num,1,   80,20,3);    
                    RT_HW_oled.dot  (d.num,1,  100,20,3);
                    RT_HW_oled.dot  (d.num,1,  127,20,3);                                                                
    }
        
  // --------------------------End   выводимого объекта--------------------------------------------              
   }                   
 
//  RT_HW_oled.sendBuffer(d.num,0,0,d.run); //----Отправляем буфер в дисплей  
     RT_HW_oled.sendPacket(d.num,0,0,d.run); //----Отправляем буфер в дисплей  
}
//=================================================================================================

     
               
 /*    
     if(d.cnt==0) { RT_HW_oled.clear(d.num,0,       0);} //--num,id,    fill;             
     if(d.cnt==1) { 
                    RT_HW_oled.dot  (d.num,1,    5,20,3);  //--num,   x,y,fill; 
                    RT_HW_oled.dot  (d.num,1,   20,20,3);
                    RT_HW_oled.dot  (d.num,1,   40,20,3);
                    RT_HW_oled.dot  (d.num,1,   60,20,3);
                    RT_HW_oled.dot  (d.num,1,   80,20,3);    
                    RT_HW_oled.dot  (d.num,1,  100,20,3);
                    RT_HW_oled.dot  (d.num,1,  127,20,3);                                                                
    }
    if(d.cnt==2) {RT_HW_oled.lineH  (d.num,1,   23,0,120,1);}  //--num,   y,x0,x1,fill; 
    if(d.cnt==3) {RT_HW_oled.lineV  (d.num,      0,0, 70,1);}  //--num,   x,y0,y1,fill;     
    if(d.cnt==4) {RT_HW_oled.lineV  (d.num,1,    3,0, 70,1);}  //--num,   x,y0,y1,fill;  
    
    if(d.cnt==6) {RT_HW_oled.dot   (d.num,2,  5,30,4);  //--num,id,x,y,fill; 
                    RT_HW_oled.dot  (d.num,2, 25,30,4);
                    RT_HW_oled.dot  (d.num,2, 45,30,4);
                    RT_HW_oled.dot  (d.num,2, 65,30,4);
                    RT_HW_oled.dot  (d.num,2, 85,30,4);    
                    RT_HW_oled.dot  (d.num,2,105,30,4);
                    RT_HW_oled.dot  (d.num,2,127,30,4);                   
    }
    if(d.cnt==8) {RT_HW_oled.clear(d.num,1,       0);} //--num,id,fill;  
    */

 /*
     if(d.cnt==0){String str; RT_HW_oled.setCyrillic(d.num,1);
                  
                  RT_HW_oled.setCursor(d.num,0,0);    str=String("C=")+String(RT_HW_Base.getShedSpeed());           RT_HW_oled.print(d.num, str.c_str(),2); 
                  RT_HW_oled.setCursor(d.num,105,4);  str=String(oled.getNumDev(d.num))+String("n=")+String(d.num); RT_HW_oled.print(d.num, str.c_str(),1); 
                  RT_HW_oled.setCursor(d.num,0,16);   str=String("t=")+String(d.test++);                            RT_HW_oled.print(d.num, str.c_str(),1);
                 }
     if(d.cnt==1){RT_HW_oled.circle   (d.num,  60, 32,    15, 2);} 
     if(d.cnt==2){RT_HW_oled.circle   (d.num,  60, 32,    15, 1);}  
     if(d.cnt==3){RT_HW_oled.circle   (d.num,  60, 32,     6, 0);}       
     if(d.cnt==4){RT_HW_oled.circle   (d.num,  60, 32,    10, 0);}   
     if(d.cnt==5){RT_HW_oled.lineH(d.num,0,54,0,120);
                  RT_HW_oled.setCursor(d.num,0,56); RT_HW_oled.print(d.num, "Привет FLProg++",1);}
 */      
