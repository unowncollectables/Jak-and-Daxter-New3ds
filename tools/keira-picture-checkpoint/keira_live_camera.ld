ENTRY(new_story_mode)
SECTIONS {
 .keira_clock 0x5a5840 : { *(.keira_clock) }
 .keira_pose 0x5a5e80 : { *(.keira_pose) }
 /DISCARD/ : { *(.ARM.attributes) *(.comment*) *(.note*) }
}
ASSERT(ADDR(.keira_clock)+SIZEOF(.keira_clock)<=0x5a5900,"camera selectors overlap existing lens")
ASSERT(ADDR(.keira_pose)+SIZEOF(.keira_pose)<=0x5a6000,"camera clock exceeds preview executable area")
native_camera_open = 0x49ef2c;
native_open = 0x4e3b20;
unrecognized_scene = 0x4b475c;
known_village_cinematic = 0x4b6308;
known_authored_camera_record = 0x4b71d0;
original_clock = 0x498230;
