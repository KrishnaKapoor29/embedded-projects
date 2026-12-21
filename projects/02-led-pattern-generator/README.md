# 02 · LED Pattern Generator

[Series](../../README.md) / Beginner · GPIO and timing  
[Source](main.c) · [Board setup](../../docs/bench.md)

Shift a single set bit across four outputs. Reflect the index instead of duplicating the endpoints.

## Wiring and data flow

```text
PB4..PB7 --> individual 1k resistors --> LEDs --> GND
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 02 --host` for logic tests and `python build.py 02` for the tests and Cortex-M4 build. Program `build/02-led-pattern-generator/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Starting at PB4 expect masks 1, 2, 4, 8, 4, 2 every 150 ms. If two LEDs light, inspect the resistor connections.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
