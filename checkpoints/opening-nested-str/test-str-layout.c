#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <stdint.h>

static unsigned requests, nested;
static const char *expected_name;
static int have_flat,have_nested;
static FILE *str_open_file(const char *file)
{
    ++requests;
    assert(!strcmp(file,expected_name));
    return have_flat ? (FILE *)(uintptr_t)1u : NULL;
}
static FILE *record_fopen(const char *path,const char *mode)
{
    char expected[64];
    snprintf(expected,sizeof(expected),"sdmc:/jak3ds/STR/%s",expected_name);
    assert(!strcmp(path,expected) && !strcmp(mode,"rb"));
    ++nested;
    return have_nested ? (FILE *)(uintptr_t)2u : NULL;
}
#define fopen record_fopen
#include "native-str-layout.inc"
#undef fopen
static void verify(const char *name,int flat,int subdir,unsigned subcalls,uintptr_t result)
{
    have_flat=flat;have_nested=subdir;expected_name=name;requests=nested=0;
    assert((uintptr_t)str_open_chunk_file(name)==result);
    assert(requests==1 && nested==subcalls);
}
int main(void)
{
    verify("SAISA.STR",1,1,0,1);
    verify("SAISA.STR",0,1,1,2);
    verify("LOI2.STR",0,0,1,0);
    verify("ANIM_T01.STR",0,1,1,2);
    verify("../NO.STR",0,1,0,0);
    verify("NO\\BAD.STR",0,1,0,0);
    verify("LOI2.TXT",0,1,0,0);
    verify(".STR",0,1,0,0);
    verify("ABCDEFGHI.STR",0,1,0,0);
    puts("Flat precedence, nested STR, missing file and malformed name tests passed.");
}
