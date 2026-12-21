# 24 · PID-Based Temperature Controller

[Series](../../README.md) / Applied · Control and integration  
[Source](main.c) · [Board setup](../../docs/bench.md)

Run a discrete PID loop against a simulated first-order thermal plant. Clamp the integral and use derivative on measurement. No heater is connected.

## Wiring and data flow

```text
Virtual plant --> PID --> simulated power --> virtual plant
USART2 PA2/PA3 <--> ST-LINK USB <--> PC
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 24 --host` for logic tests and `python build.py 24` for the tests and Cortex-M4 build. Program `build/24-pid-based-temperature-controller/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Watch deci-degrees move from 250 toward 500. Send L to request 350 or H to return to 500. Compare settling with the integral term disabled. Coefficients apply only to this discrete model.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
