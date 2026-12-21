#include "lab.h"
unsigned pattern(unsigned i) {
  i %= 6;
  return 1u << (i > 3 ? 6 - i : i);
}
#ifdef HOST
int main(void) {
  unsigned expected[] = {1, 2, 4, 8, 4, 2, 1};
  for (unsigned i = 0; i < 7; i++)
    assert(pattern(i) == expected[i]);
  return 0;
}
#else
void run(void) {
  setup();
  for (int j = 4; j < 8; j++)
    pin(B, j, 1, 0);
  for (unsigned i = 0;; i++) {
    unsigned bits = pattern(i) << 4;
    REG(B + 24) = bits | ((240 ^ bits) << 16);
    delay_ms(150);
  }
}
#endif
