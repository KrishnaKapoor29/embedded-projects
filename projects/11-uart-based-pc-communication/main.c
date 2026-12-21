#include "lab.h"
int command(const char *s, unsigned n) {
  if (n == 2 && s[0] == 79 && s[1] == 78)
    return 1;
  if (n == 3 && s[0] == 79 && s[1] == 70 && s[2] == 70)
    return 0;
  return -1;
}
#ifdef HOST
int main(void) {
  assert(command("ON", 2) == 1 && command("OFF", 3) == 0 &&
         command("ONXYZ", 5) < 0);
  return 0;
}
#else
void run(void) {
  setup();
  char buf[4];
  unsigned n = 0;
  for (;;) {
    int c = rx();
    if (c < 0 || c == 13)
      continue;
    if (c != 10) {
      if (n < 4)
        buf[n++] = c;
      continue;
    }
    int v = command(buf, n);
    n = 0;
    if (v >= 0)
      out(A, 5, v);
    send_text(v < 0 ? "ERR\r\n" : "ACK\r\n");
  }
}
#endif
