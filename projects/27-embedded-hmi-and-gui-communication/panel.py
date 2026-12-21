import sys
import tkinter as tk
from tkinter import ttk

port = None
if len(sys.argv) > 1:
    import serial
    port = serial.Serial(sys.argv[1], 115200, timeout=0)
root = tk.Tk()
root.title("STM32 monitor" if port else "STM32 monitor | simulation")
status = ttk.Label(root, text="Waiting for data")
status.pack(pady=12)
bar = ttk.Progressbar(root, maximum=4095, length=330)
bar.pack(padx=20)
pending = bytearray()
sample = led = 0


def send(value):
    global led
    if port:
        port.write(str(value).encode())
    else:
        led = value


def refresh():
    global sample, led
    if port:
        pending.extend(port.read(512))
        while b"\n" in pending:
            end = pending.index(10)
            try:
                sample, led = map(int, pending[:end].split(b","))
            except ValueError:
                pass
            del pending[:end+1]
        if len(pending) > 128:
            pending.clear()
    else:
        sample = (sample + 32) % 4096
    bar["value"] = sample
    status["text"] = f"ADC {sample} / 4095    LED {led}"
    root.after(50, refresh)


for value in (0, 1):
    ttk.Button(root, text=["LED off", "LED on"][value],
               command=lambda v=value: send(v)).pack(side="left", padx=24, pady=15)
refresh()
root.mainloop()
if port:
    port.close()
