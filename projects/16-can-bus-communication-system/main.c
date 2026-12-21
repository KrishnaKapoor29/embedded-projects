#include "lab.h"
bool accepts(unsigned id, int dlc) { return id == 0x321 && dlc == 2; }
#ifdef HOST
int main(void) {
  assert(accepts(801, 2) && !accepts(800, 2) && !accepts(801, 8));
  return 0;
}
#else
#include "can.h"
enum { ROLE = 0 };
void run(void) {
  setup();
  if (!can_start(ROLE == 0))
    return;
  for (;;) {
    if (ROLE != 2) {
      if (!can_send(0x320, 800) || !can_send(CID, 801))
        return;
    }
    delay_ms(100);
    int v;
    while ((v = can_read()) >= 0)
      report(accepts(v, 2) ? "accepted=" : "unexpected=", v);
    delay_ms(400);
  }
}
#endif
