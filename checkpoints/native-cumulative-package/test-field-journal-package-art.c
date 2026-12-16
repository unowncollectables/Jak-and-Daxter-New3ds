#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <assert.h>
#include <stdarg.h>
#include "journal_art_geometry.h"
#define JAK_JOURNAL_ROOT "staged/jak3ds/journal/"
static void gk_logf(const char *fmt,...){(void)fmt;}
#include "field-journal-package-art.inc"

int main(int argc,char **argv)
{
    (void)argv;
    assert(gk_source_journal_load_packaged_assets()==(argc==1));
    assert(journal_art_ready==(argc==1));
    puts(journal_art_ready?"Three approved files passed runtime checks":"Changed/missing file failed closed");
}
