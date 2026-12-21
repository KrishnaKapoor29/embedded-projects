#include "lab.h"
int enter(char c, unsigned *pos, bool *ok) {
  *ok &= c == "2580"[*pos];
  if (++*pos < 4)
    return 0;
  int result = *ok ? 1 : -1;
  *pos = 0;
  *ok = true;
  return result;
}
#ifdef HOST
int main(void) {
  unsigned p = 0;
  bool ok = true;
  for (int i = 0; i < 8; i++)
    assert(enter("00002580"[i], &p, &ok) == (i == 3 ? -1 : i == 7 ? 1 : 0));
  return 0;
}
#else
char scan(void) {
  for (int r = 0; r < 4; r++) {
    out(CPORT, r, 0);
    delay_ms(1);
    unsigned cols = (~REG(CPORT + 16) >> 4) & 15;
    out(CPORT, r, 1);
    for (int c = 0; c < 4; c++)
      if (cols == (1u << c))
        return "123A456B789C*0#D"[4 * r + c];
  }
  return 0;
}
void run(void) {
  setup();
  REG(CPORT + 4) |= 15;
  for (int i = 0; i < 4; i++) {
    out(CPORT, i, 1);
    pin(CPORT, i, 1, 0);
    pullup(CPORT, i + 4);
  }
  unsigned p = 0, fail = 0;
  bool ok = true;
  for (;;) {
    char k = scan();
    if (!k)
      continue;
    delay_ms(20);
    if (scan() != k)
      continue;
    while (scan()) {
    }
    delay_ms(20);
    int result = enter(k, &p, &ok);
    if (result > 0) {
      out(A, 5, 1);
      delay_ms(2000);
      out(A, 5, 0);
      fail = 0;
    } else if (result < 0 && ++fail == 3) {
      delay_ms(10000);
      fail = 0;
    }
  }
}
#endif
