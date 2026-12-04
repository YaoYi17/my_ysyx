ENTRY(_start)

MEMORY {
    mrom : ORIGIN = 0X20000000, LENGTH = 4K
    sram : ORIGIN = 0X0f000000, LENGTH = 8K
}

SECTIONS {
  . = ORIGIN(mrom);

  .text : {
    *(entry)
    *(.text*)
  } > mrom
  etext = .;
  _etext = .;

  .rodata : {
    *(.rodata*)
    *(.srodata*)
    . = ALIGN(4);
  } > mrom

  . = ORIGIN(sram);
  .data : {
    . = ALIGN(4);
    _data = .;
    *(.data*)
    *(.sdata*)
    . = ALIGN(4);
    _edata = .;
  } > sram AT> mrom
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
  _heap_end   = ORIGIN(sram) + 0x1000;
  _stack_top  = _heap_end;
  _stack_pointer = ORIGIN(sram) + LENGTH(sram);
}
