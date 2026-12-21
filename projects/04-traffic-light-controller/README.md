# 04 · Traffic Light Controller

[Series](../../README.md) / Beginner · GPIO and timing  
[Source](main.c) · [Board setup](../../docs/bench.md)

Use a three-state cyclic schedule. Assign exactly one active output per phase. Tabletop demonstration only.

## Wiring and data flow

```text
PB4 red, PB5 green, PB6 amber --> separate 1k resistors --> GND
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 04 --host` for logic tests and `python build.py 04` for the tests and Cortex-M4 build. Program `build/04-traffic-light-controller/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Observe 5 s red, 4 s green and 1 s amber. Verify the wrap to red at second 10.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
