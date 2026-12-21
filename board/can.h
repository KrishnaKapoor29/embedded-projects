#pragma once
#define CAN 0x40006400u
#define CID 0x321u
static bool can_start(bool internal) {
  REG(RCC + 0x40) |= 1u << 25;
  if (!internal) {
    pin(A, 11, 2, 9);
    pin(A, 12, 2, 9);
  }
  (void)REG(RCC + 0x40);
  REG(CAN) = 1;
  if (!wait_bits(CAN + 4, 3, 1))
    return false;
  REG(CAN + 0x1c) = (internal ? 0xc0000000u : 0) | 1 | (12u << 16) | (1u << 20);
  REG(CAN + 0x200) |= 1;
  REG(CAN + 0x20c) |= 1;
  REG(CAN + 0x240) = CID << 21;
  REG(CAN + 0x244) = (0x7ffu << 21) | 6;
  REG(CAN + 0x21c) |= 1;
  REG(CAN + 0x200) &= ~1u;
  REG(CAN) = 0;
  return wait_bits(CAN + 4, 1, 0);
}
static bool can_send(unsigned id, uint16_t value) {
  if (!wait_bits(CAN + 8, 1u << 26, 1u << 26))
    return false;
  REG(CAN + 0x184) = 2;
  REG(CAN + 0x188) = value;
  REG(CAN + 0x180) = (id << 21) | 1;
  return true;
}
static int can_read(void) {
  if (!(REG(CAN + 12) & 3))
    return -1;
  int v = (REG(CAN + 0x1b4) & 15) == 2 ? (int)(REG(CAN + 0x1b8) & 65535) : -1;
  REG(CAN + 12) = 32;
  return v;
}
