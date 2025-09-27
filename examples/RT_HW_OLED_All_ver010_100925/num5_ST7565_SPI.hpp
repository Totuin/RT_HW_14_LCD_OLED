//=================================================================================================
//                                SPI ST7565  num5
//================================================================================================= 
  #define RT_HW_OLED_PERMIT_5
  static  RT_HW_STRUCT_SPI_DEV spiDisp5;                  //--Инициализация структуры для работы с SPI;
  static  RT_HW_OLED_SPI_Bus   busDisp5(&spiDisp5);       //--Абстрактная шина поверх структуры;
  static  RT_HW_OLED_Device       disp5;                  //--Объект дисплей (заполним позже);
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                        НАСТРОЙКА
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++   
void custom5(){   
  auto& d         =       d5; (void)d;  
  auto& busDisp   = busDisp5; (void)busDisp;
  auto& disp      =    disp5; (void)disp; 
  uint8_t numDev =         5; (void)numDev;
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
    busDisp.setParamSPI(d.num,0,17,15,14,8000000UL);            //--num,bus,cs,dc,rst,speed;
    oled.setParamDev_ST7565(d.num,numDev);                      //--Установка параметров устройства;     
    oled.setOffSetX(d.num,0);                                   //--Корректировка по оси X (при повороте);
    oled.setContrast(d.num,50);                                 //--Установка контрастности; 
    oled.setQntField(d.num,10);                                 //--Установка лимита полей на устройстве;                      
    oled.setTypeRotate(d.num,RT_HW_OLED_TYPE_ROTATE_0);       //--Установка поворота экрана   
  }                                            
};
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                            ВЫВОД
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void output5(){
  auto& base = RT_HW_Base;     (void)base;            
  auto& oled = RT_HW_oled;     (void)oled;
  auto& d    = d5;             (void)d;        
//-------------------Ожидание настройки устройства и аастройка полей-------------------------------
  if(!d.customField){
    if(!d.custom){return;}                                            //--Выход если устройство настроено;
        d.customField=1;                                          //--Флаг настройки полей; 
      uint16_t width=oled.getWidth(d.num);                        //--Ширина дисплея;
      //-------------------------------------------------------------------------------------------
        oled.allocFieldMain(d.num, 1, 0,  0, width, 25);              //--num,id: x,y(левая верхняя точка),width,height;
        oled.allocFieldMain(d.num, 2, 0, 30, width, 25);              //--num,id: x,y(левая верхняя точка),width,height;
        oled.allocFieldMain(d.num, 3, 50,30, 32, 10);                //--num,id: x,y(левая верхняя точка),width,height;  
  }     
//-------------------------------------------------------------------------------------------------
    d.genCnt(1, 26, 0);                           //--Генератор: параметры: делитель 250ms,top,bottom); 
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
    if(d.cnt==12) { RT_HW_oled.clear(d.num,0,       0);} //--num,id,    fill;     
    if(d.cnt==14){String str; RT_HW_oled.setCyrillic(d.num,1);
                  RT_HW_oled.clear(d.num,0);
                  RT_HW_oled.setCursor(d.num,0,0);    str=String("C=")+String(RT_HW_Base.getShedSpeed());           RT_HW_oled.print(d.num, str.c_str(),2); 
                  RT_HW_oled.setCursor(d.num,105,4);  str=String(oled.getNumDev(d.num))+String("n=")+String(d.num); RT_HW_oled.print(d.num, str.c_str(),1); 
                  RT_HW_oled.setCursor(d.num,0,16);   str=String("t=")+String(d.test++);                            RT_HW_oled.print(d.num, str.c_str(),1);
                 }
     if(d.cnt==16){RT_HW_oled.circle   (d.num,  60, 32,    15, 2);} 
     if(d.cnt==18){RT_HW_oled.circle   (d.num,  60, 32,    15, 1);}  
     if(d.cnt==20){RT_HW_oled.circle   (d.num,  60, 32,     6, 0);}       
     if(d.cnt==22){RT_HW_oled.circle   (d.num,  60, 32,    10, 0);}   
     if(d.cnt==24){RT_HW_oled.setCursor(d.num,0,56); RT_HW_oled.print(d.num, "Привет FLProg 9.5.8",1);}



        
  // --------------------------End   выводимого объекта--------------------------------------------   
    }                   
     RT_HW_oled.sendBuffer(d.num,0,0,d.run); //----Отправляем буфер в дисплей  
