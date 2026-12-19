#include "oled.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "font5x7.h"
#include "esp_log.h"
#include "esp_timer.h"

#ifndef OLED_PERF
#define OLED_PERF 0  // 1: registra cada 2 s el tiempo de display() y el periodo entre fotogramas
#endif
#ifndef OLED_PERF_QUIET
#define OLED_PERF_QUIET 0
#endif
#if OLED_PERF
int64_t oled_perf_us = 0;    // acumulado de tiempo en display()
int32_t oled_perf_pages = 0; // acumulado de paginas realmente enviadas
#endif

static const char *TAG = "oled";

#define SWAP16(a, b) { int16_t t_ = a; a = b; b = t_; }

bool Oled::begin(int sda, int scl, OledChip chip, uint8_t addr, uint32_t hz) {
  buf = (uint8_t *)calloc(W * ((H + 7) / 8), 1);
  prev = (uint8_t *)calloc(W * ((H + 7) / 8), 1);
  if (!buf || !prev) return false;

  i2c_master_bus_config_t bc = {};
  bc.i2c_port = I2C_NUM_0;
  bc.sda_io_num = (gpio_num_t)sda;
  bc.scl_io_num = (gpio_num_t)scl;
  bc.clk_source = I2C_CLK_SRC_DEFAULT;
  bc.glitch_ignore_cnt = 7;
  bc.flags.enable_internal_pullup = true;
  if (i2c_new_master_bus(&bc, &bus) != ESP_OK) return false;

  i2c_device_config_t dc = {};
  dc.dev_addr_length = I2C_ADDR_BIT_LEN_7;
  dc.device_address = addr;
  dc.scl_speed_hz = hz;
  if (i2c_master_bus_add_device(bus, &dc, &dev) != ESP_OK) return false;

  // Secuencias de inicio idénticas a Adafruit_SSD1306 / Adafruit_SH1106G (modo de página)
  static const uint8_t init_sh1106[] = {
      0xAE, 0xD5, 0x80, 0xA8, 0x3F, 0xD3, 0x00, 0x40, 0xAD, 0x8B, 0xA1, 0xC8,
      0xDA, 0x12, 0x81, 0xFF, 0xD9, 0x1F, 0xDB, 0x40, 0x33, 0xA6, 0x20, 0x10, 0xA4,
  };
  static const uint8_t init_ssd1306[] = {
      0xAE, 0xD5, 0x80, 0xA8, 0x3F, 0xD3, 0x00, 0x40, 0x8D, 0x14, 0x20, 0x02, 0xA1, 0xC8,
      0xDA, 0x12, 0x81, 0xCF, 0xD9, 0xF1, 0xDB, 0x40, 0xA4, 0xA6,
  };
  // El módulo puede tardar en alimentarse tras el arranque: espera hasta 2 s a que conteste
  for (int i = 0; i < 40 && i2c_master_probe(bus, addr, 50) != ESP_OK; i++) vTaskDelay(pdMS_TO_TICKS(50));

  const uint8_t *init = (chip == OLED_SH1106) ? init_sh1106 : init_ssd1306;
  size_t init_len = (chip == OLED_SH1106) ? sizeof(init_sh1106) : sizeof(init_ssd1306);
  colOffset = (chip == OLED_SH1106) ? 2 : 0;
  for (size_t i = 0; i < init_len; i++) {
    uint8_t pkt[2] = {0x00, init[i]};
    esp_err_t e = i2c_master_transmit(dev, pkt, 2, 100);
    if (e != ESP_OK) {
      ESP_LOGE(TAG, "init cmd 0x%02X fallo: %s", init[i], esp_err_to_name(e));
      int found = 0;
      for (int a = 0x08; a < 0x78; a++) {
        if (i2c_master_probe(bus, a, 50) == ESP_OK) { ESP_LOGI(TAG, "I2C: dispositivo en 0x%02X", a); found++; }
      }
      if (!found) ESP_LOGE(TAG, "I2C: ningun dispositivo responde (revisa SDA/SCL, VCC y GND)");
      return false;
    }
  }
  ESP_LOGI(TAG, "%s inicializado", chip == OLED_SH1106 ? "SH1106" : "SSD1306");
  vTaskDelay(pdMS_TO_TICKS(100));
  uint8_t on[2] = {0x00, 0xAF};
  return i2c_master_transmit(dev, on, 2, 100) == ESP_OK;
}

void Oled::clearDisplay() { memset(buf, 0, W * ((H + 7) / 8)); }

