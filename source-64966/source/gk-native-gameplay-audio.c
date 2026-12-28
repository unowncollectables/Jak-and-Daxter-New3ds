/* Bounded, original gameplay effects and typed monaural loops. The cinematic ring owns
 * channel zero / its selected CSND channel and never mixes with this code. */
#ifndef JAK_SFX
#define JAK_SFX 0
#endif
#if !JAK_SFX /* else gk-native-sfx.c */
#include "gk-native-gameplay-audio.h"
#include "gk-native-sound-packet.h"
#include "gk-native-sbk-meta.h"
#include "gk-cinema-vag.h"
#include "gk-cinema-voice.h"
#include "gklite.h"
#include <3ds.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

enum { N_BANK=5,N_ONESHOT=8,N_VOICE=14,N_CACHE=32,N_PENDING_LOOP=16,N_PENDING=30,N_WATER_VOICE=2,MAX_SAMPLE=44100,MAX_LOOP_SAMPLE=100800,MAX_BANK=4*1024*1024 };
typedef struct { char name[17];void *alloc;GkSbk data;bool requested; } Bank;
typedef struct { uint32_t id,count,rate,loop_sample; unsigned channel,bank; int16_t *pcm; size_t alloc_sz;
                 uint8_t group; uint64_t due,end; float vol,pan; ndspWaveBuf wave[2];
                 GkSbkTone model; GkSoundPacket source; bool playing,repeat,paused; char name[17]; } Voice;
typedef struct { char name[17]; GkSbkTone tones[GK_SBK_MAX_TONES]; unsigned count,bank; } Cue;
/* Keep short metadata, not decoded PCM or a hardware voice, for original
 * loops that are started once before the camera can hear them. */
typedef struct {
    GkSoundPacket source;
    GkSbkTone tone;
    uint64_t due;
    unsigned bank;
    bool paused;
} PendingLoop;
static Bank banks[N_BANK];
static Voice voices[N_VOICE];
static Cue cached[N_CACHE];
static PendingLoop pending_loops[N_PENDING];
static bool pending_dirty;
static size_t cursor;
static int output; /* shared NDSP (=1) or CSND (=2), see gk-cinema-voice.h */
static unsigned cinema_reserved;
static GkSoundPacket listener;
static bool native_ear,common_checked;
static unsigned report_play,report_rx,report_unsupported,report_launched,report_route_cues;
static bool report_route_cue(const char *name){
    if(report_route_cues>=32u)return false;
    if(strcmp(name,"training-amb")&&strcmp(name,"warpgate-loop")&&strcmp(name,"money-pickup"))return false;
    ++report_route_cues;
    return true;
}
static void stop(Voice *v);
static void promote_pending(void);

