/* The PS2's live progress process still owns every action, save, cursor
 * and transition. Mirror its active screen on the 3DS Field Journal
 * while the top display keeps the paused native C3D world. */
#include <stdio.h>
#include "native-progress-glyphs.h"

enum { NP_W=320, NP_H=240 };
static uint32_t np_sym(const char *name)
{
    const uint32_t off=sym(name);
    uint32_t v=0;
    if(off>=GK_SYMTAB_OFF&&off<=GK_EE_SIZE-4u)memcpy(&v,gk_ee_base+off,4);
    return v;
}
/* The live progress process, on any screen it shows. */
static uint32_t np_owner(void)
{
    if(np_sym("*master-mode*")!=sym("progress"))return 0;
    const uint32_t progress=word(np_sym("*progress-process*"));
    const uint32_t type=gk_type_offset("progress");
    if(!type||progress<0x10004u||progress>GK_EE_SIZE-308u||
       word(progress-4u)!=type||!word(progress+36u)||word(progress+124u)>34u)return 0;
    return progress;
}
static void np_pixel(uint8_t *screen,int x,int y,uint32_t color,unsigned alpha)
{
    if((unsigned)x>=NP_W||(unsigned)y>=NP_H||!alpha)return;
    uint8_t *d=screen+(unsigned)x*STRIDE+3u*(NP_H-1u-(unsigned)y);
    if(alpha==255u){
        d[0]=(uint8_t)color;d[1]=(uint8_t)(color>>8);d[2]=(uint8_t)(color>>16);
        return;
    }
    for(unsigned i=0;i<3u;++i){
        const unsigned ink=(color>>(8u*i))&255u;
        d[i]=(uint8_t)(((255u-alpha)*d[i]+alpha*ink+127u)/255u);
    }
}
static void np_rect(uint8_t *f,int x,int y,int w,int h,uint32_t color)
{
    for(int i=0;i<w;++i)for(int j=0;j<h;++j)np_pixel(f,x+i,y+j,color,255u);
}
static void np_diamond(uint8_t *f,int x,int y,int radius,uint32_t color)
{
    for(int j=-radius;j<=radius;++j){
        const int span=radius-(j<0?-j:j);
        for(int i=-span;i<=span;++i)np_pixel(f,x+i,y+j,color,255u);
    }
}
static void np_text(uint8_t *screen,int x,int baseline,const char *txt,bool title,uint32_t ink)
{
    const uint8_t *m=title?np_heading_masks:np_body_masks;
    const struct np_glyph *tab=title?np_heading_glyphs:np_body_glyphs;
    for(const unsigned char *s=(const unsigned char*)txt;*s&&x<NP_W;++s){
        unsigned id=*s>=32&&*s<127?*s-32u:(unsigned)'?'-32u;
        const struct np_glyph *g=tab+id;
        const uint8_t *a=m+g->offset;
        for(unsigned row=0;row<g->h;++row)for(unsigned col=0;col<g->w;++col)
            np_pixel(screen,x+g->x+(int)col,baseline+g->y+(int)row,ink,*a++);
        x+=g->advance;
    }
}
static int np_width(const char *txt)
{
    int n=0;
    for(const unsigned char *s=(const unsigned char*)txt;*s;++s)
        n+=np_body_glyphs[*s>=32&&*s<127?*s-32u:(unsigned)'?'-32u].advance;
    return n;
}
static void np_row(uint8_t *screen,int y,const char *label,const char *detail,bool selected)
{
    if(selected){
        np_rect(screen,33,y-13,254,18,0x33352e);
        np_rect(screen,33,y-13,254,1,0x76613b);
        np_rect(screen,33,y+4,254,1,0x5b4a30);
        np_diamond(screen,43,y-4,3,0xf5c775);
    }
    np_text(screen,54,y,label,false,selected?0xffe1a8:0xe3d4ad);
    if(detail&&*detail)np_text(screen,278-np_width(detail),y,detail,false,0xabc5b8);
}
static void np_plate(uint8_t *screen,const char *heading,const char *area,const char *legend)
{
    for(int y=52;y<231;++y){
        int bevel=y<57?57-y:y>225?y-225:0;
        np_rect(screen,21+bevel,y,278-2*bevel,1,0x211f1a);
        np_pixel(screen,21+bevel,y,0xab8b53,255u);
        np_pixel(screen,298-bevel,y,0x6d5736,255u);
    }
    np_rect(screen,27,52,266,1,0xb49b6b);
    np_rect(screen,27,230,266,1,0x605135);
    np_rect(screen,33,83,254,1,0x8e7147);
    np_rect(screen,33,210,254,1,0x75613d);
    np_diamond(screen,40,70,3,0xdda660);
    np_text(screen,51,77,heading,true,0xf0d095);
    if(area)np_text(screen,282-np_width(area),76,area,false,0xa7bead);
    np_text(screen,160-np_width(legend)/2,224,legend,false,0xd6bb87);
}
/* What the panel says is the game's own menu: the option list it set for the
 * screen (*options-remap*), the disc's text in the language the player
 * picked, and the values its options change. The words here are only used
 * when the disc's text file is missing. */
