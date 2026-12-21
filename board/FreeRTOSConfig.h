#pragma once
#define configUSE_PREEMPTION 1
#define configUSE_IDLE_HOOK 0
#define configUSE_TICK_HOOK 0
#define configCPU_CLOCK_HZ 16000000UL
#define configTICK_RATE_HZ 1000
#define configMAX_PRIORITIES 5
#define configMINIMAL_STACK_SIZE 160
#define configTOTAL_HEAP_SIZE 24576
#define configMAX_TASK_NAME_LEN 16
#define configUSE_16_BIT_TICKS 0
#define configUSE_MUTEXES 1
#define configKERNEL_INTERRUPT_PRIORITY 240
#define configMAX_SYSCALL_INTERRUPT_PRIORITY 80
#define configUSE_TIMERS 0
#define INCLUDE_vTaskDelay 1
#define configASSERT(x)                                                        \
  do {                                                                         \
    if (!(x))                                                                  \
      for (;;) {                                                               \
      }                                                                        \
  } while (0)