static uint16_t rd16(const uint8_t *v){return (uint16_t)((unsigned)v[0]|((unsigned)v[1]<<8));}
static uint64_t now_ms(void){return osGetTime();}
static float limit(float x,float low,float high){return fminf(fmaxf(x,low),high);}
static int sbyte(uint8_t n){return n<128u?(int)n:(int)n-256;}
static bool bank_name(char dst[17],const uint8_t *src){
    size_t n=0;
    for(;n<16 && src[n]&&src[n]!=' ';++n){
        const int c=src[n];
        if(c>='a'&&c<='z')dst[n]=(char)(c-32);
        else if((c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='_'||c=='-')dst[n]=(char)c;
        else return false;
    }
    if(!n)return false;
    dst[n]=0;
    return true;
}
static void clear_cache(void){memset(cached,0,sizeof cached);cursor=0;}
static void bank_load(const char *name){
    int free_slot=-1;
    for(unsigned i=0;i<N_BANK;++i){
        if(banks[i].requested&&!strcmp(banks[i].name,name))return;
        if(!banks[i].requested&&free_slot<0)free_slot=(int)i;
    }
    if(free_slot<0)return;
    Bank *b=banks+free_slot;
    char path[48];
    memcpy(b->name,name,strlen(name)+1);
    b->requested=true;
    snprintf(path,sizeof path,"sdmc:/jak3ds/%s.SBK",name);
    FILE *f=fopen(path,"rb");
    if(!f){
        snprintf(path,sizeof path,"sdmc:/jak3ds/SBK/%s.SBK",name);
        f=fopen(path,"rb");
    }
    if(!f){
        snprintf(path,sizeof path,"romfs:/jak3ds/%s.SBK",name);
        f=fopen(path,"rb");
    }
    if(!f){gk_logf("SFX original bank %s missing",name);return;}
    if(fseek(f,0,SEEK_END)!=0){fclose(f);return;}
    const long n=ftell(f);
    if(n<48||n>MAX_BANK||fseek(f,0,SEEK_SET)!=0){fclose(f);return;}
    void *p=malloc((size_t)n);
    bool ok=p&&fread(p,1,(size_t)n,f)==(size_t)n&&gk_sbk_open(&b->data,p,(size_t)n);
    fclose(f);
    if(!ok){free(p);return;}
    b->alloc=p;
    clear_cache();
    gk_logf("SFX original bank %s available: %u cues",name,b->data.cue_count);
}
void gk_native_sfx_loader(const void *bytes,size_t len){
    if(!bytes||len!=GK_SFX_RPC_STRIDE)return;
    const uint8_t *p=bytes;
    const unsigned cmd=rd16(p+2);
    char name[17];
    if((cmd!=0&&cmd!=2)||!bank_name(name,p+16))return;
    if(cmd==0){bank_load(name);return;}
    for(unsigned i=0;i<N_BANK;++i)if(banks[i].requested&&!strcmp(banks[i].name,name)){
        clear_cache();
        for(unsigned j=0;j<N_VOICE;++j)if(voices[j].id&&voices[j].bank==i)stop(voices+j);
        for(unsigned j=0;j<N_PENDING;++j)
            if(pending_loops[j].source.id&&pending_loops[j].bank==i)pending_loops[j]=(PendingLoop){0};
        free(banks[i].alloc);banks[i]=(Bank){0};return;
    }
}
static const Cue *lookup(const char *name){
    for(unsigned i=0;i<N_CACHE;++i)if(!strcmp(cached[i].name,name))return cached+i;
    Cue *c=cached+cursor++%N_CACHE;
    memcpy(c->name,name,strlen(name)+1);
    c->count=0;
    /* The original common bank loads first, followed by level-specific ones. */
    for(unsigned i=0;i<N_BANK&&!c->count;++i)
        if(banks[i].alloc){c->count=gk_sbk_find(&banks[i].data,name,c->tones);c->bank=i;}
    return c;
}
static void stop(Voice *v){
    if(v->playing&&output==GK_CINE_AUDIO_NDSP)ndspChnWaveBufClear((int)v->channel);
    if(v->playing&&output==GK_CINE_AUDIO_CSND){
        CSND_SetPlayStateR(v->channel,0);
        csndExecCmds(true);
    }
    if(v->id&&v->repeat)pending_dirty=true;
    v->playing=false;v->paused=false;v->id=0;v->due=v->end=0;
}
static int reserve_channel(unsigned slot){
    if(output==GK_CINE_AUDIO_NDSP)return (int)slot+1;
    if(output==GK_CINE_AUDIO_CSND){
        for(unsigned k=0;k<CSND_NUM_CHANNELS;++k)
            if(k!=cinema_reserved&&(csndChannels&(1u<<k))&&slot--==0)return (int)k;
    }
    return -1;
}
static uint32_t rate_of(const GkSoundPacket *p,const GkSbkTone *g){
    const int note=sbyte(g->center_note),fine=sbyte(g->center_fine);
    const int c=note<0?-note:note;
    const double bend=p->bend<0?(double)p->bend*g->pitch_bend_low/32768.0
                                :(double)p->bend*g->pitch_bend_high/32767.0;
    /* Note 60 is the original block-sound initial key. A nonnegative
       center note uses PS1 44.1kHz timing; negative is PS2 48kHz. */
    double semis=60-c+(p->pitch+fine)/128.0+bend;
    double hz=(note<0?48000.0:44100.0)*exp2(semis/12.0);
    if(!isfinite(hz)||hz<4000.0||hz>96000.0)return 0;
    return (uint32_t)lround(hz);
}
static bool water_cue(const char *name){return !strcmp(name,"water-lap-cls");}
static bool world_cue(const GkSoundPacket *p,const GkSbkTone *g){
    return ((p->mask&0x100u)?p->curve:(int)(g->falloff>>28))!=0;
}
static void shape(const GkSoundPacket *p,const GkSbkTone *g,float *vol,float *pan){
    float gain=limit((float)p->volume/1024.0f,0.0f,1.0f)*
               limit(sbyte(g->tone_gain)/127.0f,0.0f,1.0f)*
               limit(sbyte(g->cue_gain)/127.0f,0.0f,1.0f);
    *pan=0.0f;
    if(native_ear&&world_cue(p,g)){
        int curve=(p->mask&0x100u)?p->curve:(int)(g->falloff>>28);
        double low=(p->mask&0x40u)?p->falloff_min:(int)(g->falloff&0x3fffu);
        double high=(p->mask&0x80u)?p->falloff_max:(int)((g->falloff>>14)&0x3fffu);
        if(curve&&high>low&&low>=0.0){
            const double x=(double)listener.pos[0]-p->pos[0],y=(double)listener.pos[1]-p->pos[1],z=(double)listener.pos[2]-p->pos[2];
            const double d=sqrt(x*x+y*y+z*z)/256.0;
            if(d>=high)gain=0.f;
            else if(d>low)gain*=(float)((high-d)/(high-low));
        }
        const double x=(double)listener.camera[0]-p->pos[0],z=(double)listener.camera[2]-p->pos[2];
        if(x||z){
            const double ang=atan2(x,z)+(g->tone_pan-listener.angle)*0.01745329251994329577;
            *pan=(float)sin(ang)*0.8f;
        }
    }
    *vol=gain;
}
static void update_gain(Voice *v,float vol,float pan){
    /* Exact silence must not be hidden by the normal no-churn threshold. */
    if((v->vol==0.f)==(vol==0.f)&&fabsf(v->vol-vol)<0.008f&&fabsf(v->pan-pan)<0.015f)return;
    v->vol=vol;v->pan=pan;
    if(!v->playing)return;
    if(output==GK_CINE_AUDIO_NDSP){
        float mix[12]={vol*(pan>0?1.f-pan:1.f),vol*(pan<0?1.f+pan:1.f)};
        ndspChnSetMix((int)v->channel,mix);
    }else if(output==GK_CINE_AUDIO_CSND){
        CSND_SetVol(v->channel,CSND_VOL(v->paused?0.f:vol,pan),0);
        csndExecCmds(false);
    }
}
static void refresh_gain(Voice *v){
    float vol,pan;
    shape(&v->source,&v->model,&vol,&pan);
    update_gain(v,vol,pan);
}
static void pause_voice(Voice *v,bool pause){
    if(v->paused==pause)return;
    v->paused=pause;
    if(!v->playing)return;
    if(output==GK_CINE_AUDIO_NDSP)ndspChnSetPaused((int)v->channel,pause);
    else if(output==GK_CINE_AUDIO_CSND){
        /* Do not restart the sample on resume. City/hud transitions can
         * mute the already advancing CSND cursor safely. */
        CSND_SetVol(v->channel,CSND_VOL(pause?0.f:v->vol,v->pan),0);
        csndExecCmds(false);
    }
}
static bool launch(Voice *v){
    float vol=v->vol,pan=v->pan;
    if(output==GK_CINE_AUDIO_NDSP){
        ndspChnReset((int)v->channel);
        ndspChnSetInterp((int)v->channel,NDSP_INTERP_LINEAR);
        ndspChnSetRate((int)v->channel,(float)v->rate);
        ndspChnSetFormat((int)v->channel,NDSP_FORMAT_MONO_PCM16);
        float mix[12]={vol*(pan>0?1.f-pan:1.f),vol*(pan<0?1.f+pan:1.f)};
        ndspChnSetMix((int)v->channel,mix);
        memset(v->wave,0,sizeof v->wave);
        unsigned split=v->repeat&&v->loop_sample?1u:0u;
        if(split){
            v->wave[0].data_vaddr=v->pcm;
            v->wave[0].nsamples=v->loop_sample;
        }
        v->wave[split].data_vaddr=v->pcm+(v->repeat?v->loop_sample:0u);
        v->wave[split].nsamples=v->count-(v->repeat?v->loop_sample:0u);
        v->wave[split].looping=v->repeat;
        DSP_FlushDataCache(v->pcm,(uint32_t)(sizeof(*v->pcm)*v->count));
        ndspChnWaveBufAdd((int)v->channel,v->wave);
        if(split)ndspChnWaveBufAdd((int)v->channel,v->wave+1);
    }else if(output==GK_CINE_AUDIO_CSND){
        unsigned bytes=(unsigned)(sizeof(*v->pcm)*v->count);
        CSND_FlushDataCache(v->pcm,bytes);
        uint32_t flags=SOUND_FORMAT_16BIT|SOUND_LINEAR_INTERP|(v->repeat?SOUND_REPEAT:SOUND_ONE_SHOT);
        if(R_FAILED(csndPlaySound((int)v->channel,flags,v->rate,vol,pan,
                                v->pcm,v->pcm+(v->repeat?v->loop_sample:0u),bytes)))return false;
    }else return false;
    v->playing=true;
    if(report_launched++<64u||report_route_cue(v->name))
        gk_logf("SFX service accepted cue=%s id=%lu rate=%u frames=%u loop=%u start=%u channel=%u",
                v->name,(unsigned long)v->id,v->rate,v->count,v->repeat?1u:0u,v->loop_sample,v->channel);
    v->end=now_ms()+250u+1000ull*v->count/v->rate; /* CSND DMA safety margin */
    return true;
}
void gk_native_sfx_pump(void){
    promote_pending();
    if(!output)return;
    const uint64_t now=now_ms();
    for(unsigned i=0;i<N_VOICE;++i){
        Voice *v=voices+i;
        if(!v->id)continue;
        if(!v->playing){if(!v->paused&&now>=v->due&&!launch(v))stop(v);continue;}
        if(!v->repeat&&output==GK_CINE_AUDIO_CSND&&now>=v->end){stop(v);continue;}
        if(!v->repeat&&output==GK_CINE_AUDIO_NDSP&&v->wave[0].status==NDSP_WBUF_DONE){v->playing=false;stop(v);}
    }
}
static bool enqueue(const GkSoundPacket *p,const GkSbkTone *g,uint64_t due,unsigned bank){
    const unsigned max=g->repeat?MAX_LOOP_SAMPLE:MAX_SAMPLE;
    if(!g->blocks||g->blocks>max/28u||(g->repeat&&g->loop_block>=g->blocks))return false;
    float vol,pan;
    shape(p,g,&vol,&pan);
    if(vol<=0.f)return false;
    const unsigned rate=rate_of(p,g);
    if(!rate)return false;
    if(!output)output=gk_cinema_voice_share_device(&cinema_reserved);
    if(!output)return false;
    const size_t sz=28u*g->blocks*sizeof(int16_t);
    for(unsigned i=g->repeat?N_ONESHOT:0;i<(g->repeat?N_VOICE:(water_cue(p->name)?N_WATER_VOICE:N_ONESHOT));++i){
        Voice *v=voices+i;
        if(v->id)continue;
        const int channel=reserve_channel(i);
        if(channel<0)return false;
        if(sz>v->alloc_sz){
            if(v->pcm)linearFree(v->pcm);
            v->pcm=linearAlloc(sz);
            v->alloc_sz=v->pcm?sz:0;
            if(!v->pcm)return false;
        }
        struct cinema_vag_history h={0};
        for(unsigned b=0;b<g->blocks;++b)
            if(!cinema_vag_decode(&h,g->adpcm+16u*b,v->pcm+28u*b))return false;
        v->id=p->id;v->channel=(unsigned)channel;v->count=g->blocks*28u;v->rate=rate;
        v->due=due;v->vol=vol;v->pan=pan;v->repeat=g->repeat;
        v->loop_sample=g->repeat?g->loop_block*28u:0u;
        v->group=p->group;v->bank=bank;v->model=*g;v->source=*p;
        memcpy(v->name,p->name,strlen(p->name)+1u);
        return true;
    }
    return false;
}
static bool defer_inaudible_loop(const GkSoundPacket *p,const GkSbkTone *g,uint64_t due,unsigned bank){
    if(!g->repeat||!g->blocks||g->blocks>MAX_LOOP_SAMPLE/28u||g->loop_block>=g->blocks)return false;
    float gain,pan;
    shape(p,g,&gain,&pan);
    if(gain>0.f)return false;
    for(unsigned i=0;i<N_PENDING_LOOP;++i)if(!pending_loops[i].source.id){
        pending_loops[i]=(PendingLoop){.source=*p,.tone=*g,.due=due,.bank=bank};
        return true;
    }
    return false;
}
static void promote_pending(void){
    const bool refresh=pending_dirty;
    pending_dirty=false;
    const uint64_t now=now_ms();
    for(unsigned i=0;i<N_PENDING;++i){
        PendingLoop *p=pending_loops+i;
        if(!p->source.id||p->paused)continue;
        if(p->tone.repeat&&!refresh)continue;
        if(!p->tone.repeat&&now<p->due)continue;
        if((!p->tone.repeat&&now-p->due>180u)||enqueue(&p->source,&p->tone,p->due,p->bank))*p=(PendingLoop){0};
    }
}
static void update_source(GkSoundPacket *dest,const GkSoundPacket *p,bool pos,bool volume){
    if(pos)memcpy(dest->pos,p->pos,sizeof p->pos);
    if(volume)dest->volume=p->volume;
}
static void observe_ear(const GkSoundPacket *p,void *unused){
    (void)unused;
    if(p->action==GK_SFX_EAR){
        if(!native_ear)gk_logf("SFX listener first angle=%ld ear=(%ld,%ld,%ld)",(long)p->angle,(long)p->pos[0],(long)p->pos[1],(long)p->pos[2]);
        listener=*p;native_ear=true;
    }
}
static void submit(const GkSoundPacket *p,void *unused){
    (void)unused;
    if(p->action==GK_SFX_PLAY&&!strncmp(p->name,"spool-",6)){
        gk_training_hint_event(p->name+6,p->id,p->action,p->group);return;
    }
    if(p->action==GK_SFX_STOP||p->action==GK_SFX_PAUSE||
       p->action==GK_SFX_GROUP_PAUSE||p->action==GK_SFX_GROUP_STOP||
       (p->action==GK_SFX_PLAY&&(!strcmp(p->name,"b-eco-pickup")||
        !strcmp(p->name,"buzzer-pickup")||!strcmp(p->name,"icrate-nobreak"))))
        gk_training_hint_event(p->name,p->id,p->action,p->group);
    if(p->action==GK_SFX_EAR)return;
    if(p->action==GK_SFX_SET_PARAM){
        const bool pos=(p->mask&GK_SFX_PARAM_TRANS)!=0;
        /* Auto ramps need a timeline and are intentionally left to the
           future mixer; do not substitute an abrupt volume change. */
        const bool volume=(p->mask&(GK_SFX_PARAM_VOLUME|GK_SFX_PARAM_TIME))==GK_SFX_PARAM_VOLUME;
        if(!pos&&!volume)return;
        for(unsigned i=0;i<N_VOICE;++i){
            Voice *v=voices+i;
            if(v->id!=p->id)continue;
            update_source(&v->source,p,pos,volume);
            refresh_gain(v);
        }
        for(unsigned i=0;i<N_PENDING;++i)if(pending_loops[i].source.id==p->id){
            update_source(&pending_loops[i].source,p,pos,volume);
            pending_dirty=true;
        }
        return;
    }
    if(p->action!=GK_SFX_PLAY){
        const bool group=p->action>=GK_SFX_GROUP_PAUSE&&p->action<=GK_SFX_GROUP_CONTINUE;
        for(unsigned i=0;i<N_VOICE;++i){
            Voice *v=voices+i;
            if(!v->id||(group?!(v->group&p->group):v->id!=p->id))continue;
            if(p->action==GK_SFX_STOP||p->action==GK_SFX_GROUP_STOP)stop(v);
            else pause_voice(v,p->action==GK_SFX_PAUSE||p->action==GK_SFX_GROUP_PAUSE);
        }
        for(unsigned i=0;i<N_PENDING;++i){
            PendingLoop *v=pending_loops+i;
            if(!v->source.id||(group?!(v->source.group&p->group):v->source.id!=p->id))continue;
            if(p->action==GK_SFX_STOP||p->action==GK_SFX_GROUP_STOP)*v=(PendingLoop){0};
            else {
                v->paused=(p->action==GK_SFX_PAUSE||p->action==GK_SFX_GROUP_PAUSE);
                if(!v->paused)pending_dirty=true;
            }
        }
        return;
    }
    if(report_rx++<16u)gk_logf("SFX native play name=%s id=%lu",p->name,(unsigned long)p->id);
    bool found=false;
    for(unsigned i=0;i<N_VOICE;++i)if(voices[i].id==p->id){
        Voice *v=voices+i;
        v->source=*p;
        refresh_gain(v);
        found=true;
    }
    for(unsigned i=0;i<N_PENDING;++i)if(pending_loops[i].source.id==p->id){
        pending_loops[i].source=*p;
        pending_dirty=true;
        found=true;
    }
    if(found)return;
    if(!common_checked){common_checked=true;bank_load("COMMON");}
    const Cue *c=lookup(p->name);
    if(!c->count)return;
    /* Do not loop an arbitrary sound or play a partial broken repeat. */
    for(unsigned j=0;j<c->count;++j)if(c->tones[j].repeat&&c->tones[j].loop_block>=c->tones[j].blocks){
        if(report_unsupported++<6u)gk_logf("SFX unsupported original loop envelope: %s",p->name);
        return;
    }
    const uint64_t now=now_ms();
    uint64_t delay=0;unsigned count=0;
    for(unsigned j=0;j<c->count;++j){
        delay+=c->tones[j].delay_ticks;
        const uint64_t due=now+delay*1000u/240u;
        if(water_cue(p->name)&&!c->tones[j].repeat&&due>now){
            for(unsigned k=N_PENDING_LOOP;k<N_PENDING;++k)if(!pending_loops[k].source.id){
                pending_loops[k]=(PendingLoop){.source=*p,.tone=c->tones[j],.due=due,.bank=c->bank};
                ++count;
                break;
            }
            continue;
        }
        if(defer_inaudible_loop(p,c->tones+j,due,c->bank))continue;
        if(enqueue(p,c->tones+j,due,c->bank))++count;
    }
    if(count&&report_play++<34u)gk_logf("SFX original %s id=%lu voices=%u backend=%s",p->name,
                (unsigned long)p->id,count,output==GK_CINE_AUDIO_CSND?"CSND":"NDSP");
}
void gk_native_sfx_player(const void *bytes,size_t len){
    if(!bytes||!len)return;
    const GkSoundPacket old=listener;
    const bool had_ear=native_ear;
    gk_visit_sound_packets(bytes,len,observe_ear,NULL);
    gk_visit_sound_packets(bytes,len,submit,NULL);
    if(native_ear&&(!had_ear||old.angle!=listener.angle||
       memcmp(old.pos,listener.pos,sizeof old.pos)||
       memcmp(old.camera,listener.camera,sizeof old.camera))){
        /* Existing loops follow Jak/the camera even without another PLAY.
           Positional one-shots must follow the same listener updates. */
        for(unsigned i=0;i<N_VOICE;++i)if(voices[i].id&&world_cue(&voices[i].source,&voices[i].model))refresh_gain(voices+i);
        pending_dirty=true;
    }
}
void gk_native_sfx_exit(void){
    for(unsigned i=0;i<N_VOICE;++i){
        stop(voices+i);
        if(voices[i].pcm)linearFree(voices[i].pcm);
        voices[i]=(Voice){0};
    }
    for(unsigned i=0;i<N_BANK;++i){free(banks[i].alloc);banks[i]=(Bank){0};}
    memset(pending_loops,0,sizeof pending_loops);pending_dirty=false;
    output=0;
    native_ear=false;listener=(GkSoundPacket){0};
    common_checked=false;
    clear_cache();
}
#endif /* !JAK_SFX */
