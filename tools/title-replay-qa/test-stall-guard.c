#include "stall-guard.h"
#include <assert.h>
int main(void){
 TitleStallGuard g={.enabled=true};
 for(unsigned i=0;i<STALL_LIMIT-1;i++)assert(!title_stall_line(&g,"WARNING: loader stall on art logo-intro-2 2\n"));
 assert(!title_stall_line(&g,"STRRPC name=logo-intro-2 file=LOI2.STR chunk=2\n"));
 for(unsigned i=0;i<STALL_LIMIT-1;i++)assert(!title_stall_line(&g,"WARNING: loader stall on art logo-intro-2 2\n"));
 assert(!title_stall_line(&g,"WARNING: loader stall on art logo-intro-2 3\n"));
 assert(g.consecutive==1);
 for(unsigned i=0;i<STALL_LIMIT-2;i++)assert(!title_stall_line(&g,"WARNING: loader stall on art logo-intro-2 3\n"));
 assert(title_stall_line(&g,"WARNING: loader stall on art logo-intro-2 3\n"));
 assert(!title_stall_line(&g,"SOURCE original progress mode=27\n"));
 for(unsigned i=0;i<300;i++)assert(!title_stall_line(&g,"WARNING: loader stall on art logo-intro-2 3\n"));
}
