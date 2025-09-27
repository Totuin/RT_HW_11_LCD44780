// ssd1306_async.hpp — однофайловая библиотека для асинхронного
// обновления OLED-дисплея SSD1306 (I2C) двумя способами:
//   1) chunk-режим: 32-байтными порциями с горизонтальной адресацией
//   2) page-режим: постранично (128 байт) с режимом Page Addressing
//
// Автор: ChatGPT • 2025-06-29 • Public Domain / CC0
// ------------------------------------------------------------
#ifndef SSD1306_ASYNC_HPP
#define SSD1306_ASYNC_HPP

#include <stdint.h>
#include <string.h>

// *** 1. Низкоуровневые функции ***
// Реализуйте их под свою платформу (Wire, HAL_I2C, pico-sdk и т. д.)
extern void i2c_write(uint8_t address, const uint8_t *data, size_t len);
extern void sendCommand(uint8_t cmd);

// *** 2. Константы дисплея ***
constexpr uint8_t  SSD1306_I2C_ADDR   = 0x3C;               // Адрес шины I2C
constexpr uint16_t SSD1306_WIDTH      = 128;
constexpr uint16_t SSD1306_HEIGHT     = 64;
constexpr size_t   SSD1306_BUF_SIZE   = (SSD1306_WIDTH * SSD1306_HEIGHT) / 8; // 1024 байта

// *** 3. Режимы обновления ***
enum class UpdateMode : uint8_t {
    Chunk32,   // по 32 байта (горизонтальная адресация)
    Page       // по 128 байт (страничная адресация)
};

// *** 4. Класс-одиночка дисплея ***
class SSD1306 {
public:
    // Глобальный доступ к экземпляру
    static SSD1306 &instance() {
        static SSD1306 inst;
        return inst;
    }

    // --- API, вызываемый из приложения ---
    void init();                                             // инициализация контроллера
    void requestUpdate(UpdateMode mode = UpdateMode::Chunk32); // подать заявку на обновление
    void process();                                          // вызывать периодически (5–10 мс)

    uint8_t *buffer() { return _buf; }                       // доступ к видеобуферу

private:
    SSD1306() = default;

    // Внутренние вспомогательные функции
    void _prepareFullArea();
    void _sendChunk();
    void _sendPage();

    uint8_t  _buf[SSD1306_BUF_SIZE]{}; // видеопамять
    bool     _busy   = false;          // идёт ли обновление
    UpdateMode _mode = UpdateMode::Chunk32;
    uint16_t _index  = 0;              // номер чанка или страницы
};

// ***********************************************************
// *** 5. Реализация методов (inline) ***
// ***********************************************************

inline void SSD1306::init() {
    // Минимальная последовательность инициализации (пример)
    sendCommand(0xAE);      // Display OFF
    sendCommand(0x20); sendCommand(0x00);   // Horizontal addressing
    sendCommand(0xB0);                     // Page 0
    sendCommand(0xC8);                     // Scan direction
    sendCommand(0x00); sendCommand(0x10);  // Column 0
    sendCommand(0x40);                     // Line offset = 0
    sendCommand(0x81); sendCommand(0x7F);  // Contrast
    sendCommand(0xA1);                     // Segment remap
    sendCommand(0xA6);                     // Normal display
    sendCommand(0xA8); sendCommand(0x3F);  // Multiplex = 64
    sendCommand(0xD3); sendCommand(0x00);  // Display offset = 0
    sendCommand(0xD5); sendCommand(0x80);  // Clock divide
    sendCommand(0xD9); sendCommand(0xF1);  // Pre-charge
    sendCommand(0xDA); sendCommand(0x12);  // COM pins
    sendCommand(0xDB); sendCommand(0x40);  // VCOMH deselect
    sendCommand(0x8D); sendCommand(0x14);  // Charge pump ON
    sendCommand(0xAF);                     // Display ON
}

inline void SSD1306::requestUpdate(UpdateMode mode) {
    if (_busy) return;                      // если предыдущее обновление не закончено
    _mode  = mode;
    _index = 0;
    _busy  = true;
    if (mode == UpdateMode::Chunk32) {
        _prepareFullArea();                // установить адресацию на весь экран
    }
}

inline void SSD1306::process() {
    if (!_busy) return;
    if (_mode == UpdateMode::Chunk32) {
        _sendChunk();
    } else {
        _sendPage();
    }
}

// ---------- private helpers ----------
inline void SSD1306::_prepareFullArea() {
    sendCommand(0x20); sendCommand(0x00);    // Horizontal addressing
    sendCommand(0x21); sendCommand(0x00); sendCommand(SSD1306_WIDTH - 1); // Columns 0-127
    sendCommand(0x22); sendCommand(0x00); sendCommand((SSD1306_HEIGHT / 8) - 1); // Pages 0-7
}

inline void SSD1306::_sendChunk() {
    constexpr uint8_t BYTES_PER_CHUNK = 32;
    const uint16_t total_chunks = SSD1306_BUF_SIZE / BYTES_PER_CHUNK;

    uint8_t pkt[1 + BYTES_PER_CHUNK];
    pkt[0] = 0x40; // control byte: data stream
    memcpy(&pkt[1], &_buf[_index * BYTES_PER_CHUNK], BYTES_PER_CHUNK);

    i2c_write(SSD1306_I2C_ADDR, pkt, sizeof(pkt));

    if (++_index >= total_chunks) {
        _busy = false; // обновление завершено
    }
}

inline void SSD1306::_sendPage() {
    constexpr uint8_t PAGES = SSD1306_HEIGHT / 8;

    // Переключаемся в Page Addressing Mode и выводим одну страницу за вызов
    sendCommand(0x20); sendCommand(0x02);         // Page addressing
    sendCommand(0xB0 | _index);                   // Page address B0-B7
    sendCommand(0x00); sendCommand(0x10);         // Column 0

    uint8_t pkt[1 + SSD1306_WIDTH];
    pkt[0] = 0x40;
    memcpy(&pkt[1], &_buf[_index * SSD1306_WIDTH], SSD1306_WIDTH);
    i2c_write(SSD1306_I2C_ADDR, pkt, sizeof(pkt));

    if (++_index >= PAGES) {
        _busy = false; // всё обновлено
    }
}

#endif // SSD1306_ASYNC_HPP