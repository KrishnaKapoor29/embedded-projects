#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
static inline int clamp(int x, int lo, int hi) {
  return x < lo ? lo : x > hi ? hi : x;
}
static inline uint16_t crc16(const uint8_t *p, unsigned n) {
  uint16_t crc = 0xffff;
  while (n--) {
    crc ^= *p++;
    for (int b = 0; b < 8; b++)
      crc = (crc >> 1) ^ ((crc & 1) ? 0xa001 : 0);
  }
  return crc;
}
#ifdef HOST
#include <assert.h>
#include <string.h>
#else
#include "io.h"
#define CPORT 0x40020800u
#define ADC 0x40012000u
#define TIM3 0x40000400u
static inline bool wait_bits(uint32_t address, unsigned mask, unsigned value) {
  for (unsigned i = 0; i < 300000; i++)
    if ((REG(address) & mask) == value)
      return true;
  return false;
}
static inline void out(uint32_t p, unsigned bit, bool high) {
  REG(p + 24) = 1u << (bit + (high ? 0 : 16));
}
static inline bool input(uint32_t p, unsigned bit) {
  return (REG(p + 16) >> bit) & 1;
}
static inline void pullup(uint32_t p, unsigned bit) {
  pin(p, bit, 0, 0);
  REG(p + 12) = (REG(p + 12) & ~(3u << (bit * 2))) | (1u << (bit * 2));
}
static inline void setup(void) {
  init();
  REG(RCC + 0x30) |= 4;
  (void)REG(RCC + 0x30);
  pin(A, 5, 1, 0);
  pullup(CPORT, 13);
}
static inline int rx(void) {
  return (REG(UART) & 32) ? (int)(REG(UART + 4) & 255) : -1;
}
static inline void tx(unsigned b) {
  while (!(REG(UART) & 128)) {
  }
  REG(UART + 4) = b & 255;
}
static inline void number(int v) {
  char buf[12];
  int n = 0;
  unsigned u = v;
  if (v < 0) {
    tx('-');
    u = 0u - u;
  }
  do {
    buf[n++] = '0' + u % 10;
    u /= 10;
  } while (u);
  while (n)
    tx(buf[--n]);
}
static inline void report(const char *label, int v) {
  send_text(label);
  number(v);
  send_text("\r\n");
}
static inline void analog(void) {
  pin(A, 0, 3, 0);
  pin(A, 1, 3, 0);
  REG(RCC + 0x44) |= 256;
  (void)REG(RCC + 0x44);
  REG(ADC + 0x10) = 63;
  REG(ADC + 8) = 1;
  delay_ms(2);
}
static inline int read_adc(unsigned channel) {
  REG(ADC + 0x34) = channel;
  REG(ADC + 8) |= 1u << 30;
  if (!wait_bits(ADC, 2, 2))
    return -1;
  return REG(ADC + 0x4c) & 4095;
}
static inline void pwm_init(void) {
  REG(RCC + 0x40) |= 2;
  (void)REG(RCC + 0x40);
  pin(A, 6, 2, 2);
  REG(TIM3 + 0x2c) = 999;
  REG(TIM3 + 0x18) = 0x68;
  REG(TIM3 + 0x20) = 1;
  REG(TIM3 + 20) = 1;
  REG(TIM3) = 1;
}
static inline void duty(int permille) {
  REG(TIM3 + 0x34) = clamp(permille, 0, 1000);
}
#ifdef RTOS
#include "FreeRTOS.h"
#include "queue.h"
#include "semphr.h"
#include "task.h"
static inline void spawn(TaskFunction_t f, const char *name,
                         unsigned priority) {
  BaseType_t ok = xTaskCreate(f, name, 400, NULL, priority, NULL);
  configASSERT(ok == pdPASS);
}
#endif
#endif