void Oled::display() {
#if OLED_PERF
  static int64_t t_prev = 0, t_acc = 0, p_acc = 0, t_log = 0;
  static int n_acc = 0;
  int64_t t0 = esp_timer_get_time();
  if (t_prev) p_acc += t0 - t_prev;
  t_prev = t0;
#endif
  // Una sola transaccion I2C por pagina (comandos encadenados con Co=1 + datos), y solo de las paginas que cambiaron desde el ultimo envio
  uint8_t pkt[7 + 128];
  const int paginas = (H + 7) / 8;
  for (int p = 0; p < paginas; p++) {
    const uint8_t *fila = buf + p * W;
    uint8_t *ant = prev + p * W;
    if (prevValido && memcmp(fila, ant, W) == 0) continue;
    // SH1106: 132 columnas de RAM, la visible empieza en la columna colOffset
    pkt[0] = 0x80; pkt[1] = 0xB0 + p;
    pkt[2] = 0x80; pkt[3] = colOffset & 0x0F;
    pkt[4] = 0x80; pkt[5] = 0x10 | (colOffset >> 4);
    pkt[6] = 0x40;
    memcpy(pkt + 7, fila, W);
    esp_err_t e = i2c_master_transmit(dev, pkt, 7 + W, 100);
#if OLED_PERF
    oled_perf_pages++;
#endif
    if (e == ESP_OK) {
      memcpy(ant, fila, W);
    } else {
      prevValido = false;  // reenviar todo en el proximo fotograma
      static int n = 0;
      if ((n++ % 200) == 0) ESP_LOGE(TAG, "display() pagina %d: %s", p, esp_err_to_name(e));
    }
  }
  if (!prevValido) {
    // primer envio completo hecho (o reintento): a partir de aqui se compara contra prev
    bool ok = true;
    for (int p = 0; p < paginas; p++) if (memcmp(buf + p * W, prev + p * W, W) != 0) { ok = false; break; }
    prevValido = ok;
  }
#if OLED_PERF
  int64_t t1 = esp_timer_get_time();
  t_acc += t1 - t0; n_acc++; oled_perf_us += t1 - t0;
  if (!OLED_PERF_QUIET && t1 - t_log >= 2000000 && n_acc > 1) {
    ESP_LOGI(TAG, "PERF display=%.2f ms  periodo=%.2f ms  fps=%.1f", t_acc / 1000.0 / n_acc, p_acc / 1000.0 / (n_acc - 1), 1e6 * (n_acc - 1) / (double)p_acc);
    t_log = t1; t_acc = p_acc = 0; n_acc = 0; t_prev = 0;
  }
#endif
}

void Oled::drawPixel(int16_t x, int16_t y, uint16_t c) {
  if (x < 0 || y < 0 || x >= W || y >= H) return;
  uint8_t *p = buf + x + (y / 8) * W;
  uint8_t m = 1 << (y & 7);
  switch (c) {
    case SH110X_WHITE:   *p |= m; break;
    case SH110X_BLACK:   *p &= ~m; break;
    case SH110X_INVERSE: *p ^= m; break;
  }
}

void Oled::drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t c) {
  int16_t steep = abs(y1 - y0) > abs(x1 - x0);
  if (steep) { SWAP16(x0, y0); SWAP16(x1, y1); }
  if (x0 > x1) { SWAP16(x0, x1); SWAP16(y0, y1); }
  int16_t dx = x1 - x0, dy = abs(y1 - y0);
  int16_t err = dx / 2;
  int16_t ystep = (y0 < y1) ? 1 : -1;
  for (; x0 <= x1; x0++) {
    if (steep) drawPixel(y0, x0, c); else drawPixel(x0, y0, c);
    err -= dy;
    if (err < 0) { y0 += ystep; err += dx; }
  }
}

void Oled::drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t c) { for (int16_t i = 0; i < w; i++) drawPixel(x + i, y, c); }
void Oled::drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t c) { for (int16_t i = 0; i < h; i++) drawPixel(x, y + i, c); }

void Oled::drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t c) {
  drawFastHLine(x, y, w, c);
  drawFastHLine(x, y + h - 1, w, c);
  drawFastVLine(x, y, h, c);
  drawFastVLine(x + w - 1, y, h, c);
}

void Oled::fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t c) {
  for (int16_t i = x; i < x + w; i++) drawFastVLine(i, y, h, c);
}

