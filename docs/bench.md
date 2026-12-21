# Bench guide

## Tools

Use Git, Python 3.10+, native GCC and GNU Arm Embedded with newlib. On Ubuntu install `git python3 gcc gcc-arm-none-eabi libnewlib-arm-none-eabi`. On Windows put MinGW GCC and the STM32CubeIDE GNU tools bin directory on PATH. Use `python3` instead of `python` where needed.

If FreeRTOS/include is missing run `git submodule update --init --depth 1`. Only 17, 18 and 28 require it. For serial companion tools install `python -m pip install pyserial==3.5`. The GUI also needs Tkinter. Project 27 can run without a port.

1. Run `python build.py 04 --host` for a quick state-machine check. The HOST branch uses native assertions. A failure stops the build. No registers are accessed.
2. Run `python build.py 04` to also produce app.elf and app.bin in build/04-traffic-light-controller. The script checks the stack pointer, Thumb bit and reset address. CI stores the resulting images as f446-images.
3. Back up any existing firmware. With power removed, wire only the selected experiment. Check orientation against your board revision and component datasheet.
4. Connect ST-LINK USB. Select ST-LINK in STM32CubeProgrammer, connect, open the project ELF and program with verification. Reset the board. Normal binaries start at 0x08000000. Project 20 has a separate slot and its own procedure.
5. Open the ST-LINK virtual COM port at 115200 baud, 8 data bits, no parity, one stop bit, no flow control. Reset to see startup messages. Close the terminal before using a Python script on that port.

## Pin conventions

| Label | Nucleo connection | Notes |
|---|---|---|
| PA5 | D13 / LD2 | Shared with SPI1 SCK |
| PC13 | B1 user button | Low when pressed |
| PA0, PA1 | A0, A1 | Analog inputs, 12 bits, 0 to VDDA |
| PA2, PA3 | USART2 TX, RX | Default ST-LINK virtual COM routing |
| PA6, PA7 | D12, D11 | PWM or SPI MISO, SPI MOSI |
| PB8, PB9 | D15, D14 | I2C SCL, SDA |
| Other port names | ST Morpho headers | Locate by MCU pin label, not header number |

The reset clock is 16 MHz HSI. GPIO uses BSRR set/reset writes. Bare-metal delays poll SysTick and include CPU overhead. FreeRTOS takes control of SysTick at scheduler start. Do not call delay_ms from a running task. Polling and blocking serial calls are intentional teaching simplifications.

Use 3.3 V logic, common ground and current-limiting resistors. Do not drive motors directly from GPIO. Begin motor exercises with a scope and no load. Keep examples isolated from vehicles, mains, industrial equipment and safety functions. Use expendable memory only.

## Troubleshooting

- No serial data: check the selected COM port, terminal ownership, reset and whether the project emits UART output.
- Stalled bus: inspect clock, ground, pull-ups, address straps and wiring with power off before retrying.
- Incorrect ADC scale: measure VDDA and compare at two known voltages. A floating input is not a reference.
- Watchdog reset loop: release B1 and connect under reset with ST-LINK.
- A green build indicates logic checks and compilation only. Record actual traces separately.

## Bench log template

| Project / commit | Board revision | Stimulus | Expected | Measured | Evidence | Verdict |
|---|---|---|---|---|---|---|
| — | — | — | — | — | — | Pending |

## References

[STM32F446 reference manual](https://www.st.com/resource/en/reference_manual/dm00135183-stm32f446xx-advanced-arm-based-32-bit-mcus-stmicroelectronics.pdf) · [NUCLEO-F446RE board](https://www.st.com/en/evaluation-tools/nucleo-f446re.html) · [FreeRTOS Kernel](https://github.com/FreeRTOS/FreeRTOS-Kernel)
