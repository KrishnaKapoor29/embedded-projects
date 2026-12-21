#include "lab.h"
int control(int old, int c) { return c == 49 ? 1 : c == 48 ? 0 : old; }
#ifdef HOST
int main(void) {
  assert(control(0, 49) == 1 && control(1, 48) == 0 && control(1, 10) == 1);
  return 0;
}
#else
void run(void) {
  setup();
  analog();
  int led = 0;
  for (;;) {
    int c;
    while ((c = rx()) >= 0)
      led = control(led, c);
    out(A, 5, led);
    number(read_adc(0));
    tx(',');
    report("", led);
    delay_ms(100);
  }
}
#endif
