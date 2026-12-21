#include "lab.h"
typedef struct {
  int filtered;
  bool armed, trip;
} Unit;
int cycle(Unit *s, int demand, int limit, int cmd) {
  if (limit < 0 || demand < 0 || limit >= 3500) {
    s->trip = true;
    s->armed = false;
    return 0;
  }
  if (cmd == 82 && limit < 3000) {
    s->trip = false;
    s->armed = false;
  }
  if (cmd == 88)
    s->armed = false;
  if (cmd == 65 && !s->trip)
    s->armed = true;
  s->filtered = (s->filtered * 3 + demand + 2) / 4;
  return s->armed ? s->filtered * 1000 / 4095 : 0;
}
#ifdef HOST
int main(void) {
  Unit u = {0};
  assert(!cycle(&u, 4095, 0, 0));
  assert(cycle(&u, 4095, 100, 65) > 0);
  assert(!cycle(&u, 4095, 3500, 65) && u.trip);
  assert(!cycle(&u, 4095, 3100, 82) && u.trip);
  assert(!cycle(&u, 4095, 2999, 82) && !u.trip);
  assert(cycle(&u, 4095, 0, 65) > 0);
  assert(!cycle(&u, 4095, 0, 88));
  assert(!cycle(&u, -1, 0, 0) && u.trip);
  return 0;
}
#else
#include "scan.h"
void run(void) {
  setup();
  scan_init();
  pwm_init();
  Unit u = {0};
  volatile uint16_t v[2];
  send_text("seq,raw,limit,filtered,duty,armed,trip\r\n");
  for (unsigned i = 0;; i++) {
    bool ok = pair(v);
    int a = ok ? v[0] : -1, b = ok ? v[1] : -1;
    int y = cycle(&u, a, b, rx());
    duty(y);
    out(A, 5, u.trip);
    int fields[] = {(int)i, a, b, u.filtered, y, u.armed, u.trip};
    for (int j = 0; j < 6; j++) {
      number(fields[j]);
      tx(',');
    }
    report("", u.trip);
    if (!ok)
      return;
    delay_ms(50);
  }
}
#endif
