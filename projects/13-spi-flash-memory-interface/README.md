# 13 · SPI Flash Memory Interface

[Series](../../README.md) / Intermediate · Buses and storage  
[Source](main.c) · [Board setup](../../docs/bench.md)

Read JEDEC ID and program a four-byte test signature only into an erased first word. No sector erase command is issued.

## Wiring and data flow

```text
PA5 SCK, PA6 MISO, PA7 MOSI, PB6 CS --> SPI memory
VCC, HOLD and WP --> 3V3; GND --> GND; 100 nF across VCC/GND
Use a dedicated blank W25Q32JV, 3.3 V
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 13 --host` for logic tests and `python build.py 13` for the tests and Cortex-M4 build. Program `build/13-spi-flash-memory-interface/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Check ID EF 40 16. Send W once to authorize writing bytes 0–3 on the test chip. Expect PASS, then a refusal on reset. Never attach storage containing useful data.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
