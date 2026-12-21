# 11 · UART-Based PC Communication

[Series](../../README.md) / Intermediate · Buses and storage  
[Source](main.c) · [Board setup](../../docs/bench.md)

Parse bounded newline-delimited commands over the ST-LINK virtual serial port. Ignore carriage returns.

## Wiring and data flow

```text
USART2 PA2/PA3 <--> ST-LINK USB <--> PC
PA5 --> onboard LD2
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 11 --host` for logic tests and `python build.py 11` for the tests and Cortex-M4 build. Program `build/11-uart-based-pc-communication/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Send ON, OFF and an unknown line. Expect ACK, ACK and ERR. Long lines must be rejected even when their first bytes match.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
