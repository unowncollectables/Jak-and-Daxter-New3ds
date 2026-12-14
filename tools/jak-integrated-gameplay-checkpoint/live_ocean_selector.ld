ENTRY(choose_live_ocean_phase)
SECTIONS {
 .text 0x5a5de8 : { *(.text) }
 /DISCARD/ : { *(.ARM.attributes) *(.comment*) *(.note*) }
}
ASSERT(ADDR(.text)+SIZEOF(.text)<=0x5a5e80,"Selector exceeds live draw reservation")
draw_world = 0x4b26c0;
