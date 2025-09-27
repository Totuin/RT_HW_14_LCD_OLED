#include "Wire.h"
//------------------------------------------------------------
void TCA9548A(uint8_t bus)
{
Wire.beginTransmission(0x70); // TCA9548A адрес 0x70
Wire.write(1 << bus); // отправляем байт на выбранную шину
Wire.endTransmission();
}
//-----------------------------------------------------------
void setup() {
Wire.begin();
}
//-----------------------------------------------------------
void loop() {
for(uint8_t i=0; i<8; i++){
  TCA9548A(i);
  delay(5);

  Wire.beginTransmission(0x27); 
  Wire.write(1); // отправляем байт на выбранную шину
  Wire.endTransmission();
  delay(10);

  Wire.beginTransmission(0x27); 
  Wire.write(6); // отправляем байт на выбранную шину
  Wire.endTransmission();
  delay(50);
}
  delay(250);
}
//-----------------------------------------------------------
