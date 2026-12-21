# 22 · Embedded Communication Protocol

[Series](../../README.md) / Advanced · Scheduling and reliability  
[Source](main.c) · [Board setup](../../docs/bench.md)

Decode a binary frame with sync byte A5, payload length 1–16, payload and little-endian CRC-16/MODBUS over length plus payload.

## Wiring and data flow

```text
USART2 PA2/PA3 <--> ST-LINK USB <--> PC
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 22 --host` for logic tests and `python build.py 22` for the tests and Cortex-M4 build. Program `build/22-embedded-communication-protocol/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Send A5 01 00 00 20 in hex. Expect the identical frame back. Flip a CRC bit and expect silence. A truncated frame consumes subsequent bytes until its declared end or reset.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
