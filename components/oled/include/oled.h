// Driver SSD1306 / SH1106 (128x64, I2C) con API estilo Adafruit GFX, sobre ESP-IDF.
#pragma once

#include <stdint.h>
#include <stddef.h>
#include "driver/i2c_master.h"

#define SH110X_BLACK 0
#define SH110X_WHITE 1
#define SH110X_INVERSE 2

enum OledChip { OLED_SSD1306, OLED_SH1106 };

class Oled {
 public:
  Oled(int16_t w, int16_t h) : W(w), H(h) {}

  // Inicializa el bus I2C y el controlador. Devuelve false si falla.
  bool begin(int sda, int scl, OledChip chip = OLED_SSD1306, uint8_t addr = 0x3C, uint32_t hz = 400000);

  void clearDisplay();
  void display();  // envía a la pantalla solo las páginas del framebuffer que cambiaron

  void drawPixel(int16_t x, int16_t y, uint16_t c);
  void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t c);
  void drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t c);
  void drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t c);
  void drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t c);
  void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t c);
  void fillCircle(int16_t x0, int16_t y0, int16_t r, uint16_t c);
  void fillRoundRect(int16_t x, int16_t y, int16_t w, int16_t h, int16_t r, uint16_t c);
  void fillTriangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint16_t c);

  void setCursor(int16_t x, int16_t y) { cx = x; cy = y; }
  void setTextColor(uint16_t c) { tc = c; }
  void setTextSize(uint8_t s) { ts = s ? s : 1; }
  void write(char ch);
  void print(const char *s);
  void print(char ch) { write(ch); }
  void print(int v);
  void print(long v);
  void print(unsigned long v);

 private:
  void drawChar(int16_t x, int16_t y, unsigned char ch, uint16_t c, uint8_t size);
  void fillCircleHelper(int16_t x0, int16_t y0, int16_t r, uint8_t corners, int16_t delta, uint16_t c);
  void cmd(const uint8_t *data, size_t n);

  int16_t W, H;
  uint8_t colOffset = 0;  // SH1106: 2 columnas de desfase
  int16_t cx = 0, cy = 0;
  uint16_t tc = SH110X_WHITE;
  uint8_t ts = 1;
  uint8_t *buf = nullptr;
  uint8_t *prev = nullptr;   // lo ultimo enviado a la pantalla: solo se reenvian las paginas que cambian
  bool prevValido = false;
  i2c_master_bus_handle_t bus = nullptr;
  i2c_master_dev_handle_t dev = nullptr;
};
