ENTRY(select_genuine_beach_eco_contact)
SECTIONS {
 .text 0x5a5da0 : { *(.text) }
 /DISCARD/ : { *(.ARM.attributes) *(.comment*) *(.note*) }
}
ASSERT(ADDR(.text)+SIZEOF(.text)<=0x5a5e80,"Must fit between the player and actor probes")
