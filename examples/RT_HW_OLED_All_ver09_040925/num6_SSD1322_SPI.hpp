//=================================================================================================
//                                SPI SSD1322  num6
//================================================================================================= 
  #define RT_HW_OLED_PERMIT_6
  static  RT_HW_STRUCT_SPI_DEV spiDisp6;                  //--Инициализация структуры для работы с SPI;
  static  RT_HW_OLED_SPI_Bus   busDisp6(&spiDisp6);       //--Абстрактная шина поверх структуры;
  static  RT_HW_OLED_Device       disp6;                  //--Объект дисплей (заполним позже);
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                        НАСТРОЙКА
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++   
void custom6(){   
  auto& d         =       d6; (void)d;  
  auto& busDisp   = busDisp6; (void)busDisp;
  auto& disp      =    disp6; (void)disp; 
  uint8_t numDev =         6; (void)numDev;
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
    busDisp.setParamSPI(d.num,0,20,13,11,8000000UL);            //--num,bus,cs,dc,rst,speed;
    oled.setParamDev_SSD1322(d.num,numDev);                     //--Установка параметров устройства;     
    oled.setOffSetX(d.num,0);                                   //--Корректировка по оси X (при повороте);
    oled.setContrast(d.num,255);                                //--Установка контрастности; 
    oled.setQntField(d.num,10);                                 //--Установка лимита полей на устройстве;                      
    oled.setTypeRotate(d.num,RT_HW_OLED_TYPE_ROTATE_0);         //--Установка поворота экрана   
  }                                            
};
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                            ВЫВОД
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void output6(){
  auto& base = RT_HW_Base;     (void)base;            
  auto& oled = RT_HW_oled;     (void)oled;
  auto& d    = d6;             (void)d;        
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
                  RT_HW_oled.setCursor(d.num,205,4);  str=String(oled.getNumDev(d.num))+String("n=")+String(d.num); RT_HW_oled.print(d.num, str.c_str(),1); 
                  RT_HW_oled.setCursor(d.num,0,16);   str=String("t=")+String(d.test++);                            RT_HW_oled.print(d.num, str.c_str(),1);
                 }
     if(d.cnt==1){RT_HW_oled.circle   (d.num,  120, 32,    15, 2);} 
     if(d.cnt==2){RT_HW_oled.circle   (d.num,  120, 32,    15, 1);}  
     if(d.cnt==3){RT_HW_oled.circle   (d.num,  120, 32,     6, 0);}       
     if(d.cnt==4){RT_HW_oled.circle   (d.num,  120, 32,    10, 0);}   
     if(d.cnt==5){RT_HW_oled.setCursor(d.num,0,56); RT_HW_oled.print(d.num, "Привет EIS+FLProg 9.5.8 Развитие++",1);}}                   
 
     RT_HW_oled.sendBuffer(d.num,0,0,d.run); //----Отправляем буфер в дисплей  
//     RT_HW_oled.sendPacket(d.num,0,0,d.run); //----Отправляем буфер в дисплей  
}
//=================================================================================================




