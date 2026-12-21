# 06 · Digital Thermometer

[Series](../../README.md) / Foundations · Sensors and interfaces  
[Source](main.c) · [Board setup](../../docs/bench.md)

Convert a TMP36 analog reading to tenths of a degree Celsius. A 500 mV offset represents zero degrees.

## Wiring and data flow

```text
TMP36 +Vs --> 3V3, GND --> GND, Vout --> PA0
100 nF across supply pins
USART2 PA2/PA3 <--> ST-LINK USB <--> PC
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 06 --host` for logic tests and `python build.py 06` for the tests and Cortex-M4 build. Program `build/06-digital-thermometer/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

At 750 mV expect about 250 tenths (25 °C). Compare with a reference thermometer and substitute measured VDDA for 3300 mV if necessary.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
