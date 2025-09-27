// ssd1306_async.hpp — однофайловая библиотека для асинхронного
// управления OLED‑дисплеями SSD1306 (I2C) с поддержкой **нескольких устройств**.
//   • Chunk‑режим: передача по 32 байта (горизонтальная адресация)
//   • Page‑режим: передача по страницам 128 байт (Page addressing)
//
// Ключевые отличия от версии‑singleton:
//   1. УБРАН паттерн Singleton — класс SSD1306 стал обычным.
//   2. Конструктор принимает I2C‑адрес и автоматически регистрирует
//      экземпляр во внутреннем массиве.
//   3. Функции‑обёртки позволяют обращаться к дисплеям по простому
//      числовому идентификатору (для FLProg и подобных систем).
//
// Автор: ChatGPT • 2025‑06‑29 • Public Domain / CC0
// ------------------------------------------------------------
#ifndef SSD1306_ASYNC_HPP
#define SSD1306_ASYNC_HPP

#include <stdint.h>
#include <string.h>

// *** 1. Низкоуровневые функции ***
// Реализуйте их под свою платформу (Wire, HAL_I2C, pico-sdk и т. д.)
extern void i2c_write(uint8_t address, const uint8_t *data, size_t len);
extern void sendCommand(uint8_t cmd);

// *** 2. Общие константы и типы ***
constexpr uint16_t SSD1306_WIDTH      = 128;
constexpr uint16_t SSD1306_HEIGHT     = 64;
constexpr size_t   SSD1306_BUF_SIZE   = (SSD1306_WIDTH * SSD1306_HEIGHT) / 8; // 1024 B

enum class UpdateMode : uint8_t {
    Chunk32,   // 32‑байтные чанки, горизонтальная адресация
    Page       // 128‑байтные страницы, Page addressing
};

// ===========================================================
// === 3. Класс SSD1306 с поддержкой нескольких экземпляров ===
// ===========================================================
class SSD1306 {
public:
    static constexpr uint8_t MAX_DEVICES = 4; // фиксированный пул

    // ► Конструктор: задаёт I2C‑адрес, автоматически регистрируется
    explicit SSD1306(uint8_t i2c_addr = 0x3C);

    // --- Основное API ---
    void init();
    void requestUpdate(UpdateMode mode = UpdateMode::Chunk32);
    void process();

    uint8_t  id()     const { return _id; }
    uint8_t* buffer()       { return _buf; }

    // --- Доступ по ID (для «номеров устройств») ---
    static SSD1306* get(uint8_t id);
    static uint8_t  deviceCount() { return _device_count; }

private:
    // helpers
    void _prepareFullArea();
    void _sendChunk();
    void _sendPage();

    // статический регистр устройств
    static SSD1306* _devices[MAX_DEVICES];
    static uint8_t  _device_count;

    // параметры конкретного дисплея
    uint8_t  _addr;                  // I2C‑адрес
    uint8_t  _id;                    // индекс в массиве

    // состояние передачи
    uint8_t  _buf[SSD1306_BUF_SIZE]{};
    bool     _busy   = false;
    UpdateMode _mode = UpdateMode::Chunk32;
    uint16_t _index  = 0;
};

// -----------------------------------------------------------
// 4. Реализация статических членов
// -----------------------------------------------------------
inline SSD1306* SSD1306::_devices[MAX_DEVICES] = {nullptr};
inline uint8_t  SSD1306::_device_count         = 0;

// -----------------------------------------------------------
// 5. Конструктор: регистрация устройства
// -----------------------------------------------------------
inline SSD1306::SSD1306(uint8_t i2c_addr) : _addr(i2c_addr) {
    if (_device_count < MAX_DEVICES) {
        _id = _device_count;
        _devices[_device_count++] = this;
    } else {
        _id = 0xFF; // переполнение пула
    }
}

// -----------------------------------------------------------
// 6. Доступ по ID
// -----------------------------------------------------------
inline SSD1306* SSD1306::get(uint8_t id) {
    return (id < _device_count) ? _devices[id] : nullptr;
}

// -----------------------------------------------------------
// 7. Основные методы (inline) — логика без изменений
// -----------------------------------------------------------
inline void SSD1306::init() {
    sendCommand(0xAE);
    sendCommand(0x20); sendCommand(0x00);
    sendCommand(0xB0);
    sendCommand(0xC8);
    sendCommand(0x00); sendCommand(0x10);
    sendCommand(0x40);
    sendCommand(0x81); sendCommand(0x7F);
    sendCommand(0xA1);
    sendCommand(0xA6);
    sendCommand(0xA8); sendCommand(0x3F);
    sendCommand(0xD3); sendCommand(0x00);
    sendCommand(0xD5); sendCommand(0x80);
    sendCommand(0xD9); sendCommand(0xF1);
    sendCommand(0xDA); sendCommand(0x12);
    sendCommand(0xDB); sendCommand(0x40);
    sendCommand(0x8D); sendCommand(0x14);
    sendCommand(0xAF);
}

inline void SSD1306::requestUpdate(UpdateMode mode) {
    if (_busy) return;
    _mode  = mode;
    _index = 0;
    _busy  = true;
    if (mode == UpdateMode::Chunk32) _prepareFullArea();
}

inline void SSD1306::process() {
    if (!_busy) return;
    ( _mode == UpdateMode::Chunk32 ) ? _sendChunk() : _sendPage();
}

// ---------- helpers ----------
inline void SSD1306::_prepareFullArea() {
    sendCommand(0x20); sendCommand(0x00);
    sendCommand(0x21); sendCommand(0x00); sendCommand(SSD1306_WIDTH - 1);
    sendCommand(0x22); sendCommand(0x00); sendCommand((SSD1306_HEIGHT / 8) - 1);
}

inline void SSD1306::_sendChunk() {
    constexpr uint8_t BYTES_PER_CHUNK = 32;
    const uint16_t total_chunks = SSD1306_BUF_SIZE / BYTES_PER_CHUNK;

    uint8_t pkt[1 + BYTES_PER_CHUNK];
    pkt[0] = 0x40;
    memcpy(&pkt[1], &_buf[_index * BYTES_PER_CHUNK], BYTES_PER_CHUNK);

    i2c_write(_addr, pkt, sizeof(pkt));

    if (++_index >= total_chunks) _busy = false;
}

inline void SSD1306::_sendPage() {
    constexpr uint8_t PAGES = SSD1306_HEIGHT / 8;

    sendCommand(0x20); sendCommand(0x02);
    sendCommand(0xB0 | _index);
    sendCommand(0x00); sendCommand(0x10);

    uint8_t pkt[1 + SSD1306_WIDTH];
    pkt[0] = 0x40;
    memcpy(&pkt[1], &_buf[_index * SSD1306_WIDTH], SSD1306_WIDTH);
    i2c_write(_addr, pkt, sizeof(pkt));

    if (++_index >= PAGES) _busy = false;
}

// ===========================================================
// 8. Простые C‑style обёртки для блочных сред (FLProg)
// ===========================================================
inline void oled_init(uint8_t idx) {
    if (auto d = SSD1306::get(idx)) d->init();
}

inline void oled_request_update(uint8_t idx, UpdateMode m = UpdateMode::Chunk32) {
    if (auto d = SSD1306::get(idx)) d->requestUpdate(m);
}

inline void oled_process(uint8_t idx) {
    if (auto d = SSD1306::get(idx)) d->process();
}

#endif // SSD1306_ASYNC_HPP
