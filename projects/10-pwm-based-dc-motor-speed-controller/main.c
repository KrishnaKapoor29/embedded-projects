#include "lab.h"
int speed(int x) { return x < 100 ? 0 : x * 1000 / 4095; }
#ifdef HOST
int main(void) {
  assert(speed(-1) == 0 && speed(99) == 0 && speed(2048) == 500 &&
         speed(4095) == 1000);
  return 0;
}
#else
void run(void) {
  setup();
  analog();
  pwm_init();
  for (;;) {
    duty(speed(read_adc(0)));
    delay_ms(20);
  }
}
#endif
