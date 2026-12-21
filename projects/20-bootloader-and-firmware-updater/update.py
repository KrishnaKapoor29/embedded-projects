"""Build the project 01 payload at the slot address and optionally send it."""
import argparse
import struct
from pathlib import Path
from subprocess import run

p = argparse.ArgumentParser()
p.add_argument("--erase-test-sector-5-on-port", metavar="PORT")
args = p.parse_args()
build = Path("build")
build.mkdir(exist_ok=True)
ld = Path("board/f446.ld").read_text().replace("0x08000000", "0x08020000").replace("512K", "32K")
(build / "slot.ld").write_text(ld)
run(["arm-none-eabi-gcc", "-Os", "-mcpu=cortex-m4", "-mthumb", "-ffreestanding",
     "-nostdlib", "-Iboard", "-Tbuild/slot.ld", "board/start.c",
     "projects/01-led-blinking-system/main.c", "-o", "build/demo.elf"], check=True)
run(["arm-none-eabi-objcopy", "-O", "binary", "build/demo.elf", "build/demo.bin"], check=True)
data = (build / "demo.bin").read_bytes()
assert 64 <= len(data) <= 32768
crc = 65535
for byte in data:
    crc ^= byte
    for _ in range(8):
        crc = (crc >> 1) ^ (0xa001 if crc & 1 else 0)
print(len(data), hex(crc))
port = args.erase_test_sector_5_on_port
if port:
    import serial
    with serial.Serial(port, 115200, timeout=15) as device:
        print("Hold B1 and reset the dedicated test board now.")
        if device.readline().strip() != b"READY":
            raise SystemExit("No loader handshake")
        device.write(struct.pack("<4sIH", b"FKK1", len(data), crc) + data)
        print(device.readline().decode().strip())
