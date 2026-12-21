# 09 · Keypad Password Security System

[Series](../../README.md) / Foundations · Sensors and interfaces  
[Source](main.c) · [Board setup](../../docs/bench.md)

Scan a 4×4 matrix with one open-drain row low at a time. Compare four keys and apply a temporary lockout.

## Wiring and data flow

```text
PC0..PC3 --> R1..R4; PC4..PC7 <-- C1..C4 with internal pull-ups
PA5 --> onboard LD2
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 09 --host` for logic tests and `python build.py 09` for the tests and Cortex-M4 build. Program `build/09-keypad-password-security-system/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Press 2580 to light LD2 for two seconds. Three incorrect entries suspend scanning for 10 seconds. Single-key demo only. The fixed PIN and volatile retry count are unsuitable for real access control.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
