# Single-slot bench update

1. Back up your board. Use only a dedicated NUCLEO-F446RE with stable 3.3 V and no valuable application. Program the loader at 0x08000000. The updater erases the entire sector from 0x08020000 through 0x0803FFFF. It cannot restore an earlier image.
2. From the root run `python projects/20-bootloader-and-firmware-updater/update.py`. Without arguments this only builds the relocated project 01 payload. Never send an ordinary base-address binary.
3. Install pyserial. Close the terminal and run the same command with `--erase-test-sector-5-on-port COM5` using your test port. Hold B1, press reset and release B1 after READY. Wait for RESET before cycling power.
4. Expect the blink demo on reset. After an interrupted transfer, hold B1 at reset and retry. FAIL indicates a flash operation failed. REJECT means invalid vectors or CRC. A stalled UART requires reset.

The little-endian header is FKK1, byte count (u32), CRC-16/MODBUS (u16), followed by the image. At slot + 32768 the loader stores length then CRC in two words. It writes length last. Payload startup must reinitialize the peripherals it uses. Use only trusted local test images.
