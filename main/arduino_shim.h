// Capa mínima que reemplaza las funciones de Arduino usadas por ORBIT OS,
// implementada directamente sobre ESP-IDF (GPIO, LEDC, NVS, esp_timer).
#pragma once

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <type_traits>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"
#include "esp_random.h"
#include "esp_rom_sys.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "nvs_flash.h"
#include "nvs.h"

#define HIGH 1
#define LOW 0

typedef uint8_t byte;

// ---- tiempo ----
static inline unsigned long millis() { return (unsigned long)(esp_timer_get_time() / 1000); }
static inline void delay(unsigned long ms) { vTaskDelay(pdMS_TO_TICKS(ms)); }

// ---- utilidades numéricas ----
template <class A, class B> static inline auto min(A a, B b) -> std::common_type_t<A, B> { return a < b ? a : b; }
template <class A, class B> static inline auto max(A a, B b) -> std::common_type_t<A, B> { return a > b ? a : b; }
template <class T, class L, class H> static inline T constrain(T v, L lo, H hi) { return v < lo ? (T)lo : (v > hi ? (T)hi : v); }

// random(a, b) -> [a, b), con el RNG por hardware
static inline long random(long a, long b) { return a + (long)(esp_random() % (uint32_t)(b - a)); }

// ---- GPIO ----
static inline void pinInputPullup(int pin) {
  gpio_config_t c = {};
  c.pin_bit_mask = 1ULL << pin;
  c.mode = GPIO_MODE_INPUT;
  c.pull_up_en = GPIO_PULLUP_ENABLE;
  gpio_config(&c);
}
static inline void pinOutput(int pin, int level) {
  gpio_config_t c = {};
  c.pin_bit_mask = 1ULL << pin;
  c.mode = GPIO_MODE_OUTPUT;
  gpio_config(&c);
  gpio_set_level((gpio_num_t)pin, level);
}
static inline void digitalWrite(int pin, int level) { gpio_set_level((gpio_num_t)pin, level); }
static inline int digitalRead(int pin) { return gpio_get_level((gpio_num_t)pin); }

// ---- Buzzer: tone() con LEDC ----
static esp_timer_handle_t g_toneTimer;
static int g_tonePin = -1;

static inline void toneInit(int pin) {
  g_tonePin = pin;
  ledc_timer_config_t t = {};
  t.speed_mode = LEDC_LOW_SPEED_MODE;
  t.duty_resolution = LEDC_TIMER_10_BIT;
  t.timer_num = LEDC_TIMER_0;
  t.freq_hz = 1000;
  t.clk_cfg = LEDC_AUTO_CLK;
  ledc_timer_config(&t);
  ledc_channel_config_t ch = {};
  ch.gpio_num = pin;
  ch.speed_mode = LEDC_LOW_SPEED_MODE;
  ch.channel = LEDC_CHANNEL_0;
  ch.timer_sel = LEDC_TIMER_0;
  ch.duty = 0;
  ledc_channel_config(&ch);
  esp_timer_create_args_t a = {};
  a.callback = [](void *) {
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 0);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
  };
  a.name = "tone";
  esp_timer_create(&a, &g_toneTimer);
}

static inline void tone(unsigned int freq, unsigned long durationMs) {
  esp_timer_stop(g_toneTimer);
  ledc_set_freq(LEDC_LOW_SPEED_MODE, LEDC_TIMER_0, freq);
  ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 512);  // 50 %
  ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
  esp_timer_start_once(g_toneTimer, durationMs * 1000ULL);
}

static inline void noTone() {
  esp_timer_stop(g_toneTimer);
  ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 0);
  ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
}

// ---- Preferences -> NVS ----
class Preferences {
 public:
  bool begin(const char *ns, bool = false) {
    esp_err_t e = nvs_flash_init();
    if (e == ESP_ERR_NVS_NO_FREE_PAGES || e == ESP_ERR_NVS_NEW_VERSION_FOUND) {
      nvs_flash_erase();
      e = nvs_flash_init();
    }
    return e == ESP_OK && nvs_open(ns, NVS_READWRITE, &h) == ESP_OK;
  }
  bool getBool(const char *k, bool def) { uint8_t v; return nvs_get_u8(h, k, &v) == ESP_OK ? v != 0 : def; }
  int getInt(const char *k, int def) { int32_t v; return nvs_get_i32(h, k, &v) == ESP_OK ? v : def; }
  void putBool(const char *k, bool v) { nvs_set_u8(h, k, v); nvs_commit(h); }
  void putInt(const char *k, int v) { nvs_set_i32(h, k, v); nvs_commit(h); }
 private:
  nvs_handle_t h = 0;
};
