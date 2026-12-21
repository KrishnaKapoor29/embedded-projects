# 08 · Digital Voltmeter

[Series](../../README.md) / Foundations · Sensors and interfaces  
[Source](main.c) · [Board setup](../../docs/bench.md)

Reconstruct input voltage using a 2:1 resistor divider and rounded integer arithmetic.

## Wiring and data flow

```text
0–5 V DC bench source --> 10k --> PA0 --> 10k --> GND
USART2 PA2/PA3 <--> ST-LINK USB <--> PC
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 08 --host` for logic tests and `python build.py 08` for the tests and Cortex-M4 build. Program `build/08-digital-voltmeter/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

At 3.0 V input check PA0 is near 1.5 V and serial output near 3000 mV. Measure both resistors before calibrating. Low-voltage isolated bench sources only.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
