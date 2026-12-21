# 17 · FreeRTOS Task Management System

[Series](../../README.md) / Advanced · Scheduling and reliability  
[Source](main.c) · [Board setup](../../docs/bench.md)

Run a priority-2 heartbeat task alongside a priority-1 status task. Both block between updates so the scheduler can run idle work.

## Wiring and data flow

```text
PA5 --> onboard LD2
USART2 PA2/PA3 <--> ST-LINK USB <--> PC
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 17 --host` for logic tests and `python build.py 17` for the tests and Cortex-M4 build. Program `build/17-freertos-task-management-system/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Measure a 500 ms LED cycle and a serial tick count every second. Compare priorities in the two spawn calls. The host test checks the cadence calculation, not scheduling.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
