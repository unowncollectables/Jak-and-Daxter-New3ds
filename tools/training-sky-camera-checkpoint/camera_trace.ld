ENTRY(prepare_training_clouds)
SECTIONS {
 .text 0x5a5480 : { *(.text) }
 /DISCARD/ : { *(.ARM.attributes) *(.note*) }
}
ASSERT(ADDR(.text)+SIZEOF(.text)<=0x5a6000,"prototype outgrew the verified read-only padding")
old_prepare = 0x4ae6bc;
stock_update_original_sky = 0x4b1f1c;
stock_draw_layer = 0x4c457c;
stock_draw_elements = 0x4c8c5c;
flush_cpu_vertices = 0x4d44f0;
native_depth = 0x4c8f78;
native_blend = 0x4c8fd0;