void Oled::fillCircleHelper(int16_t x0, int16_t y0, int16_t r, uint8_t corners, int16_t delta, uint16_t c) {
  int16_t f = 1 - r, ddF_x = 1, ddF_y = -2 * r, x = 0, y = r;
  int16_t px = x, py = y;
  delta++;
  while (x < y) {
    if (f >= 0) { y--; ddF_y += 2; f += ddF_y; }
    x++; ddF_x += 2; f += ddF_x;
    if (x < (y + 1)) {
      if (corners & 1) drawFastVLine(x0 + x, y0 - y, 2 * y + delta, c);
      if (corners & 2) drawFastVLine(x0 - x, y0 - y, 2 * y + delta, c);
    }
    if (y != py) {
      if (corners & 1) drawFastVLine(x0 + py, y0 - px, 2 * px + delta, c);
      if (corners & 2) drawFastVLine(x0 - py, y0 - px, 2 * px + delta, c);
      py = y;
    }
    px = x;
  }
}

void Oled::fillCircle(int16_t x0, int16_t y0, int16_t r, uint16_t c) {
  drawFastVLine(x0, y0 - r, 2 * r + 1, c);
  fillCircleHelper(x0, y0, r, 3, 0, c);
}

void Oled::fillRoundRect(int16_t x, int16_t y, int16_t w, int16_t h, int16_t r, uint16_t c) {
  int16_t mx = (w < h ? w : h) / 2;
  if (r > mx) r = mx;
  fillRect(x + r, y, w - 2 * r, h, c);
  fillCircleHelper(x + w - r - 1, y + r, r, 1, h - 2 * r - 1, c);
  fillCircleHelper(x + r, y + r, r, 2, h - 2 * r - 1, c);
}

void Oled::fillTriangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint16_t c) {
  int16_t a, b, y, last;
  if (y0 > y1) { SWAP16(y0, y1); SWAP16(x0, x1); }
  if (y1 > y2) { SWAP16(y2, y1); SWAP16(x2, x1); }
  if (y0 > y1) { SWAP16(y0, y1); SWAP16(x0, x1); }
  if (y0 == y2) {
    a = b = x0;
    if (x1 < a) a = x1; else if (x1 > b) b = x1;
    if (x2 < a) a = x2; else if (x2 > b) b = x2;
    drawFastHLine(a, y0, b - a + 1, c);
    return;
  }
  int16_t dx01 = x1 - x0, dy01 = y1 - y0, dx02 = x2 - x0, dy02 = y2 - y0, dx12 = x2 - x1, dy12 = y2 - y1;
  int32_t sa = 0, sb = 0;
  last = (y1 == y2) ? y1 : y1 - 1;
  for (y = y0; y <= last; y++) {
    a = x0 + sa / dy01;
    b = x0 + sb / dy02;
    sa += dx01; sb += dx02;
    if (a > b) SWAP16(a, b);
    drawFastHLine(a, y, b - a + 1, c);
  }
  sa = (int32_t)dx12 * (y - y1);
  sb = (int32_t)dx02 * (y - y0);
  for (; y <= y2; y++) {
    a = x1 + sa / dy12;
    b = x0 + sb / dy02;
    sa += dx12; sb += dx02;
    if (a > b) SWAP16(a, b);
    drawFastHLine(a, y, b - a + 1, c);
  }
}

void Oled::drawChar(int16_t x, int16_t y, unsigned char ch, uint16_t c, uint8_t size) {
  for (int8_t i = 0; i < 5; i++) {
    uint8_t line = font5x7[ch * 5 + i];
    for (int8_t j = 0; j < 8; j++, line >>= 1) {
      if (!(line & 1)) continue;
      if (size == 1) drawPixel(x + i, y + j, c);
      else fillRect(x + i * size, y + j * size, size, size, c);
    }
  }
}

void Oled::write(char ch) {
  if (ch == '\n') { cx = 0; cy += ts * 8; }
  else if (ch != '\r') {
    if (cx + ts * 6 > W) { cx = 0; cy += ts * 8; }  // salto de línea automático
    drawChar(cx, cy, (unsigned char)ch, tc, ts);
    cx += ts * 6;
  }
}

void Oled::print(const char *s) { while (*s) write(*s++); }
void Oled::print(int v) { char b[16]; snprintf(b, sizeof b, "%d", v); print(b); }
void Oled::print(long v) { char b[24]; snprintf(b, sizeof b, "%ld", v); print(b); }
void Oled::print(unsigned long v) { char b[24]; snprintf(b, sizeof b, "%lu", v); print(b); }