enum { NP_ROWS=8 };
struct np_view {
    char heading[32],area[32],legend[44],line[4][44];
    struct { char label[40],detail[24]; } row[NP_ROWS];
    int rows,on; /* on: the chosen row, -1 for none */
};
static const struct { uint16_t id; const char *english; } np_words[]={
    {0x10a,"Effects volume"},{0x10b,"Music volume"},{0x10c,"Speech volume"},{0x10d,"Language"},
    {0x10e,"Vibration"},{0x10f,"Play hints"},{0x110,"Center screen"},{0x111,"On"},{0x112,"Off"},
    {0x114,"English"},{0x115,"French"},{0x116,"German"},{0x117,"Spanish"},{0x118,"Italian"},{0x119,"Japanese"},
    {0x125,"Aspect ratio"},{0x126,"Video mode"},{0x127,"Game options"},{0x128,"Graphics options"},
    {0x129,"Sound options"},{0x12a,"4:3"},{0x12b,"16:9"},{0x12c,"60 Hz"},{0x12d,"50 Hz"},
    {0x13c,"Yes"},{0x13d,"No"},{0x13e,"Back"},{0x13f,"Continue without saving"},{0x14b,"Load game"},
    {0x14c,"Save game"},{0x14f,"Empty"},{0x150,"Options"},{0x15c,"New game"},{0x15e,"OK"},{0x15f,"Exit demo"},
    {0x16f,"Quit game"},
};
/* The font's own codes are taken out: ~Y...~Z puts an accent or a button
 * over the letter before it, the other ~ codes move or colour text. The
 * disc's menu text is all capitals. */
