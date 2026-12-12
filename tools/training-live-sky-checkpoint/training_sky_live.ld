ENTRY(prepare_training_sky)
SECTIONS {
 .text 0x4ae6bc : { *(.text) }
 /DISCARD/ : { *(.ARM.attributes) *(.note*) }
}
ASSERT(ADDR(.text)+SIZEOF(.text)<=0x4ae7a8,"exact verified diagnostic slot exhausted")
stock_update_original_sky = 0x4b1f1c;
stock_draw_layer = 0x4c457c;
