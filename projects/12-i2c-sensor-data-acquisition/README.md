# 12 · I2C Sensor Data Acquisition

[Series](../../README.md) / Intermediate · Buses and storage  
[Source](main.c) · [Board setup](../../docs/bench.md)

Trigger continuous high-resolution measurement on a BH1750 and read two bytes using the F4 two-byte receive sequence.

## Wiring and data flow

```text
BH1750 at 0x23: ADDR low, VCC 3V3, GND shared
PB8 --> SCL; PB9 <--> SDA; 4.7k pull-ups to 3V3 if absent
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 12 --host` for logic tests and `python build.py 12` for the tests and Cortex-M4 build. Program `build/12-i2c-sensor-data-acquisition/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Cover the sensor, then expose it to a lamp. Lux should rise. A missing ACK or stalled bus prints an error and stops until reset.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
