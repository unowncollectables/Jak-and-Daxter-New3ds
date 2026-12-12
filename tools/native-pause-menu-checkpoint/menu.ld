ENTRY(pause_log)
SECTIONS {
 .text 0x4adfb4 : { *(.entry_log) *(.entry_flush) *(.text*) *(.rodata*) }
 /DISCARD/ : { *(.comment*) *(.ARM.attributes*) *(.ARM.exidx*) *(.note*) }
}
ASSERT(ADDR(.text) + SIZEOF(.text) <= 0x4ae7a8, "exact diagnostic text slot exceeded")
game_symbol = 0x49141c;
get_fb = 0x4cbf0c;
game_flush = 0x4cbfac;
card_ready = 0x49ffa0;
slot_present = 0x49ffb0;
game_format = 0x4e5d08;
game_log = 0x4a59fc;
