ENTRY(actor_phase_probe)
SECTIONS {
 .text 0x5a5c00 : { *(.text*) }
 /DISCARD/ : { *(.ARM.attributes) *(.comment*) *(.note*) }
}
ASSERT(ADDR(.text)+SIZEOF(.text)<=0x5a6000,"QA code exceeds the authorized preview cave.")
gk_call1 = 0x100408;
original_lens = 0x5a5900;
unchanged_sage_gate = 0x4fdf70;
gk_log = 0x48de18;
