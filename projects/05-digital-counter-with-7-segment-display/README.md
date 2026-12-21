# 05 · Digital Counter with 7-Segment Display

[Series](../../README.md) / Beginner · GPIO and timing  
[Source](main.c) · [Board setup](../../docs/bench.md)

Multiplex two common-cathode digits using SysTick. Blank both cathodes while updating the segment bus.

## Wiring and data flow

```text
PC0..PC6 --> 1k per segment --> a..g shared between digits
PB4,PB5 --> 4.7k each --> NPN bases
collectors --> tens, units cathodes; emitters --> GND
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 05 --host` for logic tests and `python build.py 05` for the tests and Cortex-M4 build. Program `build/05-digital-counter-with-7-segment-display/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Verify 00 through 99 and rollover. Each digit is enabled for 2 ms per 4 ms refresh. Check transistor orientation if both digits stay dark.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
