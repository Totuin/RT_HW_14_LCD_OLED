//=================================================================================================
//                                    i2c SSD1306  num4
//================================================================================================= 
  #define RT_HW_OLED_PERMIT_4
  static  RT_HW_STRUCT_I2C_DEV i2cDisp4;                  //--Инициализация структуры для работы с i2c;
  static  RT_HW_OLED_I2C_Bus   busDisp4(&i2cDisp4);       //--Абстрактная шина поверх структуры;
  static  RT_HW_OLED_Device       disp4;                  //--Объект дисплей (заполним позже);
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                        НАСТРОЙКА
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++  
void custom4(){   
  auto& d         =       d4; (void)d;  
  auto& busDisp   = busDisp4; (void)busDisp;
  auto& disp      =    disp4; (void)disp; 
  uint8_t numDev =         4; (void)numDev;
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
    busDisp.setParamI2C     (d.num,0x3D,0,0x70,2,400000UL);    //--num,addr,bus,expander,channel,speed;  
    oled.setParamDev_SSD1306(d.num,numDev);                     //--Установка параметров устройства;          
    oled.setContrast        (d.num,0xFF);                       //--Установка контрастности; 
    oled.setQntField        (d.num,10);                         //--Установка лимита полей на устройстве;                      
    oled.setTypeRotate      (d.num,RT_HW_OLED_TYPE_ROTATE_180); //--Установка поворота экрана;
  }                                            
};
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                            ВЫВОД
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void output4(){
  auto& base = RT_HW_Base;     (void)base;            
  auto& oled = RT_HW_oled;     (void)oled;
  auto& d    = d4;             (void)d;        
//-------------------Ожидание настройки устройства и аастройка полей-------------------------------
  if(!d.customField){
    if(!d.custom){return;}                                            //--Выход если устройство настроено;
        d.customField=1;                                              //--Флаг настройки полей; 
      oled.allocFieldMain(d.num, 1, 0, 0, 90, 10);                    //--x,y(левая верхняя точка),width,height;
      oled.allocFieldMain(d.num, 5, 0, 20, oled.getWidth(d.num), 10); //--
  }     
//-------------------------------------------------------------------------------------------------
    d.genCnt(1, 11, 0);                           //--Генератор: параметры: делитель 250ms,top,bottom); 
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
     if(d.cnt==5){RT_HW_oled.setCursor(d.num,0,56); RT_HW_oled.print(d.num, "Привет FLProg+EIS",1);}}                   
 
//  RT_HW_oled.sendBuffer(d.num,0,0,d.run); //----Отправляем буфер в дисплей  
     RT_HW_oled.sendPacket(d.num,0,0,d.run); //----Отправляем буфер в дисплей  
}
//=================================================================================================