static void np_plain(const char *src,unsigned n,bool words,char *out,unsigned size)
{
    unsigned o=0;
    bool start=true,drop=false;
    for(unsigned i=0;i<n&&o+1u<size;++i){
        unsigned char c=(unsigned char)src[i];
        if(c=='~'){
            ++i;
            while(i<n&&(src[i]=='+'||src[i]=='-'||(src[i]>='0'&&src[i]<='9')))++i;
            if(i<n&&src[i]=='Y')drop=true;
            if(i<n&&src[i]=='Z')drop=false;
            continue;
        }
        if(drop||c<32u||c>126u)continue;
        const bool letter=(c>='A'&&c<='Z')||(c>='a'&&c<='z');
        if(letter&&!start&&c<='Z')c=(unsigned char)(c+32u);
        start=c==' '?words||(start&&!o):start&&!letter;
        if(c==' '&&(!o||out[o-1u]==' '))continue;
        out[o++]=(char)c;
    }
    while(o&&out[o-1u]==' ')--o;
    out[o]=0;
}
static bool np_game_text(uint32_t id,bool words,char *out,unsigned size)
{
    const uint32_t info=np_sym("*common-text*"),type=gk_type_offset("game-text-info");
    out[0]=0;
    if(!type||info<0x10004u||word(info-4u)!=type)return false;
    unsigned lo=0,hi=word(info);
    if(hi>4096u||info+12u+8u*hi>GK_EE_SIZE)return false;
    while(lo<hi){
        const unsigned mid=(lo+hi)/2u;
        const uint32_t at=word(info+12u+8u*mid);
        if(at==id){
            const uint32_t s=word(info+16u+8u*mid),n=word(s);
            if(s<0x10000u||n>512u||s+4u+n>GK_EE_SIZE)return false;
            np_plain((const char*)gk_ee_base+s+4u,n,words,out,size);
            return out[0]!=0;
        }
        if(at<id)lo=mid+1u;else hi=mid;
    }
    return false;
}
static void np_say(uint32_t id,char *out,unsigned size)
{
    if(np_game_text(id,false,out,size))return;
    for(unsigned i=0;i<sizeof np_words/sizeof *np_words;++i)
        if(np_words[i].id==id)snprintf(out,size,"%s",np_words[i].english);
}
static float np_float(uint32_t p)
{
    const uint32_t v=word(p);
    float f;
    memcpy(&f,&v,4);
    return f;
}
static uint32_t np_array(const char *name,uint32_t i,bool in_use)
{
    const uint32_t a=np_sym(name);
    return a>=0x10000u&&i<word(a+(in_use?0u:4u))&&i<256u?word(a+12u+4u*i):0;
}
/* A level's name from its number on the menu (*level-task-data*). */
static bool np_level_name(uint32_t index,char *out,unsigned size)
{
    const uint32_t data=np_array("*level-task-data*",index,true),type=gk_type_offset("level-tasks-info");
    out[0]=0;
    return type&&data>=0x10004u&&word(data-4u)==type&&np_game_text(word(data),true,out,size);
}
/* level-info's index counts from 1; the menu puts two levels under one name. */
static bool np_level_info_name(uint32_t index,char *out,unsigned size)
{
    out[0]=0;
    const uint32_t map=np_sym("*level-task-data-remap*");
    return index&&map>=0x10000u&&index<=word(map)&&
           np_level_name(np_array("*level-task-data-remap*",index-1u,true),out,size);
}
static void np_option_value(uint32_t opt,char *out,unsigned size)
{
    const uint32_t type=word(opt+4u),at=word(opt+32u);
    out[0]=0;
    if(type==3u){ /* center-screen changes *setting-control* itself */
        const uint32_t set=np_sym("*setting-control*");
        if(set>=0x10000u)snprintf(out,size,"%d, %d",(int)(int32_t)word(set+460u),(int)(int32_t)word(set+464u)-8);
        return;
    }
    if(at<0x10000u||at>GK_EE_SIZE-4u)return;
    const uint32_t v=word(at);
    if(type==0u){
        const float pct=np_float(at);
        if(pct>=0.f&&pct<=100.f)snprintf(out,size,"%u%%",(unsigned)(pct+.5f));
    }else if(type==1u){
        if(v<6u)np_say(0x114u+v,out,size);
    }else if(type==2u)np_say(v!=GK_SYMTAB_OFF?0x111u:0x112u,out,size);
    else if(type==4u)np_say(v==sym("aspect16x9")?0x12bu:0x12au,out,size);
    else if(type==5u)np_say(v==sym("ntsc")?0x12cu:0x12du,out,size);
}
/* The screens that only tell something: progress-screen number, heading, text. */
static const struct { uint8_t screen; const char *heading,*line[3]; } np_notices[]={
    { 7,"Cannot save",{"There is no room for a save","on the SD card."}},
    { 8,"No save file",{"The game found no save card."}},
    { 9,"No save file",{"The save card is not ready."}},
    {10,"Format saves?",{"The save card is not ready.","Get it ready now?"}},
    {11,"Overwrite save?",{"This file already contains a save."}},
    {12,"Loading",{"Reading your New 3DS save."}},
    {13,"Saving",{"Saving to your New 3DS."}},
    {14,"Saving",{"Getting the save card ready."}},
    {15,"Saving",{"Saving to your New 3DS."}},
    {19,"No save file",{"There is no save to load."}},
    {20,"Could not load",{"The save could not be read","from the SD card."}},
    {21,"Could not save",{"The save could not be written","to the SD card."}},
    {22,"Autosave is off",{"The save card is gone.","Automatic saving is now off."}},
    {23,"Create a save?",{"There is no save yet."}},
    {24,"Could not save",{"The save card could not be","made ready."}},
    {25,"Could not save",{"The save could not be created","on the SD card."}},
    {26,"Autosave is off",{"The last save did not work.","Automatic saving is now off."}},
    {29,"Autosave",{"The game saves by itself when","you collect something. Leave the","power on while it saves."}},
    {30,"Change to 60 Hz?",{"Not every television shows it."}},
    {31,"60 Hz",{"Keep this picture?"}},
    {32,"No disc",{"The game's files are missing."}},
    {33,"Cannot read",{"The game's files cannot be read."}},
    {34,"Return to title?",{"Unsaved progress will be lost."}},
};
static void np_fill(struct np_view *v,uint32_t p,unsigned raw)
{
    const uint32_t index=word(p+140u),info=np_sym("*game-info*"),card=word(p+288u);
    memset(v,0,sizeof *v);
    v->on=-1;
    if(raw<=2u){ /* the counts beside the game's three pages, and the level shown there */
        const int level=(int)word(p+156u);
        snprintf(v->heading,sizeof v->heading,"Paused");
        np_level_name((uint32_t)level,v->area,sizeof v->area);
        snprintf(v->legend,sizeof v->legend,"Y Cells  A Orbs  X Flies  B Options");
        snprintf(v->row[0].label,sizeof v->row[0].label,"Power Cells");
        snprintf(v->row[0].detail,sizeof v->row[0].detail,"%d",(int)np_float(info+92u));
        snprintf(v->row[1].label,sizeof v->row[1].label,"Precursor Orbs");
        snprintf(v->row[1].detail,sizeof v->row[1].detail,"%d",(int)np_float(info+16u));
        snprintf(v->row[2].label,sizeof v->row[2].label,"Scout Flies");
        snprintf(v->row[2].detail,sizeof v->row[2].detail,"%d",(int)np_float(info+88u));
        snprintf(v->row[3].label,sizeof v->row[3].label,"Completed");
        snprintf(v->row[3].detail,sizeof v->row[3].detail,"%d%%",(int)np_float(p+148u));
        v->rows=4;v->on=(int)raw;
        return;
    }
    for(unsigned i=0;i<sizeof np_notices/sizeof *np_notices;++i)if(np_notices[i].screen==raw){
        snprintf(v->heading,sizeof v->heading,"%s",np_notices[i].heading);
        for(unsigned k=0;k<3u;++k)
            if(np_notices[i].line[k])snprintf(v->line[k],sizeof v->line[k],"%s",np_notices[i].line[k]);
    }
    if(raw>=12u&&raw<=15u){ /* the game takes no button here */
        snprintf(v->legend,sizeof v->legend,"Please wait");
        return;
    }
    const uint32_t list=np_array("*options-remap*",raw,false),type=gk_type_offset("game-option");
    const unsigned rows=list>=0x10000u&&list<=GK_EE_SIZE-64u?word(list):0u;
    const bool editing=word(p+144u)!=GK_SYMTAB_OFF;
    if(!type||!rows||rows>NP_ROWS)return;
    unsigned changing=9u;
    for(unsigned i=0;i<rows;++i){
        const uint32_t opt=word(list+12u+4u*i);
        if(opt<0x10004u||opt>GK_EE_SIZE-36u||word(opt-4u)!=type)return;
        const uint32_t kind=word(opt+4u),name=word(opt+12u);
        if(kind==7u){ /* yes or no, side by side in the game */
            np_say(0x13cu,v->row[0].label,sizeof v->row[0].label);
            np_say(0x13du,v->row[1].label,sizeof v->row[1].label);
            const uint32_t at=word(opt+32u);
            v->rows=2;
            if(at>=0x10000u&&at<=GK_EE_SIZE-4u)v->on=word(at)==GK_SYMTAB_OFF?1:0;
            snprintf(v->legend,sizeof v->legend,"D-pad Choose       A / B Confirm");
            return;
        }
        if(name)np_say(name,v->row[i].label,sizeof v->row[i].label);
        else if((raw>=16u&&raw<=18u)&&i<4u){
            /* the four files, as mc-get-slot-info gives them to the game */
            const uint32_t file=card+28u+68u*i;
            const bool known=card>=0x10000u&&card<=GK_EE_SIZE-300u&&word(card+8u)==1u&&word(card+12u)==1u;
            if(known&&word(file)==1u){
                if(!np_level_info_name(word(file+4u),v->row[i].label,sizeof v->row[i].label))
                    snprintf(v->row[i].label,sizeof v->row[i].label,"File %u",i+1u);
                snprintf(v->row[i].detail,sizeof v->row[i].detail,"%d%%",(int)np_float(file+20u));
            }else np_say(0x14fu,v->row[i].label,sizeof v->row[i].label);
        }
        if(kind<=5u)np_option_value(opt,v->row[i].detail,sizeof v->row[i].detail);
        if(i==index)changing=kind;
    }
    v->rows=(int)rows;
    v->on=index<rows?(int)index:-1;
    if(v->heading[0]){ /* a notice with one button */
        snprintf(v->legend,sizeof v->legend,"A / B Continue");
        return;
    }
    static const struct { uint8_t screen; uint16_t text; } heads[]={
        {3,0x150},{4,0x127},{5,0x128},{6,0x129},{16,0x14b},{17,0x14c},{18,0x14c},{28,0x150}};
    for(unsigned i=0;i<sizeof heads/sizeof *heads;++i)if(heads[i].screen==raw)np_say(heads[i].text,v->heading,sizeof v->heading);
    if(!v->heading[0])snprintf(v->heading,sizeof v->heading,"Main menu");
    if(raw==3u)np_level_name(word(p+156u),v->area,sizeof v->area);
    if(!editing)snprintf(v->legend,sizeof v->legend,"A / B Select       X / Y Back");
    else snprintf(v->legend,sizeof v->legend,changing==3u?"D-pad Move   A Done   Y Undo":"D-pad Adjust   A Done   Y Undo");
}
static bool np_draw_owner(uint32_t p,bool full)
{
    static struct np_view now,last;
    static uint32_t last_p;
    np_fill(&now,p,word(p+124u));
    if(!full&&last_p==p&&!memcmp(&now,&last,sizeof now))return true;
    uint16_t w=0,h=0;
    uint8_t *screen=gfxGetFramebuffer(GFX_BOTTOM,GFX_LEFT,&w,&h);
    if(!screen||!((w==240&&h==320)||(w==320&&h==240)))return false;
    memcpy(screen,gk_source_journal_art,PAGE_BYTES);
    np_plate(screen,now.heading[0]?now.heading:"Paused",now.area[0]?now.area:NULL,now.legend);
    int y=now.line[0][0]||now.rows<=6?106:100;
    for(unsigned i=0;i<3u;++i)if(now.line[i][0]){np_text(screen,43,y,now.line[i],false,0xe4d4ac);y+=17;}
    if(now.line[0][0]){
        y+=now.rows>2?0:14;
        if(y>200-24*(now.rows-1))y=200-24*(now.rows-1);
    }
    const int step=now.rows>6?17:now.rows>5?19:now.rows>4?22:24;
    for(int i=0;i<now.rows;++i)np_row(screen,y+i*step,now.row[i].label,now.row[i].detail,i==now.on);
    gfxFlushBuffers();
    gfxScreenSwapBuffers(GFX_BOTTOM,false);
    last=now;last_p=p;
    return true;
}
