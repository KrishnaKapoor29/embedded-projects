#include "lab.h"
bool high(int x) { return x >= 3000 && x <= 4095; }
#ifdef HOST
int main(void) {
  assert(!high(2999) && high(3000) && !high(-1));
  return 0;
}
#else
QueueHandle_t samples;
SemaphoreHandle_t alarm_event, console;
void log_value(const char *s, int x) {
  xSemaphoreTake(console, portMAX_DELAY);
  report(s, x);
  xSemaphoreGive(console);
}
void acquire(void *p) {
  (void)p;
  for (;;) {
    int x = read_adc(0);
    xQueueSend(samples, &x, portMAX_DELAY);
    if (high(x))
      xSemaphoreGive(alarm_event);
    vTaskDelay(pdMS_TO_TICKS(200));
  }
}
void monitor(void *p) {
  (void)p;
  for (;;) {
    int x;
    if (xQueueReceive(samples, &x, portMAX_DELAY))
      log_value("ADC=", x);
  }
}
void alarm_task(void *p) {
  (void)p;
  for (;;) {
    if (xSemaphoreTake(alarm_event, portMAX_DELAY)) {
      out(A, 5, 1);
      log_value("ALARM=", 1);
      vTaskDelay(50);
      out(A, 5, 0);
    }
  }
}
void run(void) {
  setup();
  analog();
  samples = xQueueCreate(4, sizeof(int));
  alarm_event = xSemaphoreCreateBinary();
  console = xSemaphoreCreateMutex();
  configASSERT(samples && alarm_event && console);
  spawn(acquire, "sample", 3);
  spawn(monitor, "console", 1);
  spawn(alarm_task, "alarm", 2);
  vTaskStartScheduler();
}
#endif
