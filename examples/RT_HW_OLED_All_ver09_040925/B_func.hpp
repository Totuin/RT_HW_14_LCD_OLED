
  uint8_t                       num1=0,      num2=0,      num3=0,      num4=0,      num5=0,      num6=0,      num7=0;  //--Логические номера устройств;
  uint8_t                   run_num1=0,  run_num2=0,  run_num3=0,  run_num4=0,  run_num5=0,  run_num6=0,  run_num7=0;   
  uint8_t                   cnt_num1=0,  cnt_num2=0,  cnt_num3=0,  cnt_num4=0,  cnt_num5=0,  cnt_num6=0,  cnt_num7=0;;  //--Счетчики управления;
  uint8_t                   ago_num1=9,  ago_num2=9,  ago_num3=9,  ago_num4=9,  ago_num5=9,  ago_num6=9,  ago_num7=9; 
  RT_HW_GENERATOR_FRONT_ID idGenNum1,   idGenNum2,   idGenNum3,   idGenNum4,   idGenNum5,   idGenNum6,    idGenNum7; 
  RT_HW_COUNTER_ID         idCntNum1,   idCntNum2,   idCntNum3,   idCntNum4,   idCntNum5,   idCntNum6,    idCntNum7; 
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//                                            ВЫВОД
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

