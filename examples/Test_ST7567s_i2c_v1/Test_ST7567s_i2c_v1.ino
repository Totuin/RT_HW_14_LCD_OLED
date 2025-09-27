#include <Wire.h>

// ------------------------- Настройки -------------------------
const int RST_PIN = -1;          // Укажите пин ресета, если он выведен; иначе -1
const uint8_t WIDTH  = 128;
const uint8_t HEIGHT = 64;
const uint8_t PAGES  = HEIGHT / 8;
const uint8_t I2C_ADDRS[4] = {0x3C, 0x3D, 0x3E, 0x3F};

uint8_t lcdAddr = 0;             // Найдём автоматически
uint8_t pinLed=25;
uint8_t contrast=0x50;
// Для AVR Wire буфер ~32 байта. Оставим запас под служебные байты => шлём по 16 данных за раз.
const uint8_t DATA_CHUNK = 16;

// ------------------------- Низкоуровневые --------------------
bool i2cProbe(uint8_t addr) {
  Wire.beginTransmission(addr);
  return (Wire.endTransmission() == 0);
}

void lcdWriteCmd(uint8_t cmd) {
  Wire.beginTransmission(lcdAddr);
  Wire.write(0x00);        // control byte: Co=0, D/C#=0 -> command
  Wire.write(cmd);
  Wire.endTransmission();
}

void lcdWriteCmdList(const uint8_t *arr, size_t n) {
  // Отправляем по 1–8 команд за транзакцию, чтобы не упираться в буферы
  size_t i = 0;
  while (i < n) {
    Wire.beginTransmission(lcdAddr);
    Wire.write(0x00);
    // набиваем не более 8 команд за раз
    uint8_t room = 8;
    while (i < n && room--) {
      Wire.write(arr[i++]);
    }
    Wire.endTransmission();
  }
}

void lcdWriteData(const uint8_t *data, size_t n) {
  size_t i = 0;
  while (i < n) {
    Wire.beginTransmission(lcdAddr);
    Wire.write(0x40);      // control byte: Co=0, D/C#=1 -> data
    uint8_t sent = 0;
    while (i < n && sent < DATA_CHUNK) {
      Wire.write(data[i++]);
      sent++;
    }
    Wire.endTransmission();
  }
}

inline void lcdSetPageCol(uint8_t page, uint8_t col) {
  lcdWriteCmd(0xB0 | (page & 0x0F));          // Set Page
  lcdWriteCmd(0x10 | ((col >> 4) & 0x0F));    // Column high
  lcdWriteCmd(0x00 | ( col       & 0x0F));    // Column low
}

// ------------------------- Инициализация ---------------------
void lcdResetPulse() {
  if (RST_PIN < 0) return;
  pinMode(RST_PIN, OUTPUT);
  digitalWrite(RST_PIN, HIGH);
  delay(10);
  digitalWrite(RST_PIN, LOW);
  delay(10);
  digitalWrite(RST_PIN, HIGH);
  delay(10);
}

void lcdInit_ST7567S() {
  // Базовая инициализация (типовые значения для 128x64)
  // Display OFF, start line=0, normal, bias 1/9, power on, resistor ratio, booster, контраст, ON
  const uint8_t init1[] = {
    0xAE,       // Display OFF
    0x40,       // Start line = 0
    0xA4,       // Normal display (resume RAM content)
    0xA6,       // Non-inverted
    0xA2        // Bias 1/9
  };
  lcdWriteCmdList(init1, sizeof(init1));

  const uint8_t init2[] = {
    0x2F,         // Power Control: Booster, Regulator, Follower ON
    0x27,         // Resistor Ratio (подобрать при необходимости)
    0xF8, 0x00,   // Booster level set (типично 0x00)
    0x81, contrast  // Electronic Volume (контраст 0..63) -> 0x20 как старт
  };
  lcdWriteCmdList(init2, sizeof(init2));

  // Ориентация по умолчанию: ADC=A0 (норм. порядок колонок), COM=C0 (норм. скан)
  const uint8_t orient[] = { 0xA0, 0xC0 };
  lcdWriteCmdList(orient, sizeof(orient));

  // Стартовые адреса
  lcdSetPageCol(0, 0);

  // Display ON
  lcdWriteCmd(0xAF);
}

