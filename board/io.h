#pragma once
#include <stdint.h>
#define REG(a) (*(volatile uint32_t *)(a))
#define RCC 0x40023800u
#define A 0x40020000u
#define B 0x40020400u
#define UART 0x40004400u

static inline void pin(uint32_t port, unsigned n, unsigned mode, unsigned af) {
  unsigned shift = 2 * n;
  REG(port) = (REG(port) & ~(3u << shift)) | (mode << shift);
  uint32_t addr = port + 0x20 + 4 * (n / 8);
  shift = 4 * (n % 8);
  REG(addr) = (REG(addr) & ~(15u << shift)) | (af << shift);
}

static inline void init(void) {
  REG(RCC + 0x30) |= 3;
  REG(RCC + 0x40) |= 1u << 17;
  (void)REG(RCC + 0x40);
  pin(A, 2, 2, 7);
  pin(A, 3, 2, 7);
  REG(UART + 8) = 139; // HSI 16 MHz, 115200 baud
  REG(UART + 12) = (1u << 13) | 12;
  REG(0xe000e014) = 15999;
  REG(0xe000e018) = 0;
  REG(0xe000e010) = 5; // SysTick, polling only
}

static inline void delay_ms(unsigned ms) {
  (void)REG(0xe000e010);
  while (ms)
    if (REG(0xe000e010) & (1u << 16))
      --ms;
}

static inline void send_text(const char *s) {
  while (*s) {
    while (!(REG(UART) & 128)) {
    }
    REG(UART + 4) = *s++;
  }
}
