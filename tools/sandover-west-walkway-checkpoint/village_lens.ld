ENTRY(log_village_lens)
SECTIONS {
   .text 0x5a5900 : { *(.text) }
   /DISCARD/ : { *(.ARM.attributes) *(.note*) }
}
stock_village_draw = 0x4c457c;
