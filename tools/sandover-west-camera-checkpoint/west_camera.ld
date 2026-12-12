ENTRY(log_and_reframe_village_lens)
SECTIONS {
    .text 0x5a5900 : { *(.hook) *(.text*) *(.rodata*) }
    /DISCARD/ : { *(.ARM.attributes) *(.note*) *(.comment*) *(.ARM.exidx*) }
}
ASSERT(ADDR(.text)+SIZEOF(.text)<=0x5a6000,"Scoped camera adapter exceeds private preview area.")
stock_village_draw = 0x4c457c;
