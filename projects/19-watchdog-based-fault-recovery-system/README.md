# 19 · Watchdog-Based Fault Recovery System

[Series](../../README.md) / Advanced · Scheduling and reliability  
[Source](main.c) · [Board setup](../../docs/bench.md)

Compare independent and window watchdog reset sources. Use reset flags to identify the previous fault.

## Wiring and data flow

```text
USART2 PA2/PA3 <--> ST-LINK USB <--> PC
B1 --> PC13 fault injection
```

Use a NUCLEO-F446RE with ST-LINK USB. All GPIO signals are 3.3 V. Connect common ground. Check [pin conventions](../../docs/bench.md) before powering up.

## Reproduce

From the repository root run `python build.py 19 --host` for logic tests and `python build.py 19` for the tests and Cortex-M4 build. Program `build/19-watchdog-based-fault-recovery-system/app.elf` on a dedicated board. Open the virtual COM port at 115200 8N1 where serial output is used.

## Acceptance check

Tap B1 to stop refreshing. Expect an IWDG reboot after roughly two seconds. For WWDG set WINDOW to 1 and rebuild. Refresh at 40 ms inside the nominal 32–65 ms window. Release the button before reboot.

**Scope** · The host branch in main.c checks logic only. Physical acceptance is pending. Record your board revision, commit, stimulus and measured output in the [bench log](../../docs/bench.md).
