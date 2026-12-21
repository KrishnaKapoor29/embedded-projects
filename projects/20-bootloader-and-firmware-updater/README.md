# 20 · Bootloader and Firmware Updater

[Series](../../README.md) / Advanced · Scheduling and reliability  
[Source](main.c) · [Board setup](../../docs/bench.md)

Stage a UART image in SRAM, validate length, CRC and vectors, then program a single test slot. Commit its length last. The bootloader survives a partial update.

## Wiring and data flow

```text
USART2 PA2/PA3 <--> ST-LINK USB <--> PC
B1 held at reset --> update mode
Flash sector 0: loader; sector 5: dedicated test image
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 20 --host` for logic tests and `python build.py 20` for the tests and Cortex-M4 build. Program `build/20-bootloader-and-firmware-updater/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Use a spare F446RE with sector 5 reserved. Read [the update procedure](UPDATE.md) before running the sender. A valid demo image blinks LD2. CRC detects corruption only. This lab has no authentication, rollback or production security guarantees.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