//     RT_HW_oled.sendPacket(d.num,0,0,d.run); //----Отправляем буфер в дисплей  
}
//=================================================================================================



/*

//=================================================================================================
//                                SPI ST7565  num5
//================================================================================================= 
  #define RT_HW_OLED_PERMIT_num5
//=================================================================================================
//                                  Объявления (секция DECLARE)
//=================================================================================================


  static   RT_HW_OLED_SPI_Bus   busDisp5(&spiDisp5);      //--Абстрактная шина поверх структуры;
  static   RT_HW_OLED_Device    disp5;                    //--Объект дисплей 5 (заполним позже);
  uint8_t  custom5=0;                                     //--Состояние настройки оборудования;  
  uint16_t  test5=0;
//=================================================================================================
//                                    Функция настройки
//=================================================================================================    
void num5_custom(){  
  if(custom5){return;}
  custom5=1;          
  auto& oled = RT_HW_oled;     (void)oled;
//----------------------------------Добавление устройства------------------------------------------
  disp5.bus=&busDisp5;                                    //--Заполнение указателя;     
  uint8_t num=0,  numDisp=5;                              //--Временные переменные: логический номер, номер в тесте;
  num=num5=oled.addDevice(&disp5);                        //--Добавление устройства;     
//---------------------------------Настройка устройства--------------------------------------------
  if(num){                              
    busDisp5.setParamSPI(num,0,17,15,14,8000000UL);       //--num,bus,cs,dc,rst,speed;
    oled.setParamDev_ST7565(num,numDisp);                 //--Установка параметров устройства;     
    busDisp5.correctOffset=0;                             //--Корректировка сдвига при повороте;
    oled.setContrast(num,50);                             //--Установка контрастности; 
    oled.setQntField(num,10);                             //--Установка лимита полей на устройстве;                      
    oled.setTypeRotate(num,RT_HW_OLED_TYPE_ROTATE_180);   //--Установка поворота экрана; 
  }                                            
};
//=================================================================================================
//                                    Функция заполнения и вывода
//================================================================================================= 
void num5_output(){
     auto& base = RT_HW_Base;     (void)base;
     auto& cns  = RT_HW_console;  (void)cns;              
     auto& oled = RT_HW_oled;     (void)oled;
  //------------------------------------------------------------------------------------------------  
    run_num5=0;
    if(ago_num5!=cnt_num5){ago_num5=cnt_num5; run_num5=1;}  
    if(run_num5){  
      //cns.outTest(String("num5_output() cnt="),cnt_num5);
  // --------------------------Выбор выводимого объекта--------------------------------------------
     if(cnt_num5==0) {RT_HW_oled.clear    (num5,0);
                      String str;
                      RT_HW_oled.setCyrillic(num5,1);
                      RT_HW_oled.setCursor(num5,0,0);
                      str=String("R=")+String(RT_HW_Base.getShedSpeed());
                      RT_HW_oled.print    (num5, str.c_str(),2); 
                      RT_HW_oled.setCursor(num5,105,4);  
                      str=String("5n=")+String(num5);                     
                      RT_HW_oled.print    (num5, str.c_str(),1);   
                      RT_HW_oled.setCursor(num5,0,56);
                      str=String("Привет EIS! test=")+String(++test5);
                      RT_HW_oled.print    (num5, str.c_str(),1);                       
                      RT_HW_oled.rect     (num5,  50,  18, 120, 28, 1);  //--x0,y0 - левый верхний угол; x1,y1 - правый нижний угол; agg-заливка;                          
                     }  
 //    if(cnt_num5==1) {oled.clear(num5, 1);}     
 //    if(cnt_num5==2) {oled.clear(num5, 0);}
 //    if(cnt_num5==3) {RT_HW_oled.rect     (num5,  50,  30, 100, 40, 2);}  //--x0,y0 - левый верхний угол; x1,y1 - правый нижний угол; agg-заливка;
 //    if(cnt_num5==4) {RT_HW_oled.rect     (num5,  50,  30, 100, 40, 0);}          
 //    if(cnt_num5==5) {RT_HW_oled.rect     (num5,  50,  30, 100, 40, 1);}      
 //    if(cnt_num5==6) {RT_HW_oled.rect     (num5,  50,  30, 100, 40, 0);}   
     
     
//     if(cnt_num5==3) {oled.dot  (num5, 10, 10, 1);}
//    if(cnt_num5==4) {oled.clear(num5, 0);}      
//     if(cnt_num5==5) {oled.lineH(num5, 20,  0,127, 1);}

     
    
 //    if(cnt_num5==4) {RT_HW_oled.lineH(num5, 16, 0, 3, 1);}   // page = 2
 //    if(cnt_num5==5) {RT_HW_oled.lineH(num5, 24, 0, 3, 1);}   // page = 3
 //    if(cnt_num5==6) {RT_HW_oled.lineH(num5, 32, 0, 3, 1);}  // page = 0
     if(cnt_num5==2) {RT_HW_oled.lineH(num5, 32, 0, 40, 1);}  // page = 1
     if(cnt_num5==3) {RT_HW_oled.lineH(num5, 40, 0, 80, 1);}   // page = 2
     if(cnt_num5==4) {RT_HW_oled.lineH(num5, 48, 0, 120, 1);}   // page = 3     
   
     
//     if(cnt_num5==1) {RT_HW_oled.lineH    (num5, 16,  0, 3,     1);}         
//     if(cnt_num5==2) {RT_HW_oled.lineV    (num5, 20, 10, 50,     1);}   
//     if(cnt_num5==3) {RT_HW_oled.line     (num5, 10, 10, 50, 60, 1);}
//     if(cnt_num5==4) {RT_HW_oled.rect     (num5,  5,  5, 40, 40, 2);}  //--x0,y0 - левый верхний угол; x1,y1 - правый нижний угол; agg-заливка;
//     if(cnt_num5==5) {RT_HW_oled.rect     (num5,  5,  5, 40, 40, 0);}          
//     if(cnt_num5==6) {RT_HW_oled.rect     (num5,  5,  5, 40, 40, 1);}      
//     if(cnt_num5==7) {RT_HW_oled.roundRect(num5, 45, 45, 120,60, 1);}                          
  }
      RT_HW_oled.sendBuffer(num5,0,0,run_num5); //----Отправляем буфер в дисплей  
//    RT_HW_oled.sendPacket(num5,0,0,run_num5); //----Отправляем буфер в дисплей  
}
*/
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
                  RT_HW_oled.clear(d.num,0);
                  RT_HW_oled.setCursor(d.num,0,0);    str=String("C=")+String(RT_HW_Base.getShedSpeed());           RT_HW_oled.print(d.num, str.c_str(),2); 
                  RT_HW_oled.setCursor(d.num,105,4);  str=String(oled.getNumDev(d.num))+String("n=")+String(d.num); RT_HW_oled.print(d.num, str.c_str(),1); 
                  RT_HW_oled.setCursor(d.num,0,16);   str=String("t=")+String(d.test++);                            RT_HW_oled.print(d.num, str.c_str(),1);
                 }
     if(d.cnt==1){RT_HW_oled.circle   (d.num,  60, 32,    15, 2);} 
     if(d.cnt==2){RT_HW_oled.circle   (d.num,  60, 32,    15, 1);}  
     if(d.cnt==3){RT_HW_oled.circle   (d.num,  60, 32,     6, 0);}       
     if(d.cnt==4){RT_HW_oled.circle   (d.num,  60, 32,    10, 0);}   
     if(d.cnt==5){RT_HW_oled.setCursor(d.num,0,56); RT_HW_oled.print(d.num, "Привет FLProg 9.5.8",1);}
*/ 
