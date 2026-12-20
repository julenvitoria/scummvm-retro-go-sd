/* QEMU mps2-an500 (Cortex-M7): code at 0, data and stack in SSRAM2/3 */
MEMORY { CODE (rx) : ORIGIN = 0x00000000, LENGTH = 4M
         RAM (rwx) : ORIGIN = 0x20000000, LENGTH = 4M }
ENTRY(reset)
SECTIONS {
  .text : { KEEP(*(.vectors)) *(.text*) *(.rodata*)
            . = ALIGN(4); __init_array_start = .; KEEP(*(.init_array*)) __init_array_end = .; } > CODE
  .ARM.exidx : { *(.ARM.exidx*) } > CODE
  .data : { *(.data*) } > RAM
  .bss (NOLOAD) : { __bss_start__ = .; *(.bss*) *(COMMON) . = ALIGN(8); __bss_end__ = .; } > RAM
  end = .;
  __stack = ORIGIN(RAM) + LENGTH(RAM);
}
