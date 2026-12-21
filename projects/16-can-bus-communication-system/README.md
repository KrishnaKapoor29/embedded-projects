# 16 · CAN Bus Communication System

[Series](../../README.md) / Intermediate · Buses and storage  
[Source](main.c) · [Board setup](../../docs/bench.md)

Use an exact 11-bit filter and standard two-byte data frames at 500 kbit/s. Silent internal loopback is the default.

## Wiring and data flow

```text
Default: internal bxCAN --> FIFO0 --> UART
Optional isolated bench: PA12 TX, PA11 RX <--> 3.3 V CAN transceiver
CANH/CANL --> second bench node; 120 ohms at each bus end
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 16 --host` for logic tests and `python build.py 16` for the tests and Cortex-M4 build. Program `build/16-can-bus-communication-system/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Loopback should print only 801 (0x321 payload). The 0x320 test frame should be rejected. For two boards set ROLE to 1 for sender and 2 for receiver, build separately and keep both powered. Never connect a vehicle.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
