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

  . = ORIGIN(psram);
  .text : {
    . = ALIGN(4);
    _text = .;
    *(.text*)
    . = ALIGN(4);
    etext = .;
    _etext = .;
  } > psram AT> flash
  _text_lma = LOADADDR(.text);

  .rodata : {
    . = ALIGN(4);
    _rodata = .;
    *(.rodata*)
    *(.srodata*)
    . = ALIGN(4);
    _erodata = .;
  } > psram AT> flash
  _rodata_lma = LOADADDR(.rodata);

  .data : {
    . = ALIGN(4);
    _data = .;
    *(.data*)
    *(.sdata*)
    *(.init_array*)
    . = ALIGN(4);
    _edata = .;
  } > psram AT> flash
  _data_lma = LOADADDR(.data);

  .bss (NOLOAD) : {
    . = ALIGN(4);
    _bss_start = .;
    *(.bss*)
    *(.sbss*)
    *(.scommon)
    . = ALIGN(4);
    _bss_end = .;
  } > psram

  _end = .;
  _heap_start = ALIGN(0x10);
  _heap_end   = ORIGIN(psram) + LENGTH(psram);

  _stack_top     = ORIGIN(sram);
  _stack_pointer = ORIGIN(sram) + LENGTH(sram);
}
