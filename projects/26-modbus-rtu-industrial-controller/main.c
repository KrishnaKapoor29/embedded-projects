#include "lab.h"
int respond(const uint8_t *in, uint8_t *o, int *state) {
  if (in[0] != 1 || crc16(in, 6) != (in[6] | in[7] << 8))
    return 0;
  int f = in[1], v = in[4] * 256 + in[5];
  int err = (f != 3 && f != 6)                          ? 1
            : (in[2] || in[3])                          ? 2
            : ((f == 3 && v != 1) || (f == 6 && v > 1)) ? 3
                                                        : 0;
  int n = 0;
  o[n++] = 1;
  o[n++] = err ? f | 128 : f;
  if (err)
    o[n++] = err;
  else if (f == 3) {
    o[n++] = 2;
    o[n++] = 0;
    o[n++] = *state;
  } else {
    *state = v;
    for (int i = 2; i < 6; i++)
      o[n++] = in[i];
  }
  unsigned crc = crc16(o, n);
  o[n++] = crc;
  o[n++] = crc >> 8;
  return n;
}
#ifdef HOST
int main(void) {
  uint8_t req[] = {1, 3, 0, 0, 0, 1, 0x84, 0x0a}, o[8];
  int v = 1;
  assert(respond(req, o, &v) == 7 && o[4] == 1 && crc16(o, 7) == 0);
  req[1] = 6;
  req[5] = 0;
  unsigned c = crc16(req, 6);
  req[6] = c;
  req[7] = c >> 8;
  assert(respond(req, o, &v) == 8 && !v);
  req[6] ^= 1;
  assert(!respond(req, o, &v));
  return 0;
}
#else
#define U3 0x40004800u
void run(void) {
  setup();
  REG(RCC + 64) |= 1 << 18;
  pin(CPORT, 10, 2, 7);
  pin(CPORT, 11, 2, 7);
  pin(B, 4, 1, 0);
  REG(U3 + 8) = 1667;
  REG(U3 + 16) = 2 << 12;
  REG(U3 + 12) = 8204;
  uint8_t in[8], o[8];
  int n = 0, led = 0, idle = 0;
  for (;;) {
    if (REG(U3) & 32) {
      int c = REG(U3 + 4) & 255;
      if (n < 8)
        in[n++] = c;
      else
        n = 9;
      idle = 0;
      (void)REG(0xe000e010);
    }
    if (n && (REG(0xe000e010) & 65536) && ++idle >= 5) {
      int len = n == 8 ? respond(in, o, &led) : 0;
      n = 0;
      if (!len)
        continue;
      out(A, 5, led);
      out(B, 4, 1);
      for (int i = 0; i < len; i++) {
        while (!(REG(U3) & 128)) {
        }
        REG(U3 + 4) = o[i];
      }
      while (!(REG(U3) & 64)) {
      }
      out(B, 4, 0);
    }
  }
}
#endif
