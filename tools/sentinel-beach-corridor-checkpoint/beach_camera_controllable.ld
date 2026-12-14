ENTRY(beach_eye_lens)
SECTIONS {
 .text 0x5a5e80 : { *(.text) }
 /DISCARD/ : { *(.ARM.attributes) *(.comment*) *(.note*) }
}
ASSERT(ADDR(.text)+SIZEOF(.text)<=0x5a6000,"Beach corridor adapter exceeds isolated range")
old_village_lens = 0x5a5900;
