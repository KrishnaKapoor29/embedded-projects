#include "lab.h"
int temp(int raw) { return (raw * 3300 + 2047) / 4095 - 500; }
#ifdef HOST
int main(void) {
  assert(temp(0) == -500 && temp(931) == 250 && temp(4095) == 2800);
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
    report("deciC=", temp(v));
    delay_ms(500);
  }
}
#endif
