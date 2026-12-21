# 07 · LCD Display Interface

[Series](../../README.md) / Foundations · Sensors and interfaces  
[Source](main.c) · [Board setup](../../docs/bench.md)

Drive a 3.3 V HD44780-compatible 16×2 character module in four-bit mode. Send the high nibble first.

## Wiring and data flow

```text
PC0..PC3 --> LCD D4..D7; PB4 --> RS; PB5 --> E
RW and VSS --> GND; VDD --> 3V3; VO --> contrast pot wiper per module
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 07 --host` for logic tests and `python build.py 07` for the tests and Cortex-M4 build. Program `build/07-lcd-display-interface/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Expect STM32 LAB on line one and an incrementing seconds digit on line two. Check contrast and D4–D7 order if only blocks appear. Delays favor clarity over precise timekeeping.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
