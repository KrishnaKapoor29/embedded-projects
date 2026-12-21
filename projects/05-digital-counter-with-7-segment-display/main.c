#include "lab.h"
unsigned segments(unsigned count, bool units) {
  static const unsigned lut[] = {63, 6, 91, 79, 102, 109, 125, 7, 127, 111};
  return lut[(units ? count : count / 10) % 10];
}
#ifdef HOST
int main(void) {
  assert(segments(18, 0) == 6 && segments(18, 1) == 127 &&
         segments(100, 0) == 63);
  return 0;
}
#else
void run(void) {
  setup();
  for (int i = 0; i < 7; i++)
    pin(CPORT, i, 1, 0);
  pin(B, 4, 1, 0);
  pin(B, 5, 1, 0);
  for (unsigned i = 0;; i = (i + 1) % 50000) {
    REG(B + 24) = 48u << 16;
    unsigned bits = segments(i / 500, i & 1);
    REG(CPORT + 24) = bits | ((127 ^ bits) << 16);
    out(B, 4 + (i & 1), 1);
    delay_ms(2);
  }
}
#endif
