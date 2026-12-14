.section .rodata
.balign 4
.global gk_source_journal_art
.global gk_source_journal_art_end
gk_source_journal_art:
    .incbin "../source/journal_art.raw"
gk_source_journal_art_end:
.section .note.GNU-stack,"",%progbits
