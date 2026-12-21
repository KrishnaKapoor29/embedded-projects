# 30 · Complete Industrial Control and Data Acquisition Unit

[Series](../../README.md) / Capstones · System design  
[Source](main.c) · [Board setup](../../docs/bench.md)

Integrate dual-channel DMA, filtering, latched trips and CSV telemetry. Follow the [lifecycle plan](LIFECYCLE.md).

## Wiring and data flow

```text
10k linear pot: 3V3 --- wiper to PA0 --- GND
Second 10k pot wiper --> PA1, same rails
USART2 PA2/PA3 <--> ST-LINK USB <--> PC
PA6 --> oscilloscope only (16 kHz demand output)
LD2 --> latched fault
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 30 --host` for logic tests and `python build.py 30` for the tests and Cortex-M4 build. Program `build/30-complete-industrial-control-and-data-acquisition-unit/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Set PA1 low, reset and send A. Increase PA0 to raise duty. Raise PA1 through 3500 counts and confirm zero demand on the next scan. Clear with R below 3000 and arm separately. Keep isolated from machinery.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
