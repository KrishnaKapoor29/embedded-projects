#include "lab.h"
int cause(uint32_t csr) {
  return (csr & (1u << 29)) ? 2 : (csr & (1u << 30)) ? 1 : 0;
}
#ifdef HOST
int main(void) {
  assert(cause(0) == 0 && cause(1u << 29) == 2 && cause(1u << 30) == 1);
  return 0;
}
#else
#define IW 0x40003000u
#define WW 0x40002c00u
enum { WINDOW = 0 };
void run(void) {
  setup();
  report("reset 2=IWDG 1=WWDG ", cause(REG(RCC + 0x74)));
  REG(RCC + 0x74) |= 1 << 24;
  if (WINDOW) {
    REG(RCC + 64) |= 1 << 11;
    (void)REG(RCC + 64);
    REG(WW + 4) = (2 << 7) | 0x60;
    REG(WW) = 255;
  } else {
    REG(IW) = 0xcccc;
    REG(IW) = 0x5555;
    REG(IW + 4) = 4;
    REG(IW + 8) = 999;
    while (REG(IW + 12)) {
    }
    REG(IW) = 0xaaaa;
  }
  for (;;) {
    delay_ms(40);
    if (!input(CPORT, 13))
      for (;;) {
      }
    if (WINDOW)
      REG(WW) = 255;
    else
      REG(IW) = 0xaaaa;
  }
}
#endif
