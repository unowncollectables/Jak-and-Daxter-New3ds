ENTRY(beach_native_contact_dispatch)
SECTIONS {
 .text 0x4872cc : { *(.text) }
 .dispatch 0x5a5da0 : { *(.dispatch) }
 /DISCARD/ : { *(.ARM.attributes) *(.comment*) *(.note*) }
}
ASSERT(ADDR(.text)+SIZEOF(.text)<=0x487438,"Standalone Blue Eco drain overlaps unrelated text")
call_goal1 = 0x100408;
previous_birth_probe = 0x5a5e80;
