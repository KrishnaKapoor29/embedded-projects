#include "lab.h"
typedef struct {
  int integral, last, temp;
} Plant;
int step(Plant *s, int target) {
  int error = target - s->temp;
  s->integral = clamp(s->integral + error, 0, 10000);
  int u =
      clamp(4 * error + s->integral / 10 - 2 * (s->temp - s->last), 0, 1000);
  s->last = s->temp;
  s->temp += (u - 2 * (s->temp - 250)) / 20;
  return u;
}
#ifdef HOST
int main(void) {
  Plant s = {0, 250, 250};
  for (int i = 0; i < 600; i++) {
    int u = step(&s, 500);
    assert(u >= 0 && u <= 1000);
  }
  assert(s.temp >= 495 && s.temp <= 505);
  return 0;
}
#else
void run(void) {
  setup();
  Plant s = {0, 250, 250};
  int ref = 500;
  for (;;) {
    int c = rx();
    if (c == 76)
      ref = 350;
    if (c == 72)
      ref = 500;
    int u = step(&s, ref);
    report("deciC=", s.temp);
    report("power_permille=", u);
    delay_ms(100);
  }
}
#endif
