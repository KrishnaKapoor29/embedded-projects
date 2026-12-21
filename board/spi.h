#pragma once
#define SPI 0x40013000u
static void spi_init(void) {
  REG(RCC + 0x44) |= 1u << 12;
  out(B, 6, 1);
  pin(B, 6, 1, 0);
  for (int i = 5; i <= 7; i++)
    pin(A, i, 2, 5);
  REG(SPI) = (3u << 8) | 64 | (5u << 3) | 4;
}
static uint8_t transfer(uint8_t b) {
  if (!wait_bits(SPI + 8, 2, 2))
    goto fault;
  REG(SPI + 12) = b;
  if (wait_bits(SPI + 8, 1, 1))
    return REG(SPI + 12);
fault:
  out(B, 6, 1);
  send_text("SPI timeout\r\n");
  for (;;) {
  }
}
static void select_chip(bool on) {
  if (!on && !wait_bits(SPI + 8, 128, 0)) {
    out(B, 6, 1);
    for (;;) {
    }
  }
  out(B, 6, !on);
}
static void write_enable(void) {
  select_chip(true);
  transfer(6);
  select_chip(false);
}
static bool ready(void) {
  for (int i = 0; i < 100; i++) {
    select_chip(true);
    transfer(5);
    int busy = transfer(255) & 1;
    select_chip(false);
    if (!busy)
      return true;
    delay_ms(1);
  }
  return false;
}
