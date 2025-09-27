#include <U8g2lib.h>
//---Использовать драйвер ST7565R для GMG12864-06D через 4-проводный SW-SPI:
U8G2_ST7565_NHD_C12864_F_4W_SW_SPI u8g2(U8G2_R2, 18, 19, 17, 15, 14 ); //-rotation,SCLK,MOSI,CS,DC,Reset;
uint16_t cnt = 0;
void setup() {
  delay(50);
  u8g2.begin();
  u8g2.setContrast(140); // можно варьировать по вкусу (0–255)
}
void loop() {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB08_tr);
  String str = String("GMG12864 cnt=") + String(++cnt);
  u8g2.drawStr(0, 10, str.c_str());
  u8g2.sendBuffer();
  delay(1000);
}
