#include "lab.h"
typedef struct {
  unsigned n;
  uint8_t b[20];
} Parser;
unsigned feed(Parser *p, uint8_t c) {
  if (!p->n && c != 165)
    return 0;
  if (p->n == 1 && (!c || c > 16)) {
    p->n = 0;
    return 0;
  }
  p->b[p->n++] = c;
  if (p->n < 2 || p->n != p->b[1] + 4u)
    return 0;
  unsigned n = p->n;
  p->n = 0;
  return crc16(p->b + 1, n - 3) == (p->b[n - 2] | p->b[n - 1] << 8) ? n : 0;
}
#ifdef HOST
int main(void) {
  Parser p = {0};
  uint8_t a[] = {165, 1, 0, 0, 32};
  for (int i = 0; i < 5; i++)
    assert(feed(&p, a[i]) == (i == 4 ? 5u : 0u));
  a[4] ^= 1;
  for (int i = 0; i < 5; i++)
    assert(!feed(&p, a[i]));
  return 0;
}
#else
void run(void) {
  setup();
  Parser p = {0};
  for (;;) {
    int c = rx();
    if (c < 0)
      continue;
    unsigned n = feed(&p, c);
    for (unsigned i = 0; i < n; i++)
      tx(p.b[i]);
  }
}
#endif