/*
//=================================================================================================
//                                SPI SSD1322  num6
//================================================================================================= 
  #define RT_HW_OLED_PERMIT_num6
//=================================================================================================
//                                  Объявления (секция DECLARE)
//=================================================================================================
  static   RT_HW_STRUCT_SPI_DEV spiDisp6;             //--Инициализация структуры для работы с SPI;
  static   RT_HW_OLED_SPI_Bus   busDisp6(&spiDisp6);  //--Абстрактная шина поверх структуры;
  static   RT_HW_OLED_Device    disp6;                //--Объект дисплей 5 (заполним позже);
  uint8_t  custom6=0;                                 //--Состояние настройки оборудования;  
//=================================================================================================
//                                    Функция настройки
//=================================================================================================    
void num6_custom(){  
  if(custom6){return;}
  custom6=1;             
  auto& oled = RT_HW_oled;     (void)oled;
//----------------------------------Добавление устройства------------------------------------------     
  disp6.bus=&busDisp6;                                  //--Заполнение указателя;     
  uint8_t num=0,  numDisp=6;                            //--Временные переменные: логический номер, номер в тесте;
  num=num6=oled.addDevice(&disp6);                      //--Добавление устройства;
//---------------------------------Настройка устройства--------------------------------------------
  if(num){                              
    busDisp6.setParamSPI(num,0,20,13,12,8000000UL);     //--num,bus,cs,dc,rst,speed; 
    oled.setParamDev_SSD1322(num,numDisp);              //--Установка параметров устройства;         
    oled.setContrast(num,255);                          //--Установка контрастности; 
    oled.setQntField(num,10);                           //--Установка лимита полей на устройстве;                      
    oled.setTypeRotate(num,RT_HW_OLED_TYPE_ROTATE_0);   //--Установка поворота экрана;
  }                                            
};
//=================================================================================================
//                                    Функция заполнения и вывода
//================================================================================================= 
void num6_output(){
     auto& base = RT_HW_Base;     (void)base;
     auto& cns  = RT_HW_console;  (void)cns;              
     auto& oled = RT_HW_oled;     (void)oled;
  //------------------------------------------------------------------------------------------------  
    run_num6=0;
    if(ago_num6!=cnt_num6){ago_num6=cnt_num6; run_num6=1;}  
    if(run_num6){  
      //cns.outTest(String("num6_output() cnt="),cnt_num6);
  // --------------------------Выбор выводимого объекта--------------------------------------------
     if(cnt_num6==0) {RT_HW_oled.clear    (num6,0);
                      String str;
                      RT_HW_oled.setCyrillic(num6,1);
                      RT_HW_oled.setCursor(num6,0,0);
                      str=String("R=")+String(RT_HW_Base.getShedSpeed());
                      RT_HW_oled.print    (num6, str.c_str(),2); 
                      RT_HW_oled.setCursor(num6,205,4);  
                      str=String("6n=")+String(num6);                     
                      RT_HW_oled.print    (num6, str.c_str(),1);    
                      RT_HW_oled.rect     (num6,  50,  30, 100, 40, 2);
                                            
                     }  
//     if(cnt_num6==1) {oled.clear(num6, 1);}     
//     if(cnt_num6==2) {oled.clear(num6, 0);}
//     if(cnt_num6==3) {RT_HW_oled.rect     (num6,  50,  30, 100, 40, 2);}  //--x0,y0 - левый верхний угол; x1,y1 - правый нижний угол; agg-заливка;
//     if(cnt_num6==4) {RT_HW_oled.rect     (num6,  50,  30, 100, 40, 0);}          
//     if(cnt_num6==5) {RT_HW_oled.rect     (num6,  50,  30, 100, 40, 1);}      
//     if(cnt_num6==6) {RT_HW_oled.rect     (num6,  50,  30, 100, 40, 0);}   
     
     
//     if(cnt_num6==3) {oled.dot  (num6, 10, 10, 1);}
//    if(cnt_num6==4) {oled.clear(num6, 0);}      
//     if(cnt_num6==5) {oled.lineH(num6, 20,  0,127, 1);}

     
    
 //    if(cnt_num6==4) {RT_HW_oled.lineH(num6, 16, 0, 3, 1);}   // page = 2
 //    if(cnt_num6==5) {RT_HW_oled.lineH(num6, 24, 0, 3, 1);}   // page = 3
 //    if(cnt_num6==6) {RT_HW_oled.lineH(num6, 32, 0, 3, 1);}  // page = 0
     if(cnt_num6==7) {RT_HW_oled.lineH(num6, 40, 0, 3, 1);}  // page = 1
     if(cnt_num6==8) {RT_HW_oled.lineH(num6, 48, 0, 3, 1);}   // page = 2
     if(cnt_num6==9) {RT_HW_oled.lineH(num6, 56, 0, 3, 1);}   // page = 3     
   
     
//     if(cnt_num6==1) {RT_HW_oled.lineH    (num6, 16,  0, 3,     1);}         
//     if(cnt_num6==2) {RT_HW_oled.lineV    (num6, 20, 10, 50,     1);}   
//     if(cnt_num6==3) {RT_HW_oled.line     (num6, 10, 10, 50, 60, 1);}
//     if(cnt_num6==4) {RT_HW_oled.rect     (num6,  5,  5, 40, 40, 2);}  //--x0,y0 - левый верхний угол; x1,y1 - правый нижний угол; agg-заливка;
//     if(cnt_num6==5) {RT_HW_oled.rect     (num6,  5,  5, 40, 40, 0);}          
//     if(cnt_num6==6) {RT_HW_oled.rect     (num6,  5,  5, 40, 40, 1);}      
//     if(cnt_num6==7) {RT_HW_oled.roundRect(num6, 45, 45, 120,60, 1);}                          
  }
//      RT_HW_oled.sendBuffer(num6,0,0,run_num6); //----Отправляем буфер в дисплей  
    RT_HW_oled.sendPacket(num6,0,0,run_num6); //----Отправляем буфер в дисплей  
}
*/
//=================================================================================================
