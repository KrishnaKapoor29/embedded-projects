# 25 · Motor Control and Protection System

[Series](../../README.md) / Applied · Control and integration  
[Source](main.c) · [Board setup](../../docs/bench.md)

Use a tachometer voltage as speed feedback and latch a fault on sustained stall or an excessive current-sense input. Demonstration only.

## Wiring and data flow

```text
PA0 <-- conditioned tachometer 0–3.3 V; PA1 <-- current monitor 0–3.3 V
PA6 TIM3_CH1 --> 10k pulldown and DRV8833 AIN1; AIN2 --> GND
nSLEEP --> 3V3; AOUT1/2 --> small unloaded motor
VM --> separate current-limited motor supply per module rating; common GND
B1 --> arm; USB X --> stop
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 25 --host` for logic tests and `python build.py 25` for the tests and Cortex-M4 build. Program `build/25-motor-control-and-protection-system/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Start with the motor disconnected and use two pots as simulated inputs. Hold PA0 near 2000, PA1 near zero and press B1. PA1 ≥ 3000 or 25 consecutive low-feedback cycles must latch PA6 off until reset. The software limit is not a hardware interlock. Use a separate current limiter and physical cutoff.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
