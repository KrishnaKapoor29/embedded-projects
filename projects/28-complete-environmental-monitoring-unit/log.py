import csv
import sys
from datetime import datetime, timezone
import serial

with serial.Serial(sys.argv[1], 115200, timeout=2) as device, open(
        "environment.csv", "a", newline="", encoding="utf-8") as f:
    writer = csv.writer(f)
    if not f.tell():
        writer.writerow(["utc", "deci_c", "light_raw", "flags"])
    while True:
        raw = device.readline()
        if not raw.endswith(b"\n"):
            continue
        try:
            temp, light, flags = map(int, raw.split(b","))
        except ValueError:
            continue
        writer.writerow([datetime.now(timezone.utc).isoformat(), temp, light, flags])
        f.flush()
        print(temp, light, flags)
