Отличный план. Давай зафиксирую «скелет» под твои 3 пункта так, чтобы ты мог сразу вставить и начать гонять.

1) Универсальный вывод всего буфера (для 0x21/0x22 и PAGE)

Идея: одна публичная обёртка sendBuffer(num) → внутри свитч по d.typeWin → вызов быстрой _dev-версии без проверок. Поддержим bpp=1 (моно) и bpp=4 (SSD1322).

// ---------- Публично: одна проверка num ----------
uint8_t RT_HW_OLED::sendBuffer(uint8_t num){
    auto* dp = getDev(num); if(!dp) return 20;
    return sendBuffer_dev(*dp);
}

// ---------- Быстро: без checkDev ----------
uint8_t RT_HW_OLED::sendBuffer_dev(RT_HW_OLED_Device& d){
    switch(d.typeWin){
        case RT_HW_OLED_TYPE_WIN_2122: return sendBuffer_2122_dev(d);
        case RT_HW_OLED_TYPE_WIN_Page: return sendBuffer_PAGE_dev(d);
        default: return 30; // неизвестный тип окна
    }
}

1a) Вариант 0x21/0x22 (SSD1306/1309/1312/1315/1322)

Для bpp=1: берём строку высотой 1 пиксель, но контроллеру удобнее слать по «байтовым строкам» — у тебя уже есть вычислитель/раскладка, значит достаточно скопировать «как есть» фрагмент шириной width (если буфер page-layout — придётся распаковать).

Для bpp=4 (SSD1322): на каждую координату X собираем по 2 пикселя в 1 байт: hi = px(x,y)<<4 | px(x+1,y).

uint8_t RT_HW_OLED::sendBuffer_2122_dev(RT_HW_OLED_Device& d){
    auto* b = d.bus;
    const uint16_t w = d.width, h = d.height;

    // окно целиком
    // Col: 0..(w-1), Row: 0..(h-1)
    // (Некоторые панели SSD1322 требуют colAddrStart/End – возьми их из d, если заданы)
    if(d.typeBpp == 1){
        // монохром
        for(uint16_t y=0; y<h; ++y){
            uint8_t e=0;
            // set window: x0..x1, текущая строка y..y
            // SSD1306: 0x21, x0, x1; 0x22, p0, p1 — тут удобнее держать стабильное окно,
            // а позицию строки задавать через GDDRAM start (или слать всю область разом).
            // Проще: каждый раз задаём полное окно и шлём одну строку.
            e |= b->writeCmd3(0x21, 0, w-1);
            e |= b->writeCmd3(0x22, y/8, y/8); // для 1306 «строка» логичнее батчить по страницам;
            if(e) return e;

            // собрать линию width байт из твоего буфера d.bitMap в зависимости от typeAddr
            // Предположим у тебя есть helper: packLineMono(d, y, tmp)
            const uint16_t max = d.sizePacket;
            uint16_t x=0;
            while(x < w){
                uint16_t chunk = (w - x > max) ? max : (w - x);
                // заполняем tmp[chunk] байтами данных
                fillLineMono(d, y, x, chunk, tmpLine);
                e = b->writeData(tmpLine, chunk);
                if(e) return e;
                x += chunk;
            }
        }
        return 0;
    }else if(d.typeBpp == 4){
        // SSD1322: 2 пикселя = 1 байт
        const uint16_t bytesPerLine = (w + 1) / 2;
        for(uint16_t y=0; y<h; ++y){
            uint8_t e=0;
            // Column/Row window по d.colAddrStart/End если нужно
            uint8_t x0=d.colAddrStart, x1=d.colAddrEnd; // или 0..(bytesPerLine-1) с учётом панели
            e |= b->writeCmd3(0x15, x0, x1);
            e |= b->writeCmd3(0x75, 0, h-1); // можно зафиксировать один раз снаружи
            if(e) return e;

            // собрать линию байтов
            uint16_t x=0;
            while(x < w){
                const uint16_t pxChunk = min<uint16_t>(w - x, d.sizePacket*2); // 2px/byte
                const uint16_t byChunk = (pxChunk + 1)/2;
                packGray4Line(d, y, x, pxChunk, tmpLineGray4); // собираем нибблы
                e = b->writeData(tmpLineGray4, byChunk);
                if(e) return e;
                x += pxChunk;
            }
        }
        return 0;
    }
    return 31; // неподдерживаемый bpp
}


fillLineMono(...) и packGray4Line(...) — две простые функции, которые читают пиксели из d.bitMap с учётом d.typeAddr и собирают нужный формат.

1b) Вариант PAGE (SH1106/CH1115/CH1107/ST7567S)

Идём по страницам (по 8 строк).

Для каждой страницы: 0xB0|page, затем выставить колонку 0x10|(col>>4), 0x00|(col&0x0F) c учётом d.offSetX/columOffset.

Шлём ровно width байт.