// ------------------------- Тестовые функции ------------------
void fillScreen(uint8_t pattern) {
  for (uint8_t p = 0; p < PAGES; p++) {
    lcdSetPageCol(p, 0);
    // 128 байт на страницу
    for (uint16_t x = 0; x < WIDTH; ) {
      uint8_t buf[DATA_CHUNK];
      uint8_t n = (WIDTH - x) > DATA_CHUNK ? DATA_CHUNK : (WIDTH - x);
      for (uint8_t i = 0; i < n; i++) buf[i] = pattern;
      lcdWriteData(buf, n);
      x += n;
    }
  }
}
//======================================================================================
//                                      gradientVertical
//======================================================================================
void gradientVertical() {
  // Каждая страница — свой паттерн
  for (uint8_t p = 0; p < PAGES; p++) {
    uint8_t pat = (p * 255) / (PAGES - 1); // 0..255 -> возьмём старшие биты
    // Немного «красоты»: 0x00, 0x18, 0x24, 0x42, 0x81, 0xFF и т.п.
    uint8_t pattern = (pat & 0x80) ? 0xFF : ((pat & 0x40) ? 0x81 : ((pat & 0x20) ? 0x42 : 0x24));
    lcdSetPageCol(p, 0);
    for (uint16_t x = 0; x < WIDTH; ) {
      uint8_t buf[DATA_CHUNK];
      uint8_t n = (WIDTH - x) > DATA_CHUNK ? DATA_CHUNK : (WIDTH - x);
      for (uint8_t i = 0; i < n; i++) buf[i] = pattern;
      lcdWriteData(buf, n);
      x += n;
    }
  }
}
//======================================================================================
//                                      contrastSweep()
//======================================================================================
void contrastSweep() {
  for (uint8_t v = 0; v <= 0x3F; v++) {
    uint8_t seq[] = { 0x81, v };
    lcdWriteCmdList(seq, 2);
    delay(20);
  }
  for (int v = 0x3F; v >= 0; v--) {
    uint8_t seq[] = { 0x81, (uint8_t)v };
    lcdWriteCmdList(seq, 2);
    delay(10);
  }
}
//======================================================================================
//                                      setup()
//======================================================================================
void setup() {
  // Можно начать на стандартной частоте; если будет «сыпаться», снизьте до 100 кГц
  Wire.begin();
  Wire.setClock(400000);
  Serial.begin(115200);
while(!Serial);
  delay(100);
  // Поиск адреса среди 0x3C..0x3F
  for (uint8_t i = 0; i < 4; i++) {
    if (i2cProbe(I2C_ADDRS[i])) {
      lcdAddr = I2C_ADDRS[i];
      break;
    }
  }
  Serial.println(String("ST7567s addr=")+String(lcdAddr,HEX));
  if (lcdAddr == 0) {
    // Негрубое «мигание» как индикация ошибки (без Serial)
    pinMode(pinLed, OUTPUT);
    while (1) { digitalWrite(pinLed, !digitalRead(pinLed)); delay(200); }
  }

  if (RST_PIN >= 0) lcdResetPulse();
  lcdInit_ST7567S();

  // Быстрый «smoke test»
  fillScreen(0x00); delay(200);
  fillScreen(0xFF); delay(200);
  fillScreen(0xAA); delay(200);
  fillScreen(0x55); delay(200);
}
//======================================================================================
//                                     loop()
//======================================================================================
void loop() {
  digitalWrite(pinLed,1);
  gradientVertical();     delay(500);
  digitalWrite(pinLed,0); delay(250);
  contrastSweep();
}
