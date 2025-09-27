#include <SPI.h>

// === Пины SPI ===
#define PIN_CS    17
#define PIN_DC    15
#define PIN_RST   14

void sendCmd(uint8_t cmd) {
  digitalWrite(PIN_DC, LOW);     // Команда
  digitalWrite(PIN_CS, LOW);
  SPI.transfer(cmd);
  digitalWrite(PIN_CS, HIGH);
}

void sendData(uint8_t data) {
  digitalWrite(PIN_DC, HIGH);    // Данные
  digitalWrite(PIN_CS, LOW);
  SPI.transfer(data);
  digitalWrite(PIN_CS, HIGH);
}

void initDisplay(uint8_t contrast = 0xFF) {
  digitalWrite(PIN_RST, LOW);
  delay(10);
  digitalWrite(PIN_RST, HIGH);
  delay(10);

  sendCmd(0xAE);       // Display OFF
  sendCmd(0xA2);       // Bias 1/9
  sendCmd(0xA0);       // ADC normal
  sendCmd(0xC8);       // Common output reverse
  sendCmd(0x2F);       // Power ON (Booster, Reg, Follower)
  sendCmd(0x40);       // Display start line = 0
  sendCmd(0x81);       // Set contrast
  sendCmd(contrast);   // Max contrast
  sendCmd(0xAF);       // Display ON
}

void clearDisplay(uint8_t pattern = 0x00) {
  for (uint8_t page = 0; page < 8; page++) {
    sendCmd(0xB0 + page);  // Set page address
    sendCmd(0x10);         // Set column addr high nibble
    sendCmd(0x00);         // Set column addr low nibble
    for (uint8_t col = 0; col < 128; col++) {
      sendData(pattern);
    }
  }
}

void setup() {
  pinMode(PIN_CS,  OUTPUT);
  pinMode(PIN_DC,  OUTPUT);
  pinMode(PIN_RST, OUTPUT);

  digitalWrite(PIN_CS,  HIGH);
  digitalWrite(PIN_RST, HIGH);

  SPI.begin();  // Инициализация SPI
  SPI.beginTransaction(SPISettings(10000000, MSBFIRST, SPI_MODE0));  // 1 МГц, стандартный режим ST7565

  delay(100);
  initDisplay();           // Инициализация
  clearDisplay(0xFF);      // Заливка 1
  delay(1000);
  clearDisplay(0x00);      // Очистка
}

void loop() {
  clearDisplay(0xAA);      // Полосы (10101010)
  delay(1000);
  clearDisplay(0x55);      // Полосы (01010101)
  delay(1000);
}