uint8_t RT_HW_OLED::sendBuffer_PAGE_dev(RT_HW_OLED_Device& d){
    auto* b = d.bus;
    const uint16_t w = d.width, h = d.height;
    const uint16_t pages = (h+7)/8;
    const int16_t col0 = (int16_t)0 + d.offSetX; // + columOffset если храните отдельно
    const int16_t colN = col0 + w - 1;

    for(uint16_t p=0; p<pages; ++p){
        uint8_t e=0;
        e |= b->writeCmd1(0xB0 | (p & 0x0F));
        // Установка колонки с учётом смещения
        uint16_t col = (uint16_t)max<int16_t>(0, col0);
        e |= b->writeCmd1(0x10 | ((col>>4) & 0x0F));
        e |= b->writeCmd1(0x00 | (col      & 0x0F));
        if(e) return e;

        // собрать page-линию (width байт)
        uint16_t x=0;
        while(x < w){
            uint16_t chunk = min<uint16_t>(w - x, d.sizePacket);
            fillPageChunk(d, p, x, chunk, tmpPage); // собрать из d.bitMap -> page-байты
            e = b->writeData(tmpPage, chunk);
            if(e) return e;
            x += chunk;
        }
    }
    return 0;
}


Для SH1106 часто columOffset=2 (GRAM=132 → видимое 128). Держи это в d.offSetX/d.columOffset и учитывай в col0.
Для вертикального сдвига у SH1106 используем Start Line (0x40|start), а не 0xD3.

2) Неблокирующие тесты (линии, шахматка, заливки)

Используем d.stepTest + d.tmrTest (любой ваш тикер), чтобы «рисовать» кусочками между кадрами.

uint8_t RT_HW_OLED::testPattern(uint8_t num){
    auto* dp = getDev(num); if(!dp) return 20;
    return testPattern_dev(*dp);
}

uint8_t RT_HW_OLED::testPattern_dev(RT_HW_OLED_Device& d){
    switch(d.stepTest){
        case 0: // clear
            clearDev(d);               // очистка RAM (быстро)
            d.stepTest = 10;
            return 0;

        case 10: // горизонтальные линии через N
        {
            static uint16_t y = 0;
            const uint16_t N = 8;
            drawHLine_dev(d, 0, y, d.width, 1); // 1 = «включить пиксель»
            y = (y + N) % d.height;
            if(y == 0){ d.stepTest = 20; }
            return 0;
        }

        case 20: // шахматка блоками
        {
            static uint16_t x=0, y=0;
            const uint16_t BX=8, BY=8;
            fillRect_dev(d, x, y, BX, BY, ((x/BX + y/BY) & 1) ? 1 : 0);
            x += BX;
            if(x >= d.width){ x=0; y += BY; }
            if(y >= d.height){ d.stepTest = 30; }
            return 0;
        }

        case 30: // бегущая линия
        {
            static uint16_t cx=0;
            drawVLine_dev(d, cx, 0, d.height, 1);
            cx = (cx + 1) % d.width;
            return 0;
        }
    }
    return 0;
}


Все «рисовалки» вызывают только RAM-операции (*_dev), а отправка на экран делается наружным sendBuffer(num) (или частично — sendDirty(num)). Так тесты не блокируют I²C/SPI.

3) Шаблоны упаковки данных

Примеры хелперов (упростил — подогнай под свой typeAddr):

// моно: собрать отрезок строки y, [x..x+len)
void RT_HW_OLED::fillLineMono(RT_HW_OLED_Device& d, uint16_t y, uint16_t x, uint16_t len, uint8_t* out){
    // если у тебя буфер уже «строченый байтами» — просто memcpy из d.bitMap по смещению
    // иначе — набирай побитово из (x,y) → byte
    for(uint16_t i=0;i<len;i++){
        out[i] = readByteFromBuffer_RowMajor(d, x+i, y); // реализуй под свою раскладку
    }
}

// gray4: собрать pxChunk пикселей (2px/byte)
void RT_HW_OLED::packGray4Line(RT_HW_OLED_Device& d, uint16_t y, uint16_t x, uint16_t pxChunk, uint8_t* out){
    uint16_t w = d.width;
    uint16_t bi=0;
    for(uint16_t i=0;i<pxChunk; i+=2){
        uint8_t p0 = readPixel4bpp(d, x+i,   y) & 0x0F;
        uint8_t p1 = (i+1<pxChunk) ? (readPixel4bpp(d, x+i+1, y) & 0x0F) : 0;
        out[bi++] = (uint8_t)((p0<<4) | p1);
    }
}

// PAGE: собрать chunk байт страницы p, начиная с x
void RT_HW_OLED::fillPageChunk(RT_HW_OLED_Device& d, uint16_t p, uint16_t x, uint16_t chunk, uint8_t* out){
    // p = номер страницы (y..y+7)
    for(uint16_t i=0;i<chunk;i++){
        out[i] = readPageByte(d, x+i, p); // собери биты y..y+7 в один байт
    }
}

Как этим пользоваться в тесте

в loop():

oled.testPattern(num);      // рисуем кусочек в RAM
oled.sendBuffer(num);       // отдаём кадр (или пачку строк)


Если хочешь совсем «неблокирующе», сделай sendBuffer() пошаговым (stepSend + индексы), как и testPattern.

Если нужно — подгоню «первые» версии fillLineMono/readPageByte под твою текущую typeAddr (1-H/2-V/3-P), чтобы сразу поехало.