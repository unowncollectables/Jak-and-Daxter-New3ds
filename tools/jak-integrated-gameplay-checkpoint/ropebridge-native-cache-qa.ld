OUTPUT_ARCH(arm)
ENTRY(install_board_cache_qa)
SECTIONS {
 .install 0x560700 : { *(.install) }
 .entry   0x56077c : { *(.entry) }
 .pose    0x5607f8 : { *(.pose) }
 .header  0x560874 : { *(.header) }
 .faces   0x5608f0 : { *(.faces) }
}
