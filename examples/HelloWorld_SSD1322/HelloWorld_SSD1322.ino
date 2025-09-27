#include <Arduino.h>
#include <U8x8lib.h>

#ifdef U8X8_HAVE_HW_SPI
#include <SPI.h>
#endif
U8X8_SSD1322_NHD_256X64_4W_SW_SPI u8x8(18,19,20,12,11); //--SCK=18; SDA=19; CS=20; DC=12; RES=11;
void setup(void)
{  
  u8x8.begin();
  u8x8.setPowerSave(0);
}
void loop(void)
{
  u8x8.setFont(u8x8_font_chroma48medium8_r);
  u8x8.drawString(0,1,"Hello World!");
  u8x8.setInverseFont(1);
  u8x8.drawString(0,0,"012345678901234567890123456789");
  u8x8.setInverseFont(0);
  u8x8.refreshDisplay();		// only required for SSD1606/7  
  delay(2000);
}
