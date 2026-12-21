#include "lab.h"
enum Mode { IDLE, RUNNING, FAULT };
enum Mode transition(enum Mode m, int e) {
  if (e == 82)
    return IDLE;
  if (m == FAULT || e == 70)
    return FAULT;
  if (e == 83)
    return RUNNING;
  if (e == 88)
    return IDLE;
  return m;
}
#ifdef HOST
int main(void) {
  assert(transition(IDLE, 83) == RUNNING && transition(RUNNING, 70) == FAULT &&
         transition(FAULT, 83) == FAULT && transition(FAULT, 82) == IDLE);
  return 0;
}
#else
#include "can.h"
void run(void) {
  setup();
  if (!can_start(true))
    return;
  enum Mode m = IDLE;
  for (;;) {
    int c = rx();
    if (c >= 0 && !can_send(CID, c))
      return;
    int event = can_read();
    if (event < 0)
      continue;
    m = transition(m, event);
    report("mode=", m);
    if (event == 'D' || m == FAULT)
      report("simulated_fault=", m == FAULT);
  }
}
#endif
