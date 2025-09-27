#include <Wire.h>

#define SSD1306_ADDR 0x3C

void ssd1306_cmd(uint8_t c) {
  Wire.beginTransmission(SSD1306_ADDR);
  Wire.write(0x00); // control byte: Co=0, D/C=0
  Wire.write(c);
  Wire.endTransmission();
}

void ssd1306_cmd2(uint8_t c, uint8_t v) {
  Wire.beginTransmission(SSD1306_ADDR);
  Wire.write(0x00);
  Wire.write(c);
  Wire.write(v);
  Wire.endTransmission();
}

void ssd1306_data(const uint8_t *data, uint16_t len) {
  while (len > 0) {
    uint8_t n = (len > 30) ? 30 : len;
    Wire.beginTransmission(SSD1306_ADDR);
    Wire.write(0x40); // control byte: Co=0, D/C=1
    Wire.write(data, n);
    Wire.endTransmission();
    data += n;
    len -= n;
  }
}

uint8_t buf[128*64/8]; // 1024 байта

void setup() {
  Wire.begin();
  Wire.setClock(400000);

  // init
  ssd1306_cmd(0xAE);
  ssd1306_cmd2(0xD5,0x80);
  ssd1306_cmd2(0xD3,0x00);
  ssd1306_cmd(0x40);
  ssd1306_cmd2(0x8D,0x14);
  ssd1306_cmd2(0x20,0x00);
  ssd1306_cmd2(0xA8,0x3F);
  ssd1306_cmd(0xC8);
  ssd1306_cmd2(0xDA,0x12);
  ssd1306_cmd2(0x81,0x3F);
  ssd1306_cmd2(0xD9,0xF1);
  ssd1306_cmd(0xA6);
  ssd1306_cmd(0x2E);
  ssd1306_cmd(0xAF);

  // окно на весь экран
  ssd1306_cmd(0x21); ssd1306_cmd(0x00); ssd1306_cmd(0x7F);
  ssd1306_cmd(0x22); ssd1306_cmd(0x00); ssd1306_cmd(0x07);

  // тест: шахматка
  for (int i=0; i<1024; i++) {
    buf[i] = (i & 1) ? 0xFF : 0x00;
  }
  ssd1306_data(buf, 1024);
}

void loop() {
}
