# 14 · Multi-Channel ADC Monitoring

[Series](../../README.md) / Intermediate · Buses and storage  
[Source](main.c) · [Board setup](../../docs/bench.md)

DMA moves each two-channel scan into RAM. Apply a first-order low-pass filter independently to each channel.

## Wiring and data flow

```text
10k linear pot: 3V3 --- wiper to PA0 --- GND
Second 10k pot wiper --> PA1, same rails
USART2 PA2/PA3 <--> ST-LINK USB <--> PC
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 14 --host` for logic tests and `python build.py 14` for the tests and Cortex-M4 build. Program `build/14-multi-channel-adc-monitoring/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Sweep one pot while keeping the other fixed. Expect separate A and B readings with a gradually settling response. Inspect DMA2 stream 0 if scans time out.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
