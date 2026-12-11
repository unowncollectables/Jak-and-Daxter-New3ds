ENTRY(hud_present)
SECTIONS {
  .old_init 0x47bbac : { *(.hud_old_init) *(.text.box) *(.hud_init_impl) }
  .old_status 0x47bd08 : { *(.hud_old_status) *(.text.hud_tick) *(.rodata.hud_tips) }
  .old_load 0x47bd6c : { *(.hud_old_load) *(.text.big) *(.text.held) }
  .old_select 0x47be60 : { *(.hud_old_select) *(.text.count) *(.hud_misc) }
  .old_present 0x47bee8 : { *(.text.hud_entry) *(.text*) *(.rodata*) }
  /DISCARD/ : { *(.comment*) *(.ARM.attributes*) *(.note*) *(.ARM.exidx*) }
}
ASSERT(ADDR(.old_init)+SIZEOF(.old_init)<=0x47bc48, "Native Init slot exceeded")
ASSERT(ADDR(.old_status)+SIZEOF(.old_status)<=0x47bd6c, "Native Status slot exceeded")
ASSERT(ADDR(.old_load)+SIZEOF(.old_load)<=0x47be60, "Native Load slot exceeded")
ASSERT(ADDR(.old_select)+SIZEOF(.old_select)<=0x47bee8, "Native Select slot exceeded")
ASSERT(ADDR(.old_present)+SIZEOF(.old_present)<=0x47c5b0, "Native Present slot exceeded")
game_framebuffer = 0x4cbf0c;
game_text = 0x47bab4;
game_flush = 0x4cbfac;
game_swap = 0x4cc0ac;
game_cinema = 0x49825c;
