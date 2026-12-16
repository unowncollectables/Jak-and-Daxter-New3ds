#ifndef TITLE_STALL_GUARD_H
#define TITLE_STALL_GUARD_H
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

enum { STALL_LIMIT=240 };
typedef struct { unsigned consecutive; char signature[96]; bool enabled; } TitleStallGuard;

static inline bool title_stall_line(TitleStallGuard *g,const char *line)
{
    if(!g->enabled)return false;
    if(strstr(line,"SOURCE original progress mode=")){
        g->enabled=false;
        return false;
    }
    if(strstr(line,"STRRPC name=")||strstr(line,"PLAYSTR start ")||
       strstr(line,"SOURCE original logo chunk ")||strstr(line,"SOURCE original logo demand exposed:")||
       strstr(line,"QA title art ")){
        g->consecutive=0;g->signature[0]=0;
        return false;
    }
    const char tag[]="loader stall on art ";
    const char *p=strstr(line,tag);
    if(!p)return false;
    p+=sizeof(tag)-1;
    char name[32],extra; unsigned part;
    if(sscanf(p,"%31s %u %c",name,&part,&extra)!=2||
        (strcmp(name,"logo-intro-2")&&strcmp(name,"logo-loop")))return false;
    char key[96];
    snprintf(key,sizeof key,"%s %u",name,part);
    if(strcmp(key,g->signature)){
        (void)snprintf(g->signature,sizeof g->signature,"%s",key);
        g->consecutive=0;
    }
    return ++g->consecutive>=STALL_LIMIT;
}

static inline bool title_stall_poll(TitleStallGuard *g, const char *path, long *offset)
{
    if(!g->enabled)return false;
    FILE *f=fopen(path,"rb");
    if(!f)return false;
    if(fseek(f,0,SEEK_END)){fclose(f);return false;}
    const long size=ftell(f);
    if(size<0){fclose(f);return false;}
    if(size<*offset){*offset=0;g->consecutive=0;g->signature[0]=0;}
    if(fseek(f,*offset,SEEK_SET)){fclose(f);return false;}
    char line[2048];
    while(fgets(line,sizeof line,f)){
        char *e=strchr(line,'\n');
        if(!e){
            if(feof(f))break;
            int ch;do{ch=fgetc(f);}while(ch!=EOF&&ch!='\n');
            if(ch==EOF)break;
        }
        const long pos=ftell(f);
        if(pos<0)break;
        *offset=pos;
        if(e&&title_stall_line(g,line)){fclose(f);return true;}
    }
    fclose(f);
    return false;
}
#endif
