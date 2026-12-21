# 23 · Industrial Data Acquisition System

[Series](../../README.md) / Applied · Control and integration  
[Source](main.c) · [Board setup](../../docs/bench.md)

Capture two analog channels with DMA. Average 16 scans and report minimum, mean and maximum in ADC counts.

## Wiring and data flow

```text
10k linear pot: 3V3 --- wiper to PA0 --- GND
Second 10k pot wiper --> PA1, same rails
USART2 PA2/PA3 <--> ST-LINK USB <--> PC
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 23 --host` for logic tests and `python build.py 23` for the tests and Cortex-M4 build. Program `build/23-industrial-data-acquisition-system/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Hold PA0 steady and sweep PA1. Expect a narrow span on channel 0 and a wider span on channel 1. Each window includes 16 scans spaced about 10 ms apart. Use signal conditioning before connecting real sensors.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
