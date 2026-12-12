ENTRY(beach_eye_lens)
SECTIONS {
 .text 0x5a5c00 : { *(.text) }
 /DISCARD/ : { *(.ARM.attributes) *(.comment*) *(.note*) }
}
ASSERT(ADDR(.text)+SIZEOF(.text)<=0x5a5e80,"Beach lens overlaps Village lens")
old_village_lens = 0x5a5900;
