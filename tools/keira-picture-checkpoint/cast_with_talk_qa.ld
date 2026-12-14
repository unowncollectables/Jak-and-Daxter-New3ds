ENTRY(actor_phase_probe)
SECTIONS {
 .text 0x5a5c00 : { *(.text) }
 /DISCARD/ : { *(.ARM.attributes) *(.comment*) *(.note*) }
}
ASSERT(ADDR(.text)+SIZEOF(.text)<=0x5a5e80,"Cast probe overlaps authored camera clock")
gk_call1 = 0x100408;
original_lens = 0x5a5900;
unchanged_sage_gate = 0x4fdf70;
original_scene_draw = 0x4c4584;
original_scene_cast = 0x47c36c;
load_original_beach_stage = 0x47c3a0;
keep_workshop_stage = 0x47c3ac;
original_sage_skin = 0x4c4730;
original_model_skin = 0x4a30f0;
original_sage_overlay = 0x4c4254;
