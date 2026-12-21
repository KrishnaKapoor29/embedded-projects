#include "lab.h"
int mv(int raw) { return (raw * 6600 + 2047) / 4095; }
#ifdef HOST
int main(void) {
  assert(mv(0) == 0 && mv(2048) == 3301 && mv(4095) == 6600);
  return 0;
}
#else
void run(void) {
  setup();
  analog();
  for (;;) {
    int v = read_adc(0);
    if (v < 0)
      return;
    report("mV=", mv(v));
    delay_ms(250);
  }
}
#endif
