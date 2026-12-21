# 21 · Fault Detection and Diagnostic System

[Series](../../README.md) / Advanced · Scheduling and reliability  
[Source](main.c) · [Board setup](../../docs/bench.md)

Debounce out-of-range readings and log changes in a circular RAM buffer.

## Wiring and data flow

```text
10k linear pot: 3V3 --- wiper to PA0 --- GND
USART2 PA2/PA3 <--> ST-LINK USB <--> PC
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 21 --host` for logic tests and `python build.py 21` for the tests and Cortex-M4 build. Program `build/21-fault-detection-and-diagnostic-system/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Hold the pot near either rail for three readings. Return to the middle. Send D to dump the last eight transitions as sample number and status. Reset clears history.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
