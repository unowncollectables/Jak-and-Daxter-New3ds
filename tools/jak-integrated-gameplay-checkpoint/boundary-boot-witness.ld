OUTPUT_ARCH(arm)
ENTRY(boundary_boot_witness)
original_new = 0x19c314;
resume = 0x4954b8;
SECTIONS {
 .text 0x5a5830 : { *(.text) }
 .tail 0x5a5b60 : { *(.tail) }
}
