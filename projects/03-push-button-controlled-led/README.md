# 03 · Push Button Controlled LED

[Series](../../README.md) / Beginner · GPIO and timing  
[Source](main.c) · [Board setup](../../docs/bench.md)

Sample the active-low input every 5 ms. Require four identical samples before changing the output.

## Wiring and data flow

```text
PC13 <-- onboard B1 (active low)
PA5 --> onboard LD2
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 03 --host` for logic tests and `python build.py 03` for the tests and Cortex-M4 build. Program `build/03-push-button-controlled-led/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Hold B1 for one second, then release it. LD2 should follow the stable state. The test injects a short bounce before a sustained press.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
