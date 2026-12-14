ENTRY(init_beach_actors)
SECTIONS {
 .text 0x5a5d40 : { *(.text) }
 /DISCARD/ : { *(.ARM.attributes) *(.comment*) *(.note*) }
}
ASSERT(ADDR(.text)+SIZEOF(.text)<= 0x5a5e80,"Actor probe cannot overlap other code")
old_stage_init = 0x4b31b8;
old_stage_draw = 0x4b2920;
native_merc_init = 0x4b3294;
