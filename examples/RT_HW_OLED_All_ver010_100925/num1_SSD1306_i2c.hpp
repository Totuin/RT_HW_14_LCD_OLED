//=================================================================================================
//                                    i2c SSD1306  num1
//================================================================================================= 
  #define RT_HW_OLED_PERMIT_1
  static  RT_HW_STRUCT_I2C_DEV i2cDisp1;                  //--Инициализация структуры для работы с i2c;
  static  RT_HW_OLED_I2C_Bus   busDisp1(&i2cDisp1);       //--Абстрактная шина;
  static  RT_HW_OLED_Device       disp1;                  //--Объект дисплей (заполним позже);
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                        НАСТРОЙКА
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++  
void custom1(){   
  auto& tst         =      t1; (void)tst;     //--Структура для тестирования (RT_HW_OLED_TEST dx);
  auto& busDisp   = busDisp1; (void)busDisp;  //--Переобозначаем абстрактную шину (для удобства в скетче);
  auto& disp      =    disp1; (void)disp;     //--Переобозначаем объект дисплей (для удобства в скетче);
  auto& oled = RT_HW_oled;    (void)oled;     //--
  auto& cns  = RT_HW_console; (void)cns;      //--   
  uint8_t numDev =         1; (void)numDev;   //--Устанавливаем тестовый номер дисплея(для идентификации в логах);
  //-----------------------------------------------------------------------------------------------   
  if(tst.custom){return;}             //--Выход если устройство настроено;  
    tst.custom=1;                     //--Установка флага настройки устройства; 
    disp.bus=&busDisp;                //--Привязка шины к устройству (до setParamDev_*);                                              
    tst.num=oled.addDevice(&disp);    //--Регистрация логического устройства с сохранением номера tst.num;                                           
    //---------------------------------------------------------------------------------------------
    //                                    Настройка устройства
    //---------------------------------------------------------------------------------------------
    if(tst.num){                      //--Проверка доступности устройства;                            
      auto &d = *oled.dev[tst.num];   //--Указатель на устройства; 
      //----------------------------------Установка параметров шины--------------------------------  //
//    busDisp.setParamI2C     (d.num,0x3C,bus,exp,channel,400000UL);  //--num,addr,bus,expander,channel,speed;  
//    oled.setParamDev_SSD1306(d.num,numDev);                     //--Установка параметров устройства;  
      busDisp.setPinRST(20);         //--Пин RST (=255 -пин не используется); 
      busDisp.setPinBLK(21);         //--Пин BLK (=255 -пин не используется); 
      busDisp.setSpeed(400000UL);     //--Скорость шины (по умолчанию скорость определемая типом процессора);
    //busDisp.setExpander(0x70,1);    //--Адрес расширителя типа TCA9584A(обычно 0x70-0x77), номер канала расширителя(1-8);   
      busDisp.setParamI2C(tst.num,0x3C,0);    //--Адрес, номер шины;
    //----------------------------------Установка устройства-------------------------------------------
      d.setParamDev_SSD1306(tst.num,numDev);          //--Установка параметров устройства; 
    //----------------------------------Корректировка параметров устройства----------------------------
      d.offSetY         =0;                           //--Корректировка вертикального смещения; 
      d.gramHeight      =64;                          //--Установка параметров устройства;  
      d.contrast        =0xFF;                        //--Установка контрастности; 
      d.qntField        =10;                          //--Установка лимита полей на устройстве;                      
      d.typeRotate      =RT_HW_OLED_TYPE_ROTATE_180;  //--Установка поворота экрана;    
  }                                            
};
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                            ВЫВОД
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void output1(){
  auto& base = RT_HW_Base;    (void)base;            
  auto& cns  = RT_HW_console; (void)cns;
  auto& oled = RT_HW_oled;    (void)oled;
  auto& tst    = t1;          (void)tst;    
  if(!oled.checkDev(tst.num)){return;}   
  auto &d = *oled.dev[tst.num];   //--Указатель на устройства;   
//-------------------------------------------------------------------------------------------------
    tst.genCnt(2, 2, 0);                           //--Генератор: параметры: делитель 250ms,top,bottom); 
    if(tst.run & d.permitExt){   
  // --------------------------Выбор выводимого объекта--------------------------------------------
     if(tst.cnt==0) { d.clear(0, 0); cns.outTest(String("Output1 cnt="),tst.cnt);} //--num,id,    fill; 
     if(tst.cnt==2) { d.clear(0, 1); cns.outTest(String("Output1 cnt="),tst.cnt);}  //--num,id,    fill;    
   }                   
  // --------------------------End   выводимого объекта--------------------------------------------  
//  RT_HW_oled.sendBuffer(tst.num,0,0,tst.run); //----Отправляем буфер в дисплей;
  RT_HW_oled.sendPacket(tst.num,0,0,tst.run); //----Отправляем буфер в дисплей  
};
//=================================================================================================


//-------------------------------------------------------------------------------------------------
//  RT_HW_DIRECT_TASK_A t1_taskSpeed(2500,5);   //--Управление выводом скорости;
//  RT_HW_DIRECT_TASK_A t1_timeSpeed(2500,5);   //--Управление выводом времени работы;    
//  RT_HW_DIRECT_TASK_A t1_timeCnt(2500,5);     //--Управление выводом счетчика;
//  RT_HW_OLED_TEST     t1_test1;
//-------------------Ожидание настройки устройства и настройка полей-------------------------------
// if(!tst.customField){
//    if(!tst.custom){return;}                                        //--Выход если устройство не настроено;
//        tst.customField=1;                                          //--Флаг настройки полей; 
//        uint16_t width=d.width;                        //--Ширина дисплея;
//     //-------------------------------------------------------------------------------------------
//        d.allocFieldMain(1, 0,  0, width, 25);              //--num,id: x,y(левая верхняя точка),width,height;
//        d.allocFieldMain(2, 0, 30, width, 25);              //--num,id: x,y(левая верхняя точка),width,height; 
//        d.allocFieldMain(3, 50,30, 32, 10);                //--num,id: x,y(левая верхняя точка),width,height;             
//  }  
     
/*
     if(tst.cnt==4) { d.clear(0, 0); cns.outTest(String("Output1 cnt="),tst.cnt);
                    }  //--num,id,    fill;   
     if(tst.cnt==6) { d.clear(3, 1); cns.outTest(String("Output1 cnt="),tst.cnt);
                    }  //--num,id,    fill; 
     if(tst.cnt==8) { d.clear(3, 0); cns.outTest(String("Output1 cnt="),tst.cnt);
                    }  //--num,id,    fill; 
     if(tst.cnt==10){ RT_HW_oled.dot  (d.num,1,    5,20,3);  //--num,   x,y,fill; 
                      RT_HW_oled.dot  (d.num,1,   20,20,3);
                      RT_HW_oled.dot  (d.num,1,   40,20,3);
                      RT_HW_oled.dot  (d.num,1,   60,20,3);
                      RT_HW_oled.dot  (d.num,1,   80,20,3);    
                      RT_HW_oled.dot  (d.num,1,  100,20,3);
                      RT_HW_oled.dot  (d.num,1,  127,20,3);
                      cns.outTest(String("Output1 cnt="),tst.cnt);                                                               
                    }
*/  
//  RT_HW_oled.sendPacket(d.num,0,0,d.run); //----Отправляем буфер в дисплей 
             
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
