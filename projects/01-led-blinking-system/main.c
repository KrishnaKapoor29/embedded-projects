#include "lab.h"
bool state(unsigned half) { return !(half & 1); }
#ifdef HOST
int main(void) {
  assert(state(0) && !state(1) && state(2));
  return 0;
}
#else
void run(void) {
  setup();
  for (unsigned i = 0;; i++) {
    out(A, 5, state(i));
    delay_ms(500);
  }
}
#endif
