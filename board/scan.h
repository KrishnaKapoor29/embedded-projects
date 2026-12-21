#pragma once
#define DMA2 0x40026400u
// ADC1 scan order PA0, PA1. DMA2 stream 0 channel 0, normal mode.
static void scan_init(void) {
  analog();
  REG(RCC + 0x30) |= 1u << 22;
  (void)REG(RCC + 0x30);
  REG(ADC + 4) = 1 << 8;
  REG(ADC + 0x2c) = 1 << 20;
  REG(ADC + 0x34) = 1 << 5;
}
static bool pair(volatile uint16_t *dst) {
  if (!wait_bits(DMA2 + 16, 1, 0))
    return false;
  REG(DMA2 + 8) = 0x3d;
  REG(DMA2 + 20) = 2;
  REG(DMA2 + 24) = ADC + 0x4c;
  REG(DMA2 + 28) = (uintptr_t)dst;
  REG(DMA2 + 16) = (1 << 13) | (1 << 11) | (1 << 10) | 1;
  REG(ADC + 8) = 1;
  REG(ADC + 8) = 1 | (1 << 8) | (1u << 30);
  return wait_bits(DMA2, 32, 32);
}
