ENTRY(_start)
OUTPUT_FORMAT("elf32-i386")
OUTPUT_ARCH(i386)

SECTIONS {
  . = 1M;

  .text ALIGN(16) : {
    KEEP(*(.multiboot))
    *(.text .text.*)
    *(.rodata .rodata.*)
  }

  .data ALIGN(16) : {
    *(.data .data.*)
  }

  .bss ALIGN(16) : {
    __bss_start = .;
    *(.bss .bss.*)
    *(COMMON)
    . = ALIGN(16);
    __bss_end = .;
  }

  /DISCARD/ : { *(.eh_frame*) *(.comment) *(.note*) }
}
