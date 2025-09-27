//=================================================================================================
//                                i2c SSD1306  num2
//================================================================================================= 
  #define RT_HW_OLED_PERMIT_2
  static  RT_HW_STRUCT_I2C_DEV i2cDisp2;                  //--Инициализация структуры для работы с i2c;
  static  RT_HW_OLED_I2C_Bus   busDisp2(&i2cDisp2);       //--Абстрактная шина поверх структуры;
  static  RT_HW_OLED_Device       disp2;                  //--Объект дисплей (заполним позже);
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                        НАСТРОЙКА
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++   
void custom2(){   
  auto& d         =       d2; (void)d;  
  auto& busDisp   = busDisp2; (void)busDisp;
  auto& disp      =    disp2; (void)disp; 
  uint8_t numDev =         2; (void)numDev;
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
    uint8_t bus=0; uint8_t exp=0x70;  uint8_t channel=2;
    busDisp.setParamI2C     (d.num,0x3C,bus,exp,channel,400000UL);  //--num,addr,bus,expander,channel,speed;  
    oled.setParamDev_SSD1306(d.num,numDev);                     //--Установка параметров устройства;          
    oled.setContrast        (d.num,0xFF);                       //--Установка контрастности; 
    oled.setOffSetY         (d.num,0);                          //--Корректировка вертикального смещения;
    oled.setGramHeight      (d.num,64);                         //--Установка параметров устройства;    
    oled.setQntField        (d.num,10);                         //--Установка лимита полей на устройстве;                      
    oled.setTypeRotate      (d.num,RT_HW_OLED_TYPE_ROTATE_180); //--Установка поворота экрана;
  }                                            
};
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                            ВЫВОД
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void output2(){
  auto& base = RT_HW_Base;     (void)base;            
  auto& oled = RT_HW_oled;     (void)oled;
  auto& d    = d2;             (void)d;        
//-------------------Ожидание настройки устройства и аастройка полей-------------------------------
  if(!d.customField){
    if(!d.custom){return;}                                            //--Выход если устройство настроено;
        d.customField=1;                                              //--Флаг настройки полей; 
      oled.allocFieldMain(d.num, 1, 0, 0, 90, 10);                    //--x,y(левая верхняя точка),width,height;
      oled.allocFieldMain(d.num, 5, 0, 20, oled.getWidth(d.num), 10); //--
  }     
//-------------------------------------------------------------------------------------------------
    d.genCnt(2, 6, 0);                           //--Генератор: параметры: делитель 250ms,top,bottom); 
    if(d.run){   
  // --------------------------Выбор выводимого объекта--------------------------------------------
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
     if(d.cnt==5){RT_HW_oled.setCursor(d.num,0,56); RT_HW_oled.print(d.num, "Привет EIS--",1);}}                   
 
//  RT_HW_oled.sendBuffer(d.num,0,0,d.run); //----Отправляем буфер в дисплей  
     RT_HW_oled.sendPacket(d.num,0,0,d.run); //----Отправляем буфер в дисплей  
}
//=================================================================================================
