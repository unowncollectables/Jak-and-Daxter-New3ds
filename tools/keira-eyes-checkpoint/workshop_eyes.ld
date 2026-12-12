ENTRY(eye_frame)
SECTIONS {
  .eyes 0x4c4254 : { *(.eyes) }
  /DISCARD/ : { *(.comment*) *(.ARM.attributes*) *(.note*) *(.ARM.exidx*) }
}
ASSERT(ADDR(.eyes)+SIZEOF(.eyes)<=0x4c457c,"Eyes extended past owned function")
game_alloc = 0x4e64e0;
game_free = 0x4ea280;
native_open = 0x4e3b20;
native_read = 0x4e0cac;
native_close = 0x4eb74c;
native_tex = 0x4ca080;
native_flush = 0x4ca354;
native_drop = 0x4ca398;
game_copy = 0x4e07c4;
