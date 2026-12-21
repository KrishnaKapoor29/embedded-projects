# 27 · Embedded HMI and GUI Communication

[Series](../../README.md) / Applied · Control and integration  
[Source](main.c) · [Board setup](../../docs/bench.md)

Connect a Tkinter dashboard to the board over USB virtual serial. The UI updates a live ADC bar and sends single-byte LED commands.

## Wiring and data flow

```text
10k linear pot: 3V3 --- wiper to PA0 --- GND
USART2 PA2/PA3 <--> ST-LINK USB <--> PC
PA5 --> onboard LD2
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 27 --host` for logic tests and `python build.py 27` for the tests and Cortex-M4 build. Program `build/27-embedded-hmi-and-gui-communication/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Install pyserial and Tkinter. Run `python projects/27-embedded-hmi-and-gui-communication/panel.py COM5` with the correct port, or omit the port for demo mode. Move the pot, then toggle LD2 and verify its reported state.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
