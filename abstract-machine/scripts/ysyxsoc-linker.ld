ENTRY(_start)

PHDRS {
  fsbl PT_LOAD;
  ssbl PT_LOAD;
  ram  PT_LOAD;
}

SECTIONS {
  . = 0x30000000;
  .fsbl : {
    *(entry)
    *(.text.fsbl)
    . = ALIGN(8);
  } : fsbl
  _fsbl_end_lma = .;

  /* 2. SSBL：VMA = SRAM (0x0f000000)，LMA 紧跟 FSBL 存在 Flash */
  . = 0x0f000000;
  .ssbl : AT(_fsbl_end_lma) {
    . = ALIGN(8);
    _ssbl = .;
    *(.text.ssbl)
    . = ALIGN(8);
    _essbl = .;
  } : ssbl
  _ssbl_lma     = LOADADDR(.ssbl);
  _ssbl_end_lma = LOADADDR(.ssbl) + SIZEOF(.ssbl);

  _stack_top     = ALIGN(0x10);
  _stack_pointer = 0x0f000000 + 0x2000;

  /*. = 0xa0000000; */
  .text : AT(_ssbl_end_lma) {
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
    LONG(0);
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
  _heap_end   = 0xa0000000 + 0x8000000;  /* 128MB */

}

ASSERT(_essbl <= 0x0f000000 + 0x1000, "SSBL too large for SRAM!")
ASSERT(_end   <= 0xa0000000 + 0x8000000, "SDRAM overflowed 128MB!")
