# 01 · LED Blinking System

[Series](../../README.md) / Beginner · GPIO and timing  
[Source](main.c) · [Board setup](../../docs/bench.md)

Configure a push-pull output. One 500 ms half-period gives a 1 Hz square wave.

## Wiring and data flow

```text
PA5 --> onboard LD2
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 01 --host` for logic tests and `python build.py 01` for the tests and Cortex-M4 build. Program `build/01-led-blinking-system/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Time ten rising edges. Nine intervals should span approximately nine seconds. Change the delay to 250 ms and predict the new frequency.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
