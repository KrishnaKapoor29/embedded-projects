#include "lab.h"
int classify(int x) { return x < 0 ? 3 : x < 100 ? 1 : x > 3995 ? 2 : 0; }
int confirm(int code, int *last, int *count, int current) {
  if (code != *last) {
    *last = code;
    *count = 0;
  }
  if (*count < 3)
    ++*count;
  return *count == 3 ? code : current;
}
#ifdef HOST
int main(void) {
  int l = 0, n = 0;
  assert(classify(-1) == 3 && classify(4000) == 2);
  for (int i = 0; i < 3; i++)
    assert(confirm(1, &l, &n, 0) == (i == 2));
  return 0;
}
#else
void run(void) {
  setup();
  analog();
  struct event {
    unsigned t;
    int code;
  } log[8];
  unsigned total = 0;
  int last = 0, count = 0, state = 0;
  for (unsigned t = 0;; t++) {
    int s = confirm(classify(read_adc(0)), &last, &count, state);
    if (s != state) {
      log[total++ % 8] = (struct event){t, s};
      state = s;
      report("state=", s);
    }
    if (rx() == 'D')
      for (unsigned i = total > 8 ? total - 8 : 0; i < total; i++) {
        report("sample=", log[i % 8].t);
        report("code=", log[i % 8].code);
      }
    delay_ms(100);
  }
}
#endif
