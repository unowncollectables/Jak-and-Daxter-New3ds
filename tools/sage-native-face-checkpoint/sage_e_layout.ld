ENTRY(scene_e_draw)
SECTIONS {
   .release 0x47bbc4 : { *(.cast_release) *(.beach_load) }
   .initialize 0x47bda0 : { *(.cast_init) }
   .bridge 0x47c364 : { *(.cast_entry) *(.cast_prepare) *(.text*) }
   .eyes 0x4c4254 : { *(.eyes) }
   .drawband 0x4c457c : { *(.drawband) *(.face) }
   .metadata 0x5a51d0 : { *(.rodata*) }
   /DISCARD/ : { *(.comment*) *(.ARM.attributes*) *(.note*) *(.ARM.exidx*) }
}
ASSERT(ADDR(.eyes)+SIZEOF(.eyes)<= 0x4c457c,"Eye bridge overflow")
ASSERT(ADDR(.release)+SIZEOF(.release)<= 0x47bc48,"Release overflow")
ASSERT(ADDR(.initialize)+SIZEOF(.initialize)<= 0x47be60,"Init overflow")
ASSERT(ADDR(.bridge)+SIZEOF(.bridge)<= 0x47c5b0,"Bridge overflow")
ASSERT(ADDR(.metadata)+SIZEOF(.metadata)<= 0x5a6000,"Read-only data overflow")
ASSERT(ADDR(.drawband)+SIZEOF(.drawband)<= 0x4c4894,"Shared draw band overflow")
game_alloc = 0x4e64e0;
game_free = 0x4ea280;
game_zero = 0x4e7304;
texture_load = 0x4c3bf4;
mesh_load = 0x4a85e4;
clip_load = 0x4ace0c;
clip_matches = 0x46d0a8;
clip_swap = 0x4a191c;
sample_time = 0x4ae7a8;
skin_model = 0x4a30f0;
upload_vertices = 0x4c4894;
fmt = 0x4e5d08;
debug_line = 0x4a59fc;
mesh_free = 0x4a4490;

native_open = 0x4e3b20;
native_read = 0x4e0cac;
native_close = 0x4eb74c;
native_tex = 0x4ca080;
native_flush = 0x4ca354;
native_drop = 0x4ca398;
game_copy = 0x4e07c4;
native_draw = 0x4c3704;
native_reset = 0x4c8fa4;
native_restore_depth = 0x4c8f78;
native_restore_blend = 0x4c8fd0;
