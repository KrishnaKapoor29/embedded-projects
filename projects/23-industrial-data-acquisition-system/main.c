#include "lab.h"
typedef struct {
  unsigned lo, hi, sum, n;
} Stats;
void push(Stats *s, unsigned x) {
  if (!s->n || x < s->lo)
    s->lo = x;
  if (x > s->hi)
    s->hi = x;
  s->sum += x;
  s->n++;
}
#ifdef HOST
int main(void) {
  Stats s = {0};
  push(&s, 200);
  push(&s, 400);
  assert(s.lo == 200 && s.hi == 400 && s.sum / s.n == 300);
  return 0;
}
#else
#include "scan.h"
void run(void) {
  setup();
  scan_init();
  send_text("channel,min,mean,max\r\n");
  for (;;) {
    Stats s[2] = {0};
    volatile uint16_t v[2];
    for (int k = 0; k < 16; k++) {
      if (!pair(v)) {
        send_text("DMA error\r\n");
        return;
      }
      for (int i = 0; i < 2; i++)
        push(&s[i], v[i]);
      delay_ms(10);
    }
    for (int i = 0; i < 2; i++) {
      number(i);
      tx(',');
      number(s[i].lo);
      tx(',');
      number(s[i].sum / s[i].n);
      tx(',');
      report("", s[i].hi);
    }
  }
}
#endif
