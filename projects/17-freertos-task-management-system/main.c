#include "lab.h"
unsigned period(bool fast) { return fast ? 250 : 1000; }
#ifdef HOST
int main(void) {
  assert(period(0) == 4 * period(1));
  return 0;
}
#else
void blink(void *p) {
  (void)p;
  bool on = false;
  for (;;) {
    on = !on;
    out(A, 5, on);
    vTaskDelay(pdMS_TO_TICKS(period(true)));
  }
}
void status(void *p) {
  (void)p;
  for (;;) {
    report("tick=", xTaskGetTickCount());
    vTaskDelay(pdMS_TO_TICKS(period(false)));
  }
}
void run(void) {
  setup();
  spawn(blink, "heartbeat", 2);
  spawn(status, "report", 1);
  vTaskStartScheduler();
}
#endif
