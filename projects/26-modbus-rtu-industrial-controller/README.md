# 26 · Modbus RTU Industrial Controller

[Series](../../README.md) / Applied · Control and integration  
[Source](main.c) · [Board setup](../../docs/bench.md)

Implement a single-register Modbus RTU subset. Slave 1 supports FC03 reading holding register 0 and FC06 writing LED state 0 or 1. CRC failures are ignored.

## Wiring and data flow

```text
PC10 USART3_TX --> MAX3485 DI; PC11 USART3_RX <-- RO
PB4 --> DE and /RE tied; 10k pull-down; VCC 3V3
A/B <--> USB RS485 adapter, common ground, terminate at both ends
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 26 --host` for logic tests and `python build.py 26` for the tests and Cortex-M4 build. Program `build/26-modbus-rtu-industrial-controller/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Set 9600 baud 8N2. Write 1 to register offset 0 and check LD2, then read one register at offset 0. Leave at least 5 ms silence between requests. Only eight-byte requests are supported. Unsupported functions return exception 01 for eight-byte frames. No broadcast writes.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
