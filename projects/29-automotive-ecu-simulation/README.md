# 29 · Automotive ECU Simulation

[Series](../../README.md) / Capstones · System design  
[Source](main.c) · [Board setup](../../docs/bench.md)

Exercise idle, running and latched-fault states using simulated CAN events.

## Wiring and data flow

```text
USB keyboard --> bxCAN silent loopback --> simulated ECU --> UART
No vehicle or transceiver connection
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 29 --host` for logic tests and `python build.py 29` for the tests and Cortex-M4 build. Program `build/29-automotive-ecu-simulation/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Send S to start, F to inject a fault, S to verify lockout and R to reset. Expect 1, 2, 2, 0. D prints the diagnostic and X stops normal operation. ID 0x321 carries an ASCII event and a zero byte.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
