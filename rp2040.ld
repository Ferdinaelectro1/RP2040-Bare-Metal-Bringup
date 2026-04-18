MEMORY {
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 264K
    FLASH (rx)  : ORIGIN = 0x10000000, LENGTH = 2M
}

_stack_top = ORIGIN(SRAM) + LENGTH(SRAM);

SECTIONS {
    .boot2 : {
        KEEP(*(.boot2))     /* boot2 en tout premier */
    } > FLASH

    .text : {
        KEEP(*(.vectors))   /* vector table ensuite */
        *(.text*)
    } > FLASH

    .data : {
        _data_start = .;
        *(.data*)
        _data_end   = .;
    } > SRAM AT > FLASH

    _data_flash = LOADADDR(.data);

    .bss : {
        _bss_start = .;
        *(.bss*)
        _bss_end   = .;
    } > SRAM
}