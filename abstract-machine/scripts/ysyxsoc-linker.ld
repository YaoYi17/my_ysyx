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
  } > mrom

  .data : {
    *(.data*)
    *(.sdata*)
  } > mrom
  edata = .;
  _data = .;

  .bss : {
	_bss_start = .;
    *(.bss*)
    *(.sbss*)
    *(.scommon)
  } > mrom
  end = .;
  _end = .;

  _heap_start = ORIGIN(sram);
  _heap_end   = ORIGIN(sram) + 0x1000;
  _stack_top  = _heap_end;
  _stack_pointer = ORIGIN(sram) + LENGTH(sram);
}
