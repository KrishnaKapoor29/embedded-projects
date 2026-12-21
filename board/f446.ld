MEMORY {
  FLASH (rx) : ORIGIN = 0x08000000, LENGTH = 512K
  RAM (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}
_stack = ORIGIN(RAM) + LENGTH(RAM);
SECTIONS {
  .text : { KEEP(*(.vectors)) *(.text*) *(.rodata*) } > FLASH
  .data : { . = ALIGN(4); _data = .; *(.data*) . = ALIGN(4); _edata = .; } > RAM AT> FLASH
  _load = LOADADDR(.data);
  .bss (NOLOAD) : { . = ALIGN(4); _bss = .; *(.bss*) *(COMMON) . = ALIGN(4); _end = .; } > RAM
}
