"""Run component tests and generate one or all target images."""
import argparse
import os
import struct
from pathlib import Path
from subprocess import run

ROOT = Path(__file__).resolve().parent
os.chdir(ROOT)
F = Path("FreeRTOS")
PORT = F / "portable/GCC/ARM_CM4F"


def build(project, host_only):
    src = project / "main.c"
    out = Path("build") / project.name
    out.mkdir(parents=True, exist_ok=True)
    exe = out / ("test.exe" if os.name == "nt" else "test")
    common = ["-std=gnu11", "-Iboard", "-Wall", "-Wextra", "-Werror"]
    run(["gcc", *common, "-DHOST", src, "-o", exe], check=True)
    run([exe.resolve()], check=True)
    if host_only:
        return
    flags = ["-mthumb", "-mcpu=cortex-m4", "-Os", "-ffreestanding",
             "-ffunction-sections", "-fdata-sections", "-nostartfiles",
             "-Wl,--gc-sections", "-Tboard/f446.ld"]
    sources = ["board/start.c", src]
    if project.name[:2] in ["17", "18", "28"]:
        flags += ["-DRTOS", "-mfpu=fpv4-sp-d16", "-mfloat-abi=softfp",
                  "-IFreeRTOS/include", "-I" + str(PORT)]
        sources += [F / name for name in ["tasks.c", "queue.c", "list.c",
                                         "portable/MemMang/heap_4.c"]]
        sources.append(PORT / "port.c")
    elf, binary = out / "app.elf", out / "app.bin"
    run(["arm-none-eabi-gcc", *common, *flags, *sources, "-o", elf], check=True)
    run(["arm-none-eabi-objcopy", "-O", "binary", elf, binary], check=True)
    image = binary.read_bytes()
    sp, pc = struct.unpack_from("<II", image)
    assert sp == 0x20020000 and pc & 1 and 0x08000000 <= pc < 0x08000000 + len(image)
    print(project.name, len(image), "bytes", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("number", nargs="?", type=int, choices=range(1, 31))
    parser.add_argument("--host", action="store_true")
    args = parser.parse_args()
    projects = sorted(Path("projects").glob("[0-9][0-9]-*"))
    if args.number:
        projects = [p for p in projects if p.name.startswith(f"{args.number:02}-")]
    if not projects:
        parser.error("project not found")
    for project in projects:
        build(project, args.host)
    print(len(projects), "projects passed")
