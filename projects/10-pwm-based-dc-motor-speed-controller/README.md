# 10 · PWM-Based DC Motor Speed Controller

[Series](../../README.md) / Foundations · Sensors and interfaces  
[Source](main.c) · [Board setup](../../docs/bench.md)

Map a 12-bit potentiometer reading to 16 kHz TIM3 PWM with a low-end dead band. This is open-loop duty control.

## Wiring and data flow

```text
10k linear pot: 3V3 --- wiper to PA0 --- GND
PA6 TIM3_CH1 --> 10k pulldown and DRV8833 AIN1; AIN2 --> GND
nSLEEP --> 3V3; AOUT1/2 --> small unloaded motor
VM --> separate current-limited motor supply per module rating; common GND
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 10 --host` for logic tests and `python build.py 10` for the tests and Cortex-M4 build. Program `build/10-pwm-based-dc-motor-speed-controller/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

First disconnect the motor and scope PA6. Verify zero duty at minimum and about 50% midway. Connect an unloaded motor only after verifying polarity, current limit and a physical power cutoff.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
