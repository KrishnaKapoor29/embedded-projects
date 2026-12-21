#include "lab.h"
typedef struct {
  int low;
  bool fault;
} Guard;
int regulate(Guard *g, int speed, int current) {
  if (speed < 0 || current < 0 || current >= 3000)
    g->fault = true;
  if (!g->fault) {
    g->low = speed < 150 ? g->low + 1 : 0;
    if (g->low >= 25)
      g->fault = true;
  }
  return g->fault ? 0 : clamp(400 + (2000 - speed) / 4, 0, 750);
}
#ifdef HOST
int main(void) {
  Guard g = {0};
  assert(regulate(&g, 2000, 0) == 400);
  for (int i = 0; i < 25; i++)
    regulate(&g, 0, 0);
  assert(regulate(&g, 2000, 0) == 0);
  g = (Guard){0};
  assert(!regulate(&g, 1000, 3000));
  return 0;
}
#else
void run(void) {
  setup();
  analog();
  pwm_init();
  Guard g = {0};
  while (!input(CPORT, 13)) {
  }
  while (input(CPORT, 13)) {
  }
  while (!g.fault) {
    int speed = read_adc(0), current = read_adc(1);
    if (rx() == 88)
      g.fault = true;
    duty(regulate(&g, speed, current));
    delay_ms(20);
  }
  duty(0);
  send_text("STOP latched\r\n");
}
#endif
