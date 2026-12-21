#include "lab.h"
unsigned nibble(unsigned v, bool high) { return (v >> (high ? 4 : 0)) & 15; }
#ifdef HOST
int main(void) {
  assert(nibble(0xA5, 1) == 10 && nibble(0xA5, 0) == 5);
  return 0;
}
#else
void pulse(unsigned n) {
  REG(CPORT + 24) = n | ((15 ^ n) << 16);
  out(B, 5, 1);
  delay_ms(1);
  out(B, 5, 0);
  delay_ms(2);
}
void lcd(bool data, unsigned b) {
  out(B, 4, data);
  pulse(nibble(b, 1));
  pulse(nibble(b, 0));
}
void run(void) {
  setup();
  for (int i = 0; i < 4; i++)
    pin(CPORT, i, 1, 0);
  pin(B, 4, 1, 0);
  pin(B, 5, 1, 0);
  delay_ms(60);
  pulse(3);
  delay_ms(7);
  pulse(3);
  pulse(3);
  pulse(2);
  lcd(0, 0x28);
  lcd(0, 12);
  lcd(0, 1);
  lcd(0, 6);
  for (const char *s = "STM32 LAB"; *s; s++)
    lcd(1, *s);
  for (unsigned t = 0;; t++) {
    lcd(0, 0xc0);
    lcd(1, '0' + t % 10);
    delay_ms(1000);
  }
}
#endif
