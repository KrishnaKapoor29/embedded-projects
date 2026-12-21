# 15 · Digital Data Logger

[Series](../../README.md) / Intermediate · Buses and storage  
[Source](main.c) · [Board setup](../../docs/bench.md)

Append 12-bit ADC readings to 128 two-byte SPI EEPROM slots. Recover the next free slot by scanning on startup.

## Wiring and data flow

```text
PA5 SCK, PA6 MISO, PA7 MOSI, PB6 CS --> SPI memory
VCC, HOLD and WP --> 3V3; GND --> GND; 100 nF across VCC/GND
25LC256 dedicated erased EEPROM
10k linear pot: 3V3 --- wiper to PA0 --- GND
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 15 --host` for logic tests and `python build.py 15` for the tests and Cortex-M4 build. Program `build/15-digital-data-logger/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Send L to log one sample. Reset and compare the dump. An erased slot is FFFF. The logger stops at capacity and has no torn-write recovery.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
