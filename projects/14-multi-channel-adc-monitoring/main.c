#include "lab.h"
int smooth(int last, int v) { return (3 * last + v + 2) / 4; }
#ifdef HOST
int main(void) {
  assert(smooth(0, 400) == 100 && smooth(400, 0) == 300 &&
         smooth(4095, 4095) == 4095);
  return 0;
}
#else
#include "scan.h"
void run(void) {
  setup();
  scan_init();
  volatile uint16_t v[2];
  int f[2] = {0};
  for (;;) {
    if (!pair(v)) {
      send_text("DMA fault\r\n");
      return;
    }
    for (int i = 0; i < 2; i++) {
      f[i] = smooth(f[i], v[i]);
      report(i ? "B=" : "A=", f[i]);
    }
    delay_ms(100);
  }
}
#endif
