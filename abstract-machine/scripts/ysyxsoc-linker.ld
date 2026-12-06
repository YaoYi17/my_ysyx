ENTRY(_start)

MEMORY {
    flash : ORIGIN = 0x30000000, LENGTH = 16M
    sram  : ORIGIN = 0x0f000000, LENGTH = 8K
}

SECTIONS {
  . = ORIGIN(flash);

  .text : {
    *(entry)
    *(.text*)
  } > flash
  etext = .;
  _etext = .;

  .rodata : {
    *(.rodata*)
    *(.srodata*)
    . = ALIGN(4);
  } > flash

  . = ORIGIN(sram);
  .data : {
    . = ALIGN(4);
    _data = .;
    *(.data*)
    *(.sdata*)
    . = ALIGN(4);
    _edata = .;
  } > sram AT> flash
  _data_lma = LOADADDR(.data);

  .bss (NOLOAD) : {
    . = ALIGN(4);
    _bss_start = .;
    *(.bss*)
    *(.sbss*)
    *(.scommon)
    . = ALIGN(4);
    _bss_end = .;
  } > sram

  _end = .;
  _heap_start = ALIGN(0x10);
  _heap_end   = ORIGIN(sram) + 0x1800;
  _stack_top  = _heap_end;
  _stack_pointer = ORIGIN(sram) + LENGTH(sram);
}