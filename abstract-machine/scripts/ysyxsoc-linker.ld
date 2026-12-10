ENTRY(_start)

PHDRS {
  boot PT_LOAD;
  ram  PT_LOAD;
}

SECTIONS {
  . = 0x30000000;
  .boot : {
    *(entry)
    *(.text.boot)
    . = ALIGN(8);
  } : boot
  _boot_end_lma = .;

  . = 0x80000000;
  .text : AT(_boot_end_lma) {
    . = ALIGN(8);
    _text = .;
    *(.text*)
    . = ALIGN(8);
    etext = .;
    _etext = .;
  } : ram
  _text_lma = LOADADDR(.text);

  .rodata : {
    . = ALIGN(8);
    _rodata = .;
    *(.rodata*)
    *(.srodata*)
    . = ALIGN(8);
    _erodata = .;
  } : ram
  _rodata_lma = LOADADDR(.rodata);

  .data : {
    . = ALIGN(8);
    _data = .;
    *(.data*)
    *(.sdata*)
    *(.init_array*)
    . = ALIGN(8);
  } : ram
  _data_lma = LOADADDR(.data);

  .data_end : {
    LONG(0)
    . = ALIGN(8);
    _edata = .;
  } : ram

  .bss (NOLOAD) : {
    . = ALIGN(8);
    _bss_start = .;
    *(.bss*)
    *(.sbss*)
    *(.scommon)
    . = ALIGN(8);
  } : ram

  .bss_end_sec (NOLOAD) : {
    . = . + 8;
    . = ALIGN(8);
    _bss_end = .;
  } : ram

  _end = .;
  _heap_start = ALIGN(0x10);
  _heap_end   = 0x80000000 + 0x400000;

  _stack_top     = 0x0f000000;
  _stack_pointer = 0x0f000000 + 0x2000;
}