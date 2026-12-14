ENTRY(select_play_scene)
SECTIONS {
 .path 0x5a5da0 : { *(.text) }
 .text 0x5a5e80 : { *(.text.select_play_scene) *(.rodata*) }
 /DISCARD/ : { *(.ARM.attributes) *(.ARM.exidx*) *(.comment*) *(.note*) }
}
ASSERT(ADDR(.text)+SIZEOF(.text)<=0x5a6000,"Integrated scene router exceeds its independently checked code region.")
ASSERT(ADDR(.path)+SIZEOF(.path)<=0x5a5e80,"Integrated pack path exceeds its independently checked code region.")
