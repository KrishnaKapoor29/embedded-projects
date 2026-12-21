![Embedded Projects · STM32F446RE](docs/cover.svg)

[![Firmware and tests](https://github.com/KrishnaKapoor29/embedded-projects/actions/workflows/build.yml/badge.svg)](https://github.com/KrishnaKapoor29/embedded-projects/actions/workflows/build.yml) · [Bench guide](docs/bench.md) · [Portfolio](https://krishnakapoor29.github.io/) · [GitHub profile](https://github.com/KrishnaKapoor29)

# Embedded Projects · Beginner to advanced

Thirty independent C projects for one NUCLEO-F446RE. Start by toggling an LED, learn to read sensors and move data between devices, then combine those skills in an industrial acquisition prototype.

**New to STM32?** Start with [01](projects/01-led-blinking-system/). **Reviewing the engineering?** Try [the binary protocol](projects/22-embedded-communication-protocol/), [the FreeRTOS monitor](projects/18-freertos-sensor-monitoring-system/) or [the final acceptance plan](projects/30-complete-industrial-control-and-data-acquisition-unit/LIFECYCLE.md).

## Run the first project

```sh
git clone --recurse-submodules https://github.com/KrishnaKapoor29/embedded-projects.git
cd embedded-projects
python build.py 01 --host
python build.py 01
```

Use Python 3.10+, GCC for host assertions and GNU Arm Embedded for firmware. Run `python build.py` to test and compile every folder. [Setup, wiring conventions and troubleshooting](docs/bench.md) cover the toolchain and hardware.

**Validation** · All 30 examples have host logic tests and Cortex-M4 builds. Board measurements are pending. The PID plant and ECU events are simulations. Motor and industrial exercises are low-voltage bench demonstrations only. Projects 13, 15 and 20 can modify test memory. Read their write conditions first.

## Beginner · GPIO and timing

| No. | Project | What you build |
|:---:|---|---|
| 01 | [LED Blinking System](projects/01-led-blinking-system/) | Configure a push-pull output |
| 02 | [LED Pattern Generator](projects/02-led-pattern-generator/) | Shift a single set bit across four outputs |
| 03 | [Push Button Controlled LED](projects/03-push-button-controlled-led/) | Sample the active-low input every 5 ms |
| 04 | [Traffic Light Controller](projects/04-traffic-light-controller/) | Use a three-state cyclic schedule |
| 05 | [Digital Counter with 7-Segment Display](projects/05-digital-counter-with-7-segment-display/) | Multiplex two common-cathode digits using SysTick |

## Foundations · Sensors and interfaces

| No. | Project | What you build |
|:---:|---|---|
| 06 | [Digital Thermometer](projects/06-digital-thermometer/) | Convert a TMP36 analog reading to tenths of a degree Celsius |
| 07 | [LCD Display Interface](projects/07-lcd-display-interface/) | Drive a 3.3 V HD44780-compatible 16×2 character module in four-bit mode |
| 08 | [Digital Voltmeter](projects/08-digital-voltmeter/) | Reconstruct input voltage using a 2:1 resistor divider and rounded integer arithmetic |
| 09 | [Keypad Password Security System](projects/09-keypad-password-security-system/) | Scan a 4×4 matrix with one open-drain row low at a time |
| 10 | [PWM-Based DC Motor Speed Controller](projects/10-pwm-based-dc-motor-speed-controller/) | Map a 12-bit potentiometer reading to 16 kHz TIM3 PWM with a low-end dead band |

## Intermediate · Buses and storage

| No. | Project | What you build |
|:---:|---|---|
| 11 | [UART-Based PC Communication](projects/11-uart-based-pc-communication/) | Parse bounded newline-delimited commands over the ST-LINK virtual serial port |
| 12 | [I2C Sensor Data Acquisition](projects/12-i2c-sensor-data-acquisition/) | Trigger continuous high-resolution measurement on a BH1750 and read two bytes using the F4 two-byte receive sequence |
| 13 | [SPI Flash Memory Interface](projects/13-spi-flash-memory-interface/) | Read JEDEC ID and program a four-byte test signature only into an erased first word |
| 14 | [Multi-Channel ADC Monitoring](projects/14-multi-channel-adc-monitoring/) | DMA moves each two-channel scan into RAM |
| 15 | [Digital Data Logger](projects/15-digital-data-logger/) | Append 12-bit ADC readings to 128 two-byte SPI EEPROM slots |
| 16 | [CAN Bus Communication System](projects/16-can-bus-communication-system/) | Use an exact 11-bit filter and standard two-byte data frames at 500 kbit/s |

## Advanced · Scheduling and reliability

| No. | Project | What you build |
|:---:|---|---|
| 17 | [FreeRTOS Task Management System](projects/17-freertos-task-management-system/) | Run a priority-2 heartbeat task alongside a priority-1 status task |
| 18 | [FreeRTOS Sensor Monitoring System](projects/18-freertos-sensor-monitoring-system/) | Use a producer queue, a binary alarm semaphore and a mutex around the serial console |
| 19 | [Watchdog-Based Fault Recovery System](projects/19-watchdog-based-fault-recovery-system/) | Compare independent and window watchdog reset sources |
| 20 | [Bootloader and Firmware Updater](projects/20-bootloader-and-firmware-updater/) | Stage a UART image in SRAM, validate length, CRC and vectors, then program a single test slot |
| 21 | [Fault Detection and Diagnostic System](projects/21-fault-detection-and-diagnostic-system/) | Debounce out-of-range readings and log changes in a circular RAM buffer |
| 22 | [Embedded Communication Protocol](projects/22-embedded-communication-protocol/) | Decode a binary frame with sync byte A5, payload length 1–16, payload and little-endian CRC-16/MODBUS over length plus payload |

## Applied · Control and integration

| No. | Project | What you build |
|:---:|---|---|
| 23 | [Industrial Data Acquisition System](projects/23-industrial-data-acquisition-system/) | Capture two analog channels with DMA |
| 24 | [PID-Based Temperature Controller](projects/24-pid-based-temperature-controller/) | Run a discrete PID loop against a simulated first-order thermal plant |
| 25 | [Motor Control and Protection System](projects/25-motor-control-and-protection-system/) | Use a tachometer voltage as speed feedback and latch a fault on sustained stall or an excessive current-sense input |
| 26 | [Modbus RTU Industrial Controller](projects/26-modbus-rtu-industrial-controller/) | Implement a single-register Modbus RTU subset |
| 27 | [Embedded HMI and GUI Communication](projects/27-embedded-hmi-and-gui-communication/) | Connect a Tkinter dashboard to the board over USB virtual serial |

## Capstones · System design

| No. | Project | What you build |
|:---:|---|---|
| 28 | [Complete Environmental Monitoring Unit](projects/28-complete-environmental-monitoring-unit/) | FreeRTOS sampling and reporting tasks exchange sensor records through a queue |
| 29 | [Automotive ECU Simulation](projects/29-automotive-ecu-simulation/) | Exercise idle, running and latched-fault states using simulated CAN events |
| 30 | [Complete Industrial Control and Data Acquisition Unit](projects/30-complete-industrial-control-and-data-acquisition-unit/) | Integrate dual-channel DMA, filtering, latched trips and CSV telemetry |

## Structure

- Each folder has a wiring or signal map, expected behavior and a main.c containing algorithm, host assertions and firmware entry point.
- [Board support](board/) provides startup, linking, clocks, GPIO and peripheral drivers. Clone the repository as a whole.
- Projects 17, 18 and 28 use [FreeRTOS Kernel V11.2.0](https://github.com/FreeRTOS/FreeRTOS-Kernel/tree/0adc196d4bd52a2d91102b525b0aafc1e14a2386) via a pinned submodule. Its upstream license applies.
- Projects 20, 27 and 28 include Python companion tools. CI builds images without connecting to devices.

Created for Krishna Kapoor’s embedded engineering portfolio. Feedback and reproducible bench results are welcome via GitHub Issues.
