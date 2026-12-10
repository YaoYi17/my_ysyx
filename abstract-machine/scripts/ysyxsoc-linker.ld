ENTRY(_start)

MEMORY {
    flash : ORIGIN = 0x30000000, LENGTH = 16M
    sram  : ORIGIN = 0x0f000000, LENGTH = 8K
    psram : ORIGIN = 0x80000000, LENGTH = 4M
}

SECTIONS {
  . = ORIGIN(flash);
  .boot : {
    *(entry)
    *(.text.boot)
    . = ALIGN(4);
  } > flash

  . = ORIGIN(sram);
  .text : {
    . = ALIGN(4);
    _text = .;
    *(.text*)
    . = ALIGN(4);
    etext = .;
    _etext = .;
  } > sram AT> flash
  _text_lma = LOADADDR(.text);

  .rodata : {
    . = ALIGN(4);
    _rodata = .;
    *(.rodata*)
    *(.srodata*)
    . = ALIGN(4);
    _erodata = .;
  } > sram AT> flash
  _rodata_lma = LOADADDR(.rodata);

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
  _stack_top     = ALIGN(0x10);
  _stack_pointer = ORIGIN(sram) + LENGTH(sram);

  _heap_start = ORIGIN(psram);
  _heap_end   = ORIGIN(psram) + LENGTH(psram);
}
