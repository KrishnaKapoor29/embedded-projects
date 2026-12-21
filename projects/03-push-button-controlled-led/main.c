#include "lab.h"
bool debounce(unsigned *history, bool down, bool old) {
  *history = ((*history << 1) | down) & 15;
  return *history == 15 ? true : *history == 0 ? false : old;
}
#ifdef HOST
int main(void) {
  unsigned h = 0;
  bool s = false;
  for (int i = 0; i < 6; i++)
    s = debounce(&h, i != 1, s);
  assert(s);
  for (int i = 0; i < 4; i++)
    s = debounce(&h, 0, s);
  assert(!s);
  return 0;
}
#else
void run(void) {
  setup();
  unsigned h = 0;
  bool s = false;
  for (;;) {
    s = debounce(&h, !input(CPORT, 13), s);
    out(A, 5, s);
    delay_ms(5);
  }
}
#endif
