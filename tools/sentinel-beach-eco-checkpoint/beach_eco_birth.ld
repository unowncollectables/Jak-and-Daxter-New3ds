ENTRY(beach_eco_birth_probe)
SECTIONS {
 .text 0x5a5e80 : { *(.text) }
 /DISCARD/ : { *(.ARM.attributes) *(.comment*) *(.note*) }
}
ASSERT(ADDR(.text)+SIZEOF(.text)<=0x5a6000,"Eco probe must fit known code range")
gk_call1 = 0x100408;
beach_eye_lens = 0x5a5c00;
