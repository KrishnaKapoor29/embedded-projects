#include "lab.h"
bool blank(uint32_t id, uint32_t word) {
  return id == 0xef4016 && word == UINT32_MAX;
}
#ifdef HOST
int main(void) {
  assert(blank(0xef4016, UINT32_MAX) && !blank(0, UINT32_MAX) &&
         !blank(0xef4016, 1));
  return 0;
}
#else
#include "spi.h"
void begin(int op) {
  select_chip(true);
  transfer(op);
  for (int i = 0; i < 3; i++)
    transfer(0);
}
unsigned read_n(int n) {
  unsigned v = 0;
  while (n--)
    v = (v << 8) | transfer(255);
  select_chip(false);
  return v;
}
void run(void) {
  setup();
  spi_init();
  delay_ms(10);
  select_chip(true);
  transfer(159);
  unsigned id = read_n(3);
  report("JEDEC decimal=", id);
  begin(3);
  if (!blank(id, read_n(4))) {
    send_text("wrong ID or occupied\r\n");
    return;
  }
  send_text("W writes test word\r\n");
  while (rx() != 'W') {
  }
  write_enable();
  begin(2);
  for (int i = 1; i <= 4; i++)
    transfer(i);
  select_chip(false);
  if (!ready())
    return;
  begin(3);
  send_text(read_n(4) == 0x01020304 ? "PASS\r\n" : "FAIL\r\n");
}
#endif
