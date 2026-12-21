#include "lab.h"
enum phase { RED, GREEN, AMBER };
enum phase light(unsigned t) {
  t %= 10;
  return t < 5 ? RED : t < 9 ? GREEN : AMBER;
}
#ifdef HOST
int main(void) {
  assert(light(4) == RED && light(5) == GREEN && light(9) == AMBER &&
         light(10) == RED);
  return 0;
}
#else
void run(void) {
  setup();
  for (int j = 4; j <= 6; j++)
    pin(B, j, 1, 0);
  for (unsigned t = 0;; t++) {
    unsigned mask = 16u << light(t);
    REG(B + 24) = mask | ((112 ^ mask) << 16);
    delay_ms(1000);
  }
}
#endif
