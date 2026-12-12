OUTPUT_ARCH(arm)
ENTRY(qa_birth_once)
gk_call1 = 0x100408;
old_gate = 0x4fdf70;
original_init_test = 0x21d238;
SECTIONS {
 .text 0x5a5830 : { *(.text) }
 .gate 0x5a5b60 : { *(.gate) }
}
