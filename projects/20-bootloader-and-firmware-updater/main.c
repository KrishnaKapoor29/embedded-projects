#include "lab.h"
enum { BASE = 0x08020000, MAX_IMAGE = 32768 };
bool valid(unsigned n, unsigned sp, unsigned pc) {
  return n >= 64 && n <= MAX_IMAGE && sp > 0x20000000 && sp <= 0x20020000 &&
         !(sp & 7) && (pc & 1) && pc >= BASE + 64 && pc < BASE + n;
}
#ifdef HOST
int main(void) {
  assert(valid(256, 0x20020000, BASE + 65));
  assert(!valid(256, 0x20020000, BASE + 64) &&
         !valid(MAX_IMAGE + 1, 0x20020000, BASE + 65) &&
         !valid(256, 0, BASE + 65));
  assert(crc16((const uint8_t *)"123456789", 9) == 0x4b37);
  return 0;
}
#else
#define FLASH 0x40023c00u
#define META (BASE + MAX_IMAGE)
static uint32_t staging[MAX_IMAGE / 4];
static uint32_t receive(unsigned n) {
  uint32_t v = 0;
  for (unsigned i = 0; i < n; i++) {
    int c;
    while ((c = rx()) < 0) {
    }
    v |= (uint32_t)c << (8 * i);
  }
  return v;
}
static bool complete(void) {
  while (REG(FLASH + 12) & (1 << 16)) {
  }
  return !(REG(FLASH + 12) & 0xf2);
}
static bool program(unsigned address, uint32_t word) {
  REG(FLASH + 16) = 513;
  REG(address) = word;
  return complete() && REG(address) == word;
}
static bool install(unsigned n, unsigned crc) {
  REG(FLASH + 4) = 0x45670123;
  REG(FLASH + 4) = 0xcdef89ab;
  if (REG(FLASH + 16) & 0x80000000u)
    return false;
  REG(FLASH + 12) = 0xf3;
  REG(FLASH + 16) = 512 | (5 << 3) | 2;
  REG(FLASH + 16) |= 1 << 16;
  if (!complete())
    return false;
  for (unsigned i = 0; i < n; i += 4)
    if (!program(BASE + i, staging[i / 4]))
      return false;
  return program(META + 4, crc) && program(META, n);
}
void run(void) {
  setup();
  unsigned n = REG(META);
  if (input(CPORT, 13) && valid(n, REG(BASE), REG(BASE + 4)) &&
      crc16((const uint8_t *)BASE, n) == REG(META + 4)) {
    REG(0xe000e010) = 0;
    REG(0xe000ed08) = BASE;
    __asm volatile("dsb\n isb\n msr msp,%0\n bx %1" ::"r"(REG(BASE)),
                   "r"(REG(BASE + 4))
                   : "memory");
    __builtin_unreachable();
  }
  send_text("READY\r\n");
  if (receive(4) != 0x314b4b46)
    return;
  n = receive(4);
  unsigned crc = receive(2);
  if (n < 64 || n > MAX_IMAGE)
    return;
  for (unsigned i = 0; i < n; i++)
    ((uint8_t *)staging)[i] = receive(1);
  if (!valid(n, staging[0], staging[1]) ||
      crc16((uint8_t *)staging, n) != crc) {
    send_text("REJECT\r\n");
    return;
  }
  bool ok = install(n, crc);
  REG(FLASH + 16) = 0x80000000u;
  send_text(ok ? "RESET\r\n" : "FAIL\r\n");
}
#endif
