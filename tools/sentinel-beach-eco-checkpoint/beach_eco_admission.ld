ENTRY(beach_eco_candidate_admission)
SECTIONS {
 .text 0x5a5840 : { *(.text) }
 /DISCARD/ : { *(.ARM.attributes) *(.comment*) *(.note*) }
}
ASSERT(ADDR(.text)+SIZEOF(.text)<=0x5a5900,"Exact actor admission probe overflows")
unchanged_sage_gate = 0x4fdf70;
