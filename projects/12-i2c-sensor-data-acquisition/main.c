#include "lab.h"
unsigned lux(unsigned raw) { return raw * 5 / 6; }
#ifdef HOST
int main(void) {
  assert(lux(0) == 0 && lux(120) == 100 && lux(65535) == 54612);
  return 0;
}
#else
#define I 0x40005400u
bool address(bool read) {
  REG(I) = 1 | 256 | (read ? 2048 : 0);
  if (!wait_bits(I + 20, 1, 1))
    return false;
  REG(I + 16) = 0x46 | read;
  if (!wait_bits(I + 20, 2, 2))
    return false;
  (void)REG(I + 24);
  return true;
}
void run(void) {
  setup();
  REG(RCC + 64) |= 1 << 21;
  REG(B + 4) |= 3 << 8;
  pin(B, 8, 2, 4);
  pin(B, 9, 2, 4);
  REG(I + 4) = 16;
  REG(I + 28) = 80;
  REG(I + 32) = 17;
  if (!address(false))
    goto fail;
  REG(I + 16) = 0x10;
  if (!wait_bits(I + 20, 4, 4))
    goto fail;
  REG(I) = 513;
  for (;;) {
    delay_ms(200);
    if (!address(true) || !wait_bits(I + 20, 4, 4))
      break;
    REG(I) |= 512;
    unsigned raw = REG(I + 16) << 8;
    raw |= REG(I + 16);
    report("lux=", lux(raw));
  }
fail:
  REG(I) |= 512;
  send_text("I2C error\r\n");
}
#endif
