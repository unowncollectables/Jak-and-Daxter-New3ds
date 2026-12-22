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
static uint32_t np_owner(void)
{
    if(np_sym("*master-mode*")!=sym("progress"))return 0;
    const uint32_t progress=word(np_sym("*progress-process*"));
    const uint32_t type=gk_type_offset("progress");
    if(!type||progress<0x10004u||progress>GK_EE_SIZE-308u||
       word(progress-4u)!=type||!word(progress+36u)||word(progress+124u)==29u)return 0;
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
static uint32_t np_value_for(unsigned raw,unsigned row)
{
    uint32_t remap=np_sym("*options-remap*");
    if(raw<4u||raw>6u||row>=3u||remap<0x10004u||remap>GK_EE_SIZE-64u)return 0;
    const uint32_t array=word(remap+12u+4u*raw);
    if(array<0x10004u||array>GK_EE_SIZE-28u||word(array)<=row)return 0;
    const uint32_t opt=word(array+12u+4u*row),type=gk_type_offset("game-option");
    if(!type||opt<0x10004u||opt>GK_EE_SIZE-36u||word(opt-4u)!=type)return 0;
    return word(opt+32u);
}
static const char *np_format_option(unsigned raw,unsigned row,uint32_t value,char buffer[16])
{
    if(raw==4u&&row<2u){
        if(value==GK_SYMTAB_OFF)return "Off";
        if(value==GK_SYMTAB_OFF+8u)return "On";
    }else if(raw==4u&&row==2u){
        static const char *language[]={"English","French","German","Spanish","Italian","Japanese","UK English"};
        if(value<sizeof language/sizeof *language)return language[value];
    }else if(raw==5u&&row==1u){
        if(value==sym("aspect4x3"))return "4:3";
        if(value==sym("aspect16x9"))return "16:9";
    }else if(raw==6u&&row<3u){
        float pct;
        memcpy(&pct,&value,4);
        if(pct>=0.f&&pct<=100.f){
            snprintf(buffer,16,"%u%%",(unsigned)(pct+.5f));
            return buffer;
        }
    }
    return NULL;
}
static bool np_draw_owner(uint32_t p,unsigned page,int cells,int orbs,int flies,bool full)
{
    const unsigned raw=word(p+124u),index=word(p+140u);
    const uint32_t card=word(p+288u);
    const bool known=card>=0x10000u&&card<=GK_EE_SIZE-300u&&
                     word(card+8u)==1u&&word(card+12u)==1u;
    uint32_t card_flags=known?0x10u:0;
    for(unsigned i=0;known&&i<4u;++i)if(word(card+28u+68u*i)==1u)card_flags|=1u<<i;
    const uint32_t state=np_sym("*progress-state*"),global_type=gk_type_offset("progress-global-state");
    const bool choice_valid=global_type&&state>=0x10004u&&state<=GK_EE_SIZE-36u&&word(state-4u)==global_type;
    const uint32_t affirmative=choice_valid?word(state+8u):0u;
    const bool editing=word(p+144u)==GK_SYMTAB_OFF+8u;
    uint32_t option_values[3]={0};
    uint32_t display_sig=affirmative+3u*(unsigned)editing;
    if(raw>=4u&&raw<=6u)for(unsigned i=0;i<3u;++i){
        const uint32_t v=np_value_for(raw,i);
        if(v>=0x10000u&&v<=GK_EE_SIZE-4u){option_values[i]=v;display_sig=33u*display_sig+word(v);}
    }
    static bool cached;
    static uint32_t last_p,last_page,last_screen,last_index,last_card,last_score,last_sig;
    const uint32_t score=(unsigned)cells|((unsigned)orbs<<8u)|((unsigned)flies<<21u);
    if(!full&&cached&&last_p==p&&last_page==page&&last_screen==raw&&last_index==index&&
       last_card==card_flags&&last_score==score&&last_sig==display_sig)return true;
    uint16_t w=0,h=0;
    uint8_t *screen=gfxGetFramebuffer(GFX_BOTTOM,GFX_LEFT,&w,&h);
    if(!screen||!((w==240&&h==320)||(w==320&&h==240)))return false;
    memcpy(screen,gk_source_journal_art,PAGE_BYTES);
    const char *area=page==1?"Geyser Rock":page==2?"Sandover":"Sentinel Beach";
    if(raw<=2u){
        char text[3][20];
        snprintf(text[0],sizeof(text[0]),"%d",cells);
        snprintf(text[1],sizeof(text[1]),"%d",orbs);
        snprintf(text[2],sizeof(text[2]),"%d",flies);
        np_plate(screen,"Paused",area,"B Options     START Resume");
        np_row(screen,112,"Power Cells",text[0],raw==0u);
        np_row(screen,139,"Precursor Orbs",text[1],raw==1u);
        np_row(screen,166,"Scout Flies",text[2],raw==2u);
    }else if(raw==27u){
        static const char *title_rows[]={"New Game","Load Game","Options","Back"};
        np_plate(screen,"Main menu",NULL,"A / B Select       X / Y Back");
        for(unsigned i=0;i<sizeof title_rows/sizeof *title_rows;++i)
            np_row(screen,105+(int)i*24,title_rows[i],NULL,i==index);
    }else if((raw>=3u&&raw<=6u)||raw==28u){
        static const char *main[]={"Game options","Graphics options","Sound options","Load game","Save game","Return to title","Back"};
        static const char *title_options[]={"Game options","Graphics options","Sound options","Back"};
        static const char *game[]={"Vibration","Play hints","Language","Back"};
        static const char *gfx[]={"Center screen","Aspect ratio","Back"};
        static const char *sound[]={"Effects volume","Music volume","Speech volume","Back"};
        const char *const *rows=raw==28u?title_options:raw==3u?main:raw==4u?game:raw==5u?gfx:sound;
        unsigned size=raw==3u?7u:raw==5u?3u:4u;
        np_plate(screen,(raw==3u||raw==28u)?"Options":raw==4u?"Game":raw==5u?"Graphics":"Sound",
                 raw==3u?area:NULL,editing?"D-pad Adjust   A Done   Y Undo":"A / B Select       X / Y Back");
        for(unsigned i=0;i<size;++i){
            char value[16];
            const char *detail=i<3u&&option_values[i]?np_format_option(raw,i,word(option_values[i]),value):NULL;
            np_row(screen,100+(int)i*17,rows[i],detail,i==index);
        }
    }else if(raw==16u||raw==17u||raw==18u){
        static const char *file[]={"File 1","File 2","File 3","File 4","Back"};
        np_plate(screen,raw==16u?"Load game":"Save game",NULL,"A Select       Y Back");
        const bool title_save=raw==18u;
        const unsigned count=title_save?6u:5u;
        for(unsigned i=0;i<count;++i){
            const char *detail=i>=4u||!known?NULL:(card_flags&(1u<<i))?"Saved game":"Empty";
            const char *label=i<4u?file[i]:(title_save&&i==4u?"Continue without saving":"Back");
            np_row(screen,105+(int)i*(title_save?19:22),label,detail,i==index);
        }
    }else if(raw==12u||raw==13u||raw==15u){
        np_plate(screen,raw==12u?"Loading":"Saving",NULL,"Please wait");
        np_text(screen,54,132,raw==12u?"Reading your New 3DS save.":"Saving to your New 3DS.",false,0xe4d4ac);
    }else if((raw==11u||raw==34u)&&choice_valid&&
             (affirmative==GK_SYMTAB_OFF||affirmative==GK_SYMTAB_OFF+8u)){
        const bool yes=affirmative==GK_SYMTAB_OFF+8u;
        np_plate(screen,raw==11u?"Overwrite save?":"Return to title?",NULL,"D-pad Choose   A Confirm   Y Back");
        np_text(screen,43,116,raw==11u?"This file already contains a save.":"Unsaved progress will be lost.",false,0xe4d4ac);
        np_row(screen,150,"Yes",NULL,yes);
        np_row(screen,176,"No",NULL,!yes);
    }else{
        /* Do not default a confirmation choice when only the stock
         * backend owns it. Explicitly show which operations are risky. */
        const char *title=raw==11u?"Overwrite save?":raw==34u?"Quit to title?":
                          raw==20u?"Could not load":raw==21u?"Could not save":"Game paused";
        np_plate(screen,title,NULL,"Y Back");
        const char *notice=raw==11u?"This file already contains a save.":
                           raw==34u?"Unsaved progress will be lost.":
                           "Press Y to go back.";
        np_text(screen,42,128,notice,false,0xe4d4ac);
    }
    gfxFlushBuffers();
    gfxScreenSwapBuffers(GFX_BOTTOM,false);
    cached=true;last_p=p;last_page=page;last_screen=raw;last_index=index;last_card=card_flags;last_score=score;last_sig=display_sig;
    return true;
}