//=================================================================================================
//                                        Счетчики
//=================================================================================================
void genCntNum1(uint8_t div, uint8_t top, uint8_t bottom){
   if(idCntNum1.reset){RT_HW_Base.counterSetParam(idCntNum1,top,bottom,1);}       //--Настройка параметров счетчика;  
   RT_HW_Base.dividerEventC(idGenNum1,div,RT_HW_Base.shed.blink250);              //--Генератор событий;
   RT_HW_Base.counterS(idCntNum1,idGenNum1.event);                                //--Счетчик с делителем по изменению меандра 250мс;   
   cnt_num1=idCntNum1.cnt; 
} 
//-------------------------------------------------------------------------------------------------
void genCntNum2(uint8_t div, uint8_t top, uint8_t bottom){
   if(idCntNum2.reset){RT_HW_Base.counterSetParam(idCntNum2,top,bottom,1);}       //--Настройка параметров счетчика;  
   RT_HW_Base.dividerEventC(idGenNum2,div,RT_HW_Base.shed.blink250);              //--Генератор событий;
   RT_HW_Base.counterS(idCntNum2,idGenNum2.event);                                //--Счетчик с делителем по изменению меандра 250мс;   
   cnt_num2=idCntNum2.cnt;     
} 
//-------------------------------------------------------------------------------------------------
void genCntNum3(uint8_t div, uint8_t top, uint8_t bottom){
   if(idCntNum3.reset){RT_HW_Base.counterSetParam(idCntNum3,top,bottom,1);}       //--Настройка параметров счетчика;  
   RT_HW_Base.dividerEventC(idGenNum3,div,RT_HW_Base.shed.blink250);              //--Генератор событий;
   RT_HW_Base.counterS(idCntNum3,idGenNum3.event);                                //--Счетчик с делителем по изменению меандра 250мс;   
   cnt_num3=idCntNum3.cnt;
} 
//-------------------------------------------------------------------------------------------------
void genCntNum4(uint8_t div, uint8_t top, uint8_t bottom){
   if(idCntNum4.reset){RT_HW_Base.counterSetParam(idCntNum4,top,bottom,1);}       //--Настройка параметров счетчика;  
   RT_HW_Base.dividerEventC(idGenNum4,div,RT_HW_Base.shed.blink250);              //--Генератор событий;
   RT_HW_Base.counterS(idCntNum4,idGenNum4.event);                                //--Счетчик с делителем по изменению меандра 250мс;   
   cnt_num4=idCntNum4.cnt; 
} 
//-------------------------------------------------------------------------------------------------
void genCntNum5(uint8_t div, uint8_t top, uint8_t bottom){
   if(idCntNum5.reset){RT_HW_Base.counterSetParam(idCntNum5,top,bottom,1);}       //--Настройка параметров счетчика;  
   RT_HW_Base.dividerEventC(idGenNum5,div,RT_HW_Base.shed.blink250);              //--Генератор событий;
   RT_HW_Base.counterS(idCntNum5,idGenNum5.event);                                //--Счетчик с делителем по изменению меандра 250мс;   
   cnt_num5=idCntNum5.cnt; 
}
//-------------------------------------------------------------------------------------------------
void genCntNum6(uint8_t div, uint8_t top, uint8_t bottom){
   if(idCntNum6.reset){RT_HW_Base.counterSetParam(idCntNum6,top,bottom,1);}       //--Настройка параметров счетчика;  
   RT_HW_Base.dividerEventC(idGenNum6,div,RT_HW_Base.shed.blink250);              //--Генератор событий;
   RT_HW_Base.counterS(idCntNum6,idGenNum6.event);                                //--Счетчик с делителем по изменению меандра 250мс;   
   cnt_num6=idCntNum6.cnt; 
}  
//-------------------------------------------------------------------------------------------------
void genCntNum7(uint8_t div, uint8_t top, uint8_t bottom){
   if(idCntNum7.reset){RT_HW_Base.counterSetParam(idCntNum7,top,bottom,1);}       //--Настройка параметров счетчика;  
   RT_HW_Base.dividerEventC(idGenNum7,div,RT_HW_Base.shed.blink250);              //--Генератор событий;
   RT_HW_Base.counterS(idCntNum7,idGenNum7.event);                                //--Счетчик с делителем по изменению меандра 250мс;   
   cnt_num7=idCntNum7.cnt; 
}
//-------------------------------------------------------------------------------------------------
//                                  0.6. Тестовая иконка 32x32
//------------------------------------------------------------------------------------------------
const uint8_t icon1_32x32[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xC0, 0xC0, 0xE0, 0xF0, 0x70, 0x70, 0x30, 0x30, 0x30, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC0, 0xE0, 0xF0, 0xF0, 0x70, 0x30, 0x30, 0x20, 0x00, 0x00,
  0x00, 0x30, 0x78, 0xFC, 0x7F, 0x3F, 0x0F, 0x0F, 0x1F, 0x3C, 0x78, 0xF0, 0xE0, 0xC0, 0x80, 0x80, 0x80, 0x40, 0xE0, 0xF0, 0xF8, 0xFC, 0xFF, 0x7F, 0x33, 0x13, 0x1E, 0x1C, 0x1C, 0x0E, 0x07, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xC0, 0xE0, 0xF0, 0xF9, 0xF7, 0xEF, 0x5F, 0x3F, 0x7F, 0xFE, 0xFD, 0xFB, 0xF1, 0xE0, 0xC0, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x1E, 0x33, 0x33, 0x1F, 0x0F, 0x07, 0x03, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x03, 0x07, 0x0F, 0x1F, 0x3F, 0x1F, 0x0E, 0x04, 0x00, 0x00, 0x00, 0x00,
};
//=================================================================================================
//                                  Вывод параметров проекта на консоль
//================================================================================================= 
void consoleParam(){
  if(RT_HW_console.dev.first){if(RT_HW_console.getHead()){RT_HW_console.clrHead();   //--Действия для однократного запуска;
    RT_HW_console.outHead(String(F("Проект OLED v3 09.07.2025")),'=');  //--Вывод название проекта;
    RT_HW_console.outHeadMain();                                        //--Основные параметры; 
    RT_HW_console.outHeadLink();                                        //--Вывод параметров интерфейса;
    RT_HW_console.outHeadTestPins();                                    //--Системные и тестовые пины,cs;
    RT_HW_console.outHeadTestUART();                                    //--Устройства на UART;
    RT_HW_console.outHeadTestAdd();                                     //--Дополнительные сведения об устройстве;
//-------------------------------------------------------------------------------------------------
    RT_HW_console.outHead(String(F("Scan i2c0"))); RT_HW_console.outScanI2C(0,400000UL,'a'); //--Сканирование шины i2c;
    RT_HW_console.outHead(String(F("Scan i2c1"))); RT_HW_console.outScanI2C(1,400000UL,'a'); //--Сканирование шины i2c;    
    RT_HW_console.outLine('-',80);                                      //--Вывод линии;
  }}
};
