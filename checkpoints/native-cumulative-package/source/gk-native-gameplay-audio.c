/* Bounded, original monaural gameplay effects. The cinematic ring owns
 * channel zero / its selected CSND channel and never mixes with this code. */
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

enum { N_BANK=5,N_VOICE=8,N_CACHE=32,MAX_SAMPLE=44100,MAX_BANK=4*1024*1024 };
typedef struct { char name[17];void *alloc;GkSbk data;bool requested; } Bank;
typedef struct { uint32_t id,count,rate; unsigned channel; int16_t *pcm; size_t alloc_sz;
                 uint64_t due,end; float vol,pan; ndspWaveBuf wave; bool playing; } Voice;
typedef struct { char name[17]; GkSbkTone tones[GK_SBK_MAX_TONES]; unsigned count; } Cue;
static Bank banks[N_BANK];
static Voice voices[N_VOICE];
static Cue cached[N_CACHE];
static size_t cursor;
static int output; /* shared NDSP (=1) or CSND (=2), see gk-cinema-voice.h */
static unsigned cinema_reserved;
static GkSoundPacket listener;
static bool native_ear,common_checked;
static unsigned report_play,report_rx,report_unsupported;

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
        if(banks[i].alloc)c->count=gk_sbk_find(&banks[i].data,name,c->tones);
    return c;
}
static void stop(Voice *v){
    if(v->playing&&output==GK_CINE_AUDIO_NDSP)ndspChnWaveBufClear((int)v->channel);
    if(v->playing&&output==GK_CINE_AUDIO_CSND){
        CSND_SetPlayStateR(v->channel,0);
        csndExecCmds(true);
    }
    v->playing=false;v->id=0;v->due=v->end=0;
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
static void shape(const GkSoundPacket *p,const GkSbkTone *g,float *vol,float *pan){
    float gain=limit((float)p->volume/1024.0f,0.0f,1.0f)*
               limit(sbyte(g->tone_gain)/127.0f,0.0f,1.0f)*
               limit(sbyte(g->cue_gain)/127.0f,0.0f,1.0f);
    *pan=0.0f;
    if(native_ear){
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
static bool launch(Voice *v){
    float vol=v->vol,pan=v->pan;
    if(output==GK_CINE_AUDIO_NDSP){
        ndspChnReset((int)v->channel);
        ndspChnSetInterp((int)v->channel,NDSP_INTERP_LINEAR);
        ndspChnSetRate((int)v->channel,(float)v->rate);
        ndspChnSetFormat((int)v->channel,NDSP_FORMAT_MONO_PCM16);
        float mix[12]={vol*(pan>0?1.f-pan:1.f),vol*(pan<0?1.f+pan:1.f)};
        ndspChnSetMix((int)v->channel,mix);
        memset(&v->wave,0,sizeof v->wave);
        v->wave.data_vaddr=v->pcm;
        v->wave.nsamples=v->count;
        DSP_FlushDataCache(v->pcm,(uint32_t)(sizeof(*v->pcm)*v->count));
        ndspChnWaveBufAdd((int)v->channel,&v->wave);
    }else if(output==GK_CINE_AUDIO_CSND){
        unsigned bytes=(unsigned)(sizeof(*v->pcm)*v->count);
        CSND_FlushDataCache(v->pcm,bytes);
        if(R_FAILED(csndPlaySound((int)v->channel,SOUND_FORMAT_16BIT|SOUND_ONE_SHOT|SOUND_LINEAR_INTERP,
                                v->rate,vol,pan,v->pcm,v->pcm,bytes)))return false;
    }else return false;
    v->playing=true;
    v->end=now_ms()+250u+1000ull*v->count/v->rate; /* CSND DMA safety margin */
    return true;
}
void gk_native_sfx_pump(void){
    if(!output)return;
    const uint64_t now=now_ms();
    for(unsigned i=0;i<N_VOICE;++i){
        Voice *v=voices+i;
        if(!v->id)continue;
        if(!v->playing){if(now>=v->due&&!launch(v))stop(v);continue;}
        if(output==GK_CINE_AUDIO_CSND&&now>=v->end){stop(v);continue;}
        if(output==GK_CINE_AUDIO_NDSP&&v->wave.status==NDSP_WBUF_DONE){v->playing=false;stop(v);}
    }
}
static bool enqueue(const GkSoundPacket *p,const GkSbkTone *g,uint64_t due){
    if(g->repeat||!g->blocks||g->blocks>MAX_SAMPLE/28)return false;
    float vol,pan;
    shape(p,g,&vol,&pan);
    if(vol<=0.f)return false;
    const unsigned rate=rate_of(p,g);
    if(!rate)return false;
    if(!output)output=gk_cinema_voice_share_device(&cinema_reserved);
    if(!output)return false;
    const size_t sz=28u*g->blocks*sizeof(int16_t);
    for(unsigned i=0;i<N_VOICE;++i){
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
        v->due=due;v->vol=vol;v->pan=pan;
        return true;
    }
    return false;
}
static void observe_ear(const GkSoundPacket *p,void *unused){
    (void)unused;
    if(p->action==GK_SFX_EAR){listener=*p;native_ear=true;}
}
static void submit(const GkSoundPacket *p,void *unused){
    (void)unused;
    if(p->action==GK_SFX_EAR)return;
    if(p->action!=GK_SFX_PLAY){
        for(unsigned i=0;i<N_VOICE;++i)if(voices[i].id==p->id){
            Voice *v=voices+i;
            if(p->action==GK_SFX_STOP)stop(v);
            else if(v->playing&&output==GK_CINE_AUDIO_NDSP)
                ndspChnSetPaused((int)v->channel,p->action==GK_SFX_PAUSE);
        }
        return;
    }
    if(report_rx++<16u)gk_logf("SFX native play name=%s id=%lu",p->name,(unsigned long)p->id);
    for(unsigned i=0;i<N_VOICE;++i)if(voices[i].id==p->id)return;
    if(!common_checked){common_checked=true;bank_load("COMMON");}
    const Cue *c=lookup(p->name);
    if(!c->count)return;
    /* This path currently supports one-shot cue grains, never partial
       substitute playback for a looping/scripted cue. */
    for(unsigned j=0;j<c->count;++j)if(c->tones[j].repeat){
        if(report_unsupported++<6u)gk_logf("SFX repeating cue not scheduled: %s",p->name);
        return;
    }
    const uint64_t now=now_ms();
    uint64_t delay=0;unsigned count=0;
    for(unsigned j=0;j<c->count;++j){
        delay+=c->tones[j].delay_ticks;
        if(enqueue(p,c->tones+j,now+delay*1000u/240u))++count;
    }
    if(count&&report_play++<34u)gk_logf("SFX original %s id=%lu voices=%u backend=%s",p->name,
                (unsigned long)p->id,count,output==GK_CINE_AUDIO_CSND?"CSND":"NDSP");
}
void gk_native_sfx_player(const void *bytes,size_t len){
    if(!bytes||!len)return;
    gk_visit_sound_packets(bytes,len,observe_ear,NULL);
    gk_visit_sound_packets(bytes,len,submit,NULL);
}
void gk_native_sfx_exit(void){
    for(unsigned i=0;i<N_VOICE;++i){
        stop(voices+i);
        if(voices[i].pcm)linearFree(voices[i].pcm);
        voices[i]=(Voice){0};
    }
    for(unsigned i=0;i<N_BANK;++i){free(banks[i].alloc);banks[i]=(Bank){0};}
    output=0;
    clear_cache();
}
