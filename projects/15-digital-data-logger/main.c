#include "lab.h"
unsigned slot(unsigned index) { return index < 128 ? 2 * index : 0xffff; }
#ifdef HOST
int main(void) {
  assert(slot(0) == 0 && slot(127) == 254 && slot(128) == 65535);
  return 0;
}
#else
#include "spi.h"
void address(int op, unsigned i) {
  select_chip(true);
  transfer(op);
  transfer(0);
  transfer(slot(i));
}
void run(void) {
  setup();
  analog();
  spi_init();
  for (unsigned i = 0; i < 128; i++) {
    address(3, i);
    unsigned v = transfer(255) << 8;
    v |= transfer(255);
    select_chip(false);
    if (v == 65535) {
      send_text("L to log\r\n");
      while (rx() != 'L') {
      }
      int x = read_adc(0);
      if (x < 0)
        return;
      v = x;
      write_enable();
      address(2, i);
      transfer(v >> 8);
      transfer(v);
      select_chip(false);
      if (!ready())
        return;
    }
    report("raw=", v);
  }
  send_text("FULL\r\n");
}
#endif
