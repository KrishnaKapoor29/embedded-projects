#include "lab.h"
typedef struct {
  int temp, light, flags;
} Reading;
Reading measure(int raw, int light) {
  int t = raw < 0 ? -999 : (raw * 3300 + 2047) / 4095 - 500;
  return (Reading){
      t, light, raw < 0 || light < 0 ? 4 : (t >= 300) | ((light < 500) << 1)};
}
#ifdef HOST
int main(void) {
  assert(measure(931, 600).flags == 0 && measure(1000, 400).flags == 3 &&
         measure(-1, 20).flags == 4);
  return 0;
}
#else
QueueHandle_t q;
void sample(void *arg) {
  (void)arg;
  for (;;) {
    int a = read_adc(0);
    int b = read_adc(1);
    Reading r = measure(a, b);
    xQueueSend(q, &r, portMAX_DELAY);
    vTaskDelay(1000);
  }
}
void display(void *arg) {
  (void)arg;
  Reading r;
  for (;;)
    if (xQueueReceive(q, &r, portMAX_DELAY)) {
      out(A, 5, r.flags != 0);
      number(r.temp);
      tx(',');
      number(r.light);
      tx(',');
      report("", r.flags);
    }
}
void run(void) {
  setup();
  analog();
  q = xQueueCreate(8, sizeof(Reading));
  configASSERT(q);
  spawn(sample, "sensors", 2);
  spawn(display, "log", 1);
  vTaskStartScheduler();
}
#endif
