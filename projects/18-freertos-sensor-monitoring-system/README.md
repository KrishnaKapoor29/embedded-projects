# 18 · FreeRTOS Sensor Monitoring System

[Series](../../README.md) / Advanced · Scheduling and reliability  
[Source](main.c) · [Board setup](../../docs/bench.md)

Use a producer queue, a binary alarm semaphore and a mutex around the serial console.

## Wiring and data flow

```text
10k linear pot: 3V3 --- wiper to PA0 --- GND
PA5 --> onboard LD2
USART2 PA2/PA3 <--> ST-LINK USB <--> PC
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 18 --host` for logic tests and `python build.py 18` for the tests and Cortex-M4 build. Program `build/18-freertos-sensor-monitoring-system/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Cross 3000 counts. Look for ALARM lines interleaved with complete ADC records. The LED pulses on each high reading. Binary signals can coalesce during a slow consumer.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