/*
//=================================================================================================
//                                i2c SSD1306  num4
//================================================================================================= 
  #define RT_HW_OLED_PERMIT_num4
//=================================================================================================
//                                  Объявления (секция DECLARE)
//=================================================================================================
  static  RT_HW_STRUCT_I2C_DEV i2cDisp4;                //--Инициализация структуры для работы с i2c;
  static  RT_HW_OLED_I2C_Bus   busDisp4(&i2cDisp4);     //--Абстрактная шина поверх структуры;
  static  RT_HW_OLED_Device    disp4;                   //--Объект дисплей (заполним позже);
  uint8_t custom4=0;                                    //--Состояние настройки оборудования;  
//=================================================================================================
//                                    Функция настройки
//=================================================================================================    
void num4_custom(){   
  if(custom4){return;}
  custom4=1;             
  auto& oled = RT_HW_oled;     (void)oled;
//----------------------------------Добавление устройства------------------------------------------
  disp4.bus=&busDisp4;                                  //--Заполнение указателя;     
  uint8_t num=0, numDisp=4;                             //--Временные переменные: логический номер, номер в тесте;
  num=num4=oled.addDevice(&disp4);                      //--Добавление устройства;     
//---------------------------------Настройка устройства--------------------------------------------
  if(num){                              
    busDisp4.setParamI2C(num,0x3D,1,255,255,800000UL);  //--num,addr,bus,expander,channel,speed; 
    oled.setParamDev_SSD1306(num,numDisp);                //--Установка параметров устройства;         
    oled.setContrast(num,0x7F);                         //--Установка контрастности; 
    oled.setQntField(num,10);                           //--Установка лимита полей на устройстве;                      
    oled.setTypeRotate(num,RT_HW_OLED_TYPE_ROTATE_180); //--Установка поворота экрана; 
  }                                            
};
//=================================================================================================
//                                    Функция заполнения и вывода
//================================================================================================= 
void num4_output(){
     auto& base = RT_HW_Base;     (void)base;
     auto& cns  = RT_HW_console;  (void)cns;              
     auto& oled = RT_HW_oled;     (void)oled;
  //------------------------------------------------------------------------------------------------   
    run_num4=0;
    if(ago_num4!=cnt_num4){ago_num4=cnt_num4; run_num4=1;}  
    if(run_num4){  
  // --------------------------Выбор выводимого объекта--------------------------------------------
     if(cnt_num4==0) {RT_HW_oled.clear    (num4,0);
                      String str;
                      RT_HW_oled.setCyrillic(num4,1);
                      RT_HW_oled.setCursor(num4,0,0);
                      str=String("C=")+String(RT_HW_Base.getShedSpeed());
                      RT_HW_oled.print    (num4, str.c_str(),2); 
                      RT_HW_oled.setCursor(num4,105,4);  
                      str=String("4n=")+String(num4);                     
                      RT_HW_oled.print    (num4, str.c_str(),1);                          
                     }
     if(cnt_num4==1) {RT_HW_oled.lineH    (num4, 50, 20,63,     1);}         
     if(cnt_num4==2) {RT_HW_oled.lineV    (num4, 20, 20, 50,     1);}   
     if(cnt_num4==3) {RT_HW_oled.line     (num4, 10, 20, 50, 60, 1);}
     if(cnt_num4==4) {RT_HW_oled.rect     (num4,  5, 20, 40, 40, 2);}  //--x0,y0 - левый верхний угол; x1,y1 - правый нижний угол; agg-заливка;
     if(cnt_num4==5) {RT_HW_oled.rect     (num4,  5, 20, 40, 40, 0);}          
     if(cnt_num4==6) {RT_HW_oled.rect     (num4,  5, 20, 40, 40, 1);}      
     if(cnt_num4==7) {RT_HW_oled.roundRect(num4, 45, 45, 120,60, 1);} 
     if(cnt_num4==8) {RT_HW_oled.clear    (num4,                 0);}
     if(cnt_num4==9) {RT_HW_oled.rect     (num4,  10, 20, 40, 40, 1);}   
     if(cnt_num4==10){RT_HW_oled.circle   (num4,  60, 30,    30, 2);} 
     if(cnt_num4==11){RT_HW_oled.circle   (num4,  60, 30,    30, 1);}  
     if(cnt_num4==12){RT_HW_oled.circle   (num4,  60, 30,     8, 0);}       
     if(cnt_num4==13){RT_HW_oled.circle   (num4,  60, 30,    16, 0);}                             
     if(cnt_num4==14){RT_HW_oled.drawIcon (num4,  80, 10,  32, 32,1,icon1_32x32);} 
     if(cnt_num4==15){RT_HW_oled.clear    (num4,                 1);}   
     if(cnt_num4==16){RT_HW_oled.drawIcon (num4,  80, 10,  32, 32,0, icon1_32x32);}
     if(cnt_num4==17){RT_HW_oled.clear    (num4,                 0);}     
     //--ТРЕУГОЛЬНИК: x0,y0 первая вершина;x1,y1 вторая вершина; x2,y2 третья вершина;
     if(cnt_num4==18){RT_HW_oled.triangle (num4, 50, 5, 20, 30, 40, 60,2);}    //--Только контур;
     if(cnt_num4==20){RT_HW_oled.triangle (num4, 50, 5, 20, 30, 40, 60,1);}    //--Заполнение;
     if(cnt_num4==21){RT_HW_oled.triangle (num4, 50, 5, 20, 30, 40, 60,0);}    //--Очистка;     

     if(cnt_num4==22){RT_HW_oled.diamond  (num4, 60, 30, 80, 40, 2);}    //--Только контур;
     if(cnt_num4==23){RT_HW_oled.diamond  (num4, 60, 30, 80, 40, 1);}     //--Заполнение;
     if(cnt_num4==24){RT_HW_oled.diamond  (num4, 60, 30, 80, 40, 0);}    //--Очистка;
     if(cnt_num4==25){RT_HW_oled.ellipse  (num4, 60, 30, 80, 40, 2);}     //--Только контур;
     if(cnt_num4==26){RT_HW_oled.ellipse  (num4, 60, 30, 80, 40, 1);}   //--Заполнение;
     if(cnt_num4==27){RT_HW_oled.ellipse  (num4, 60, 30, 80, 40, 0);}    //--Очистка; 
     if(cnt_num4==28){RT_HW_oled.circle   (num4, 60, 30,     30, 1); 
                      RT_HW_oled.circle   (num4, 60, 30,     10, 0);}           
     if(cnt_num4==29){RT_HW_oled.clear         (num4,                 0);}   
     if(cnt_num4==30){RT_HW_oled.setCyrillic(num4,1);
                      RT_HW_oled.setCursor(num4,0,0);
                      RT_HW_oled.print    (num4, "Hello",4);
                     } 
     if(cnt_num4==31){RT_HW_oled.setCyrillic(num4,1);
                      RT_HW_oled.setCursor(num4,0,40);
                      String str=String("time,speed=")+String(RT_HW_Base.getShedMotoSec())+String(',')+String(RT_HW_Base.getShedSpeed());
                      RT_HW_oled.print    (num4, str.c_str(),1);}  
     if(cnt_num4==32){RT_HW_oled.setCursor(num4,0,56);
                      RT_HW_oled.print    (num4, "Привет FLProg",1);                 
                      //RT_HW_oled.printAligned      (num4, "Сергей+FLProg",20,54,80,1);
                     } 
  }
//    RT_HW_oled.sendBuffer(num4,0,0,run_num4); //----Отправляем буфер в дисплей  
      RT_HW_oled.sendPacket(num4,0,0,run_num4); //----Отправляем буфер в дисплей  
}
//=================================================================================================
*/
