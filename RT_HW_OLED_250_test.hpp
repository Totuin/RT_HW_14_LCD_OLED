#include "RT_HW_OLED.h"
//=================================================================================================
//              				 	  Текстовая функция для примера
//=================================================================================================
//--Текстовая функция для примера
static char*  RT_HW_OLED_getExampleTemp() {
  static char buf[12];
  int temp = 23; // например, температура
  snprintf(buf, sizeof(buf), "%d", temp);
  return buf;
}
//-------------------------------------------------------------------------------------------------
//                                  0.6. Тестовая иконка 32x32
//------------------------------------------------------------------------------------------------
const uint8_t RT_HW_OLED_icon1_32x32[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xC0, 0xC0, 0xE0, 0xF0, 0x70, 0x70, 0x30, 0x30, 0x30, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC0, 0xE0, 0xF0, 0xF0, 0x70, 0x30, 0x30, 0x20, 0x00, 0x00,
  0x00, 0x30, 0x78, 0xFC, 0x7F, 0x3F, 0x0F, 0x0F, 0x1F, 0x3C, 0x78, 0xF0, 0xE0, 0xC0, 0x80, 0x80, 0x80, 0x40, 0xE0, 0xF0, 0xF8, 0xFC, 0xFF, 0x7F, 0x33, 0x13, 0x1E, 0x1C, 0x1C, 0x0E, 0x07, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xC0, 0xE0, 0xF0, 0xF9, 0xF7, 0xEF, 0x5F, 0x3F, 0x7F, 0xFE, 0xFD, 0xFB, 0xF1, 0xE0, 0xC0, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x1E, 0x33, 0x33, 0x1F, 0x0F, 0x07, 0x03, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x03, 0x07, 0x0F, 0x1F, 0x3F, 0x1F, 0x0E, 0x04, 0x00, 0x00, 0x00, 0x00,
};
//=================================================================================================
//										Пример 1
//=================================================================================================


//--Текстовая функция для примера
static const char* getExampleTemp() {
  static char buf[12];
  int temp = 23; // например, температура
  snprintf(buf, sizeof(buf), "%d", temp);
  return buf;
}
//================================================================================================
void initFieldsExample(uint8_t num) {
  auto& oled = RT_HW_oled;
  if (!oled.checkDev(num)) return;

  //==============================================================================================
  // 1. ТЕКСТОВОЕ ПОЛЕ
  uint8_t id1 = oled.allocFieldMain(num, 5, 0, 60, 16);
  if (id1) {
    oled.setFieldType(num, id1, RT_HW_OLED_TYPE_FIELD_TEXT);
    oled.setFieldText(num, id1, getExampleTemp, 1, 0, RT_HW_OLED_ALIG_LEFT);
    oled.setFieldTextPrefix(num, id1, "T=");
    oled.setFieldTextPostfix(num, id1, " C");
    oled.setFieldStyle(num, id1, 1, RT_HW_OLED_FRAME_RECT, 0);
    oled.setFieldRun(num, id1, 1);
  }

  //==============================================================================================
  // 2. ПОЛЕ-ФИГУРА (залитый прямоугольник)
  uint8_t id2 = oled.allocFieldMain(num, 70, 0, 20, 20);
  if (id2) {
    oled.setFieldType(num, id2, RT_HW_OLED_TYPE_FIELD_FIGURE);
    oled.setFieldStyle(num, id2, 0, RT_HW_OLED_FRAME_NONE, 1);
    oled.setFieldRun(num, id2, 1);
  }

  //==============================================================================================
  // 3. ПОЛЕ-ИКОНКА (32x32)
  extern const uint8_t icon1_32x32[]; //-- иконка подключается извне
  uint8_t id3 = oled.allocFieldMain(num, 100, 0, 32, 32);
  if (id3) {
    oled.setFieldType  (num, id3, RT_HW_OLED_TYPE_FIELD_ICON);
    oled.setFieldCustom(num, id3, RT_HW_OLED_icon1_32x32);
    oled.setFieldStyle (num, id3, 0, RT_HW_OLED_FRAME_NONE, 0);
    oled.setFieldRun   (num, id3, 1);
  }

  //==============================================================================================
  // ЗАПУСК ОБНОВЛЕНИЯ ВСЕХ ПОЛЕЙ
  oled.updateAllFields(num);
}
