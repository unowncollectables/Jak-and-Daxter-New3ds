/* Named authored assets beside the CIA, never compiled-in or substituted.
 * A one-time load before gameplay verifies all three files transactionally. */
#include <stdio.h>
#ifndef JAK_JOURNAL_ROOT
#define JAK_JOURNAL_ROOT "sdmc:/jak3ds/journal/"
#endif
#define JAK_JOURNAL_PAGE_N (PAGE_BYTES+5u*AREA_BYTES+LOCK_BYTES+10u*DIGIT_W*DIGIT_H)
#define JAK_JOURNAL_CARD_N (272u*134u*3u)
static uint8_t gk_source_journal_art[JAK_JOURNAL_PAGE_N];
static uint8_t gk_original_autosave_notice_art[JAK_JOURNAL_CARD_N];
static uint8_t gk_original_autosave_wait_art[JAK_JOURNAL_CARD_N];
static bool journal_art_ready;

static bool journal_read_file(const char *path,uint8_t *dst,size_t n,uint32_t expected)
{
    FILE *f=fopen(path,"rb");
    if(!f)return false;
    const bool exact=fread(dst,1,n,f)==n&&fgetc(f)==EOF&&!ferror(f);
    const bool closed=fclose(f)==0;
    if(!exact||!closed)return false;
    uint32_t hash=2166136261u;
    for(size_t i=0;i<n;++i)hash=(hash^dst[i])*16777619u;
    return hash==expected;
}

bool gk_source_journal_load_packaged_assets(void)
{
    journal_art_ready=
        journal_read_file(JAK_JOURNAL_ROOT "field-journal.raw",gk_source_journal_art,JAK_JOURNAL_PAGE_N,0xad9ec92bu)&&
        journal_read_file(JAK_JOURNAL_ROOT "autosave-notice.raw",gk_original_autosave_notice_art,JAK_JOURNAL_CARD_N,0x9b3917cbu)&&
        journal_read_file(JAK_JOURNAL_ROOT "autosave-wait.raw",gk_original_autosave_wait_art,JAK_JOURNAL_CARD_N,0x25864d78u);
    gk_logf("SOURCE Field Journal assets %s",journal_art_ready?"verified":"missing or invalid");
    return journal_art_ready;
}
