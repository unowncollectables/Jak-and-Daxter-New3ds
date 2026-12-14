OUTPUT_ARCH(arm)
ENTRY(boundary_sim_witness)
original_boundary_update = 0x19f264;
SECTIONS { .text 0x5a5bc0 : { *(.text) } }
