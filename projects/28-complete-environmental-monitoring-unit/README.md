# 28 · Complete Environmental Monitoring Unit

[Series](../../README.md) / Capstones · System design  
[Source](main.c) · [Board setup](../../docs/bench.md)

FreeRTOS sampling and reporting tasks exchange sensor records through a queue. A PC logger adds UTC timestamps.

## Wiring and data flow

```text
TMP36 at 3V3 with 100 nF bypass --> PA0
3V3 --> photoresistor --> PA1 --> 10k --> GND
USART2 PA2/PA3 <--> ST-LINK USB <--> PC
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 28 --host` for logic tests and `python build.py 28` for the tests and Cortex-M4 build. Program `build/28-complete-environmental-monitoring-unit/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Install pyserial and run `python projects/28-complete-environmental-monitoring-unit/log.py COM5` on your port. Check environment.csv. Shading the sensor sets bit 1. Bit 0 indicates ≥30 °C and bit 2 an ADC timeout. Light is uncalibrated. LD2 indicates any alarm.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
