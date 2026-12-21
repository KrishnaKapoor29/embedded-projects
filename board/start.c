#include <stdint.h>
extern uint32_t _data, _edata, _load, _bss, _end, _stack;
extern void run(void);
static void halt(void) {
  for (;;) {
  }
}
static void reset(void) {
  uint32_t *s = &_load;
  for (uint32_t *d = &_data; d < &_edata;)
    *d++ = *s++;
  for (uint32_t *d = &_bss; d < &_end;)
    *d++ = 0;
  run();
  halt();
}
#ifdef RTOS
extern void vPortSVCHandler(void), xPortPendSVHandler(void),
    xPortSysTickHandler(void);
#else
#define vPortSVCHandler halt
#define xPortPendSVHandler halt
#define xPortSysTickHandler halt
#endif
__attribute__((section(".vectors"), used))
const uintptr_t vectors[16] = {(uintptr_t)&_stack,
                               (uintptr_t)reset,
                               [2 ... 10] = (uintptr_t)halt,
                               [11] = (uintptr_t)vPortSVCHandler,
                               [12 ... 13] = (uintptr_t)halt,
                               [14] = (uintptr_t)xPortPendSVHandler,
                               [15] = (uintptr_t)xPortSysTickHandler};
