OUTPUT_ARCH(arm)
ENTRY(trace_main)
main_body = 0x20b2c8;
boundary_body = 0x19f268;
hook_body = 0x20cbf4;
SECTIONS { .text 0x5a5b60 : { *(.text) } }
