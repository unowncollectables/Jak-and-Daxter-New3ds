#include "gk-cinema-voice.h"
#include "gk-cinema-vag.h"
#include "gklite.h"
#include <3ds.h>
#include <limits.h>

/* Loading can outlast a frame, especially during the original B scene.
 * Keep 1.792 seconds queued on NDSP and 9.557 seconds in the fallback
 * CSND ring at 48 kHz, compared with 1.195 and 4.779 seconds before. */
enum { VOICE_CHANNEL=0, VOICE_BUFFERS=24, BLOCKS=128, PCM_SAMPLES=28*BLOCKS,
       CSND_RING=PCM_SAMPLES*128 };
enum { AUDIO_NONE=GK_CINE_AUDIO_NONE, AUDIO_NDSP=GK_CINE_AUDIO_NDSP, AUDIO_CSND=GK_CINE_AUDIO_CSND };
static struct {
    FILE *file;
    int16_t *samples;
    struct cinema_vag_history history;
    ndspWaveBuf wave[VOICE_BUFFERS];
    uint32_t start[VOICE_BUFFERS], tail[VOICE_BUFFERS];
    uint8_t compressed[16*BLOCKS];
    uint32_t bytes_left, rate, queued, complete, pos;
    uint64_t end_tick;
    uint64_t cs_tick, load_service_tick;
    uint32_t cs_written, cs_total;
    unsigned backend, cs_channel;
    bool active, failed, cs_playing, ndsp_underrun_reported, pending;
} voice;

static bool guide_owned;
static float guide_gain;
static float movie_gain=0.78f;
static void stop_ring(void)
{
    if(!voice.cs_playing)return;
    CSND_SetPlayStateR(voice.cs_channel,0);
    csndExecCmds(true);
    voice.cs_playing=false;
}

void gk_cinema_voice_stop(void)
{
    guide_owned=false;
    if(voice.file)fclose(voice.file);
    voice.file=NULL;
    if(voice.backend==AUDIO_NDSP&&voice.active)ndspChnWaveBufClear(VOICE_CHANNEL);
    if(voice.backend==AUDIO_CSND)stop_ring();
    voice.active=false;
    voice.pending=false;
    voice.bytes_left=0;
}

void gk_cinema_voice_exit(void)
{
    gk_cinema_voice_stop();
    if(voice.backend==AUDIO_NDSP)ndspExit();
    if(voice.backend==AUDIO_CSND)csndExit();
    voice.backend=AUDIO_NONE;
    if(voice.samples)linearFree(voice.samples);
    voice.samples=NULL;
}

void gk_cinema_voice_volume(float gain)
{
    movie_gain=gain<0.f?0.f:gain>1.f?1.f:gain;
    if(!voice.active||guide_owned||guide_gain==movie_gain)return;
    guide_gain=movie_gain;
    if(voice.backend==AUDIO_NDSP){
        float mix[12]={guide_gain,guide_gain};
        ndspChnSetMix(VOICE_CHANNEL,mix);
    }else if(voice.cs_playing){
        CSND_SetVol(voice.cs_channel,CSND_VOL(guide_gain,0.f),0);
        csndExecCmds(false);
    }
}

static bool voice_setup(void)
{
    if(voice.backend!=AUDIO_NONE)return true;
    if(voice.failed)return false;
    if(R_SUCCEEDED(ndspInit())) {
        voice.samples=linearAlloc(VOICE_BUFFERS*PCM_SAMPLES*sizeof(*voice.samples));
        if(voice.samples) {
            voice.backend=AUDIO_NDSP;
            ndspSetOutputMode(NDSP_OUTPUT_STEREO);
            return true;
        }
        ndspExit();
    }
    if(R_SUCCEEDED(csndInit())) {
        for(unsigned ch=0;ch<CSND_NUM_CHANNELS;++ch)if((csndChannels&(1u<<ch))!=0) {
            voice.samples=linearAlloc(CSND_RING*sizeof(*voice.samples));
            if(voice.samples) {
                voice.backend=AUDIO_CSND;
                voice.cs_channel=ch;
                return true;
            }
            break;
        }
        csndExit();
    }
    voice.failed=true;
    gk_logf("CINE VOICE audio service unavailable; animation clock only");
    return false;
}

int gk_cinema_voice_share_device(unsigned *exclusive_csnd)
{
    if(!exclusive_csnd||!voice_setup())return GK_CINE_AUDIO_NONE;
    *exclusive_csnd=voice.cs_channel;
    return (int)voice.backend;
}

/* A block may only be rewritten after the looping DMA cursor has passed it.
 * The spare block leaves one hardware update of slack on the trailing edge. */
static unsigned fill_pcm(int16_t *dst)
{
    unsigned blocks=voice.bytes_left/16, decoded=0;
    if(blocks>BLOCKS)blocks=BLOCKS;
    if(blocks&&fread(voice.compressed,16,blocks,voice.file)!=blocks) {
        voice.bytes_left=0;
        gk_logf("CINE VOICE truncated data; ending at verified samples");
    } else if(blocks) {
        for(;decoded<blocks;++decoded)
            if(!cinema_vag_decode(&voice.history,voice.compressed+16*decoded,dst+28*decoded))
                break;
        voice.bytes_left-=16*blocks;
        if(decoded!=blocks) {
            voice.bytes_left=0;
            gk_logf("CINE VOICE unsupported ADPCM block; ending at verified samples");
        }
    }
    if(!voice.bytes_left&&voice.file) {
        fclose(voice.file);voice.file=NULL;
        const uint32_t last=voice.queued+28*decoded;
        if(last<voice.cs_total)voice.cs_total=last;
    }
    if(decoded<BLOCKS)memset(dst+28*decoded,0,(PCM_SAMPLES-28*decoded)*sizeof *dst);
    voice.queued+=28*decoded;
    return decoded*28;
}

static void ring_write_one(void)
{
    int16_t *dst=voice.samples+voice.cs_written%CSND_RING;
    fill_pcm(dst);
    CSND_FlushDataCache(dst,PCM_SAMPLES*sizeof *dst);
    voice.cs_written+=PCM_SAMPLES;
}

static uint32_t ring_cursor(void)
{
    const uint64_t delta=svcGetSystemTick()-voice.cs_tick;
    /* The CSND divider uses 1/4 of the ARM11 source clock. */
    const uint64_t now=delta/(4u*CSND_TIMER(voice.rate));
    return now>UINT32_MAX?UINT32_MAX:(uint32_t)now;
}

static bool start_csnd_ring(void)
{
    const uint32_t flags=SOUND_FORMAT_16BIT|SOUND_REPEAT|SOUND_LINEAR_INTERP;
    Result rc=csndPlaySound(voice.cs_channel,flags,voice.rate,guide_gain,0.f,
                           voice.samples,voice.samples,CSND_RING*sizeof(*voice.samples));
    voice.cs_tick=svcGetSystemTick();
    if(R_FAILED(rc)){
        gk_logf("CINE VOICE CSND play failed rc=%lx",(unsigned long)(uint32_t)rc);
        gk_cinema_voice_stop();
        return false;
    }
    voice.cs_playing=true;
    return true;
}

static void voice_start_impl(FILE *file,const char *stem,bool deferred,float gain)
{
    gk_cinema_voice_stop();
    if(!file)return;
    guide_gain=gain;
    uint8_t hdr[48];
    uint32_t bytes,rate;
    /* a file of its own, or one voice inside the disc's VAGWAD */
    const long at=ftell(file);
    if(at<0||fread(hdr,1,sizeof(hdr),file)!=sizeof(hdr)||!cinema_vag_header(hdr,&bytes,&rate)||
       fseek(file,0,SEEK_END)||(at?ftell(file)<at+(long)(48+bytes):ftell(file)!=(long)(48+bytes))||
       fseek(file,at+48,SEEK_SET)) {
        fclose(file);
        gk_logf("CINE VOICE rejected incomplete VAG: %s",stem);
        return;
    }
    if(!voice_setup()){fclose(file);return;}
    if(voice.backend==AUDIO_NDSP) {
        ndspChnReset(VOICE_CHANNEL);
        ndspChnSetPaused(VOICE_CHANNEL,deferred);
        ndspChnSetInterp(VOICE_CHANNEL,NDSP_INTERP_POLYPHASE);
        ndspChnSetRate(VOICE_CHANNEL,(float)rate);
        ndspChnSetFormat(VOICE_CHANNEL,NDSP_FORMAT_MONO_PCM16);
        float mix[12]={guide_gain,guide_gain};
        ndspChnSetMix(VOICE_CHANNEL,mix);
    }
    memset(voice.wave,0,sizeof voice.wave);
    memset(voice.start,0,sizeof voice.start);
    memset(voice.tail,0,sizeof voice.tail);
    voice.history=(struct cinema_vag_history){0};
    voice.file=file;
    voice.bytes_left=bytes;
    voice.queued=voice.complete=voice.pos=0;
    voice.end_tick=0;
    voice.load_service_tick=0;
    voice.rate=rate;
    voice.active=true;
    voice.pending=deferred;
    voice.ndsp_underrun_reported=false;
    voice.cs_total=(bytes/16)*28;
    voice.cs_written=0;
    gk_logf("CINE VOICE original %s backend=%s rate=%lu samples=%lu",stem,
            voice.backend==AUDIO_CSND?"CSND":"NDSP",(unsigned long)rate,
            (unsigned long)voice.cs_total);
    if(voice.backend==AUDIO_CSND) {
        while(voice.cs_written<CSND_RING)ring_write_one();
        if(!deferred)(void)start_csnd_ring();
    } else gk_cinema_voice_pump();
}

void gk_cinema_voice_start(FILE *file,const char *stem)
{
    voice_start_impl(file,stem,false,movie_gain);
}

/* An ordinary movie start/stop revokes guide ownership first. A delayed
 * hint cleanup must never stop the new owner of this shared voice lane. */
bool gk_guide_voice_available(void){return !voice.active&&!voice.pending&&!voice.failed;}
bool gk_guide_voice_start(FILE *file,const char *stem,float gain)
{
    if(!file)return false;
    if(voice.active||voice.pending||!(gain>0.f&&gain<=1.f)){fclose(file);return false;}
    voice_start_impl(file,stem,false,gain);
    guide_owned=voice.active&&!voice.pending&&voice.cs_total!=0;
    if(!guide_owned&&voice.active)gk_cinema_voice_stop();
    return guide_owned;
}
void gk_guide_voice_stop(void)
{
    if(guide_owned)gk_cinema_voice_stop();
}
bool gk_guide_voice_clock(uint32_t *ticks)
{
    if(!guide_owned||!voice.active||voice.pending||!ticks)return false;
    if((voice.backend==AUDIO_CSND&&!voice.cs_playing)||!gk_cinema_voice_clock(ticks)||
       (voice.backend==AUDIO_NDSP&&!voice.file&&voice.pos>=voice.cs_total)){
        gk_guide_voice_stop();
        return false;
    }
    return true;
}

void gk_cinema_voice_prepare(FILE *file,const char *stem)
{
    voice_start_impl(file,stem,true,movie_gain);
}

bool gk_cinema_voice_play_prepared(void)
{
    if(!voice.active||!voice.pending)return false;
    voice.pending=false;
    if(voice.backend==AUDIO_CSND)return start_csnd_ring();
    ndspChnSetPaused(VOICE_CHANNEL,false);
    return true;
}

void gk_cinema_voice_pump(void)
{
    if(!voice.active)return;
    if(voice.backend==AUDIO_CSND) {
        if(!voice.cs_playing)return;
        const uint32_t read=ring_cursor();
        if(read>=voice.cs_total) {
            stop_ring();
            gk_logf("CINE VOICE finished samples=%lu",(unsigned long)voice.cs_total);
        } else if(read>=voice.cs_written) {
            stop_ring();
            gk_logf("CINE VOICE CSND underrun at sample=%lu; animation clock continues",
                    (unsigned long)read);
            if(voice.file){fclose(voice.file);voice.file=NULL;}
            voice.bytes_left=0;
        } else {
            uint32_t writable=(read/PCM_SAMPLES)*PCM_SAMPLES;
            if(writable>=PCM_SAMPLES)writable-=PCM_SAMPLES;
            while((uint64_t)voice.cs_written+PCM_SAMPLES<=(uint64_t)writable+CSND_RING)
                ring_write_one();
        }
        return;
    }
    if(!voice.pending&&voice.file&&voice.bytes_left&&voice.queued&&!voice.ndsp_underrun_reported) {
        bool drained=true;
        for(unsigned i=0;i<VOICE_BUFFERS;++i) {
            const unsigned status=voice.wave[i].status;
            if(status!=NDSP_WBUF_FREE&&status!=NDSP_WBUF_DONE){drained=false;break;}
        }
        if(drained) {
            voice.ndsp_underrun_reported=true;
            gk_logf("CINE VOICE NDSP queue drained at sample=%lu; refilling",
                    (unsigned long)voice.queued);
        }
    }
    for(unsigned i=0;i<VOICE_BUFFERS;++i) {
        ndspWaveBuf *buf=&voice.wave[i];
        if(buf->status==NDSP_WBUF_DONE&&voice.tail[i]>voice.complete)
            voice.complete=voice.tail[i];
        if(!voice.file||!voice.bytes_left||
           (buf->status!=NDSP_WBUF_FREE&&buf->status!=NDSP_WBUF_DONE))continue;
        int16_t *dst=voice.samples+i*PCM_SAMPLES;
        const uint32_t first=voice.queued;
        const unsigned count=fill_pcm(dst);
        if(count) {
            memset(buf,0,sizeof *buf);
            buf->data_pcm16=dst;
            buf->nsamples=count;
            voice.start[i]=first;
            voice.tail[i]=voice.queued;
            DSP_FlushDataCache(dst,buf->nsamples*sizeof *dst);
            ndspChnWaveBufAdd(VOICE_CHANNEL,buf);
        }
    }
}
/* The original linker and renderer share the main thread with audio.
 * Service the same stream at safe work boundaries, at most 16x/second;
 * never advance a prepared stream before its first picture. */
void gk_cinema_voice_loading_yield(void)
{
    if(!voice.active||voice.pending||
       (voice.backend==AUDIO_CSND&&!voice.cs_playing))return;
    const uint64_t now=svcGetSystemTick();
    if(voice.load_service_tick&&now-voice.load_service_tick<SYSCLOCK_ARM11/16u)return;
    voice.load_service_tick=now;
    gk_cinema_voice_pump();
}

bool gk_cinema_voice_clock(uint32_t *position)
{
    if(!voice.active||voice.pending||!position)return false;
    if(voice.backend==AUDIO_CSND) {
        const uint64_t now=((uint64_t)ring_cursor()*1024u)/voice.rate;
        *position=now>INT32_MAX?INT32_MAX:(uint32_t)now;
        return true;
    }
    uint32_t samples=voice.complete;
    const uint16_t seq=ndspChnGetWaveBufSeq(VOICE_CHANNEL);
    const uint32_t now=ndspChnGetSamplePos(VOICE_CHANNEL);
    for(unsigned i=0;i<VOICE_BUFFERS;++i) {
        const ndspWaveBuf *b=&voice.wave[i];
        if(b->status==NDSP_WBUF_PLAYING&&b->sequence_id==seq) {
            uint32_t pos=voice.start[i]+(now<b->nsamples?now:b->nsamples);
            if(pos>samples)samples=pos;
        }
    }
    if(samples>voice.pos)voice.pos=samples;
    uint64_t clock=((uint64_t)voice.pos*1024u)/voice.rate;
    if(!voice.file&&voice.pos>=voice.queued) {
        const uint64_t now_tick=svcGetSystemTick();
        if(!voice.end_tick) {
            voice.end_tick=now_tick;
            gk_logf("CINE VOICE finished samples=%lu",(unsigned long)voice.pos);
        }
        clock+=((now_tick-voice.end_tick)*1024u)/SYSCLOCK_ARM11;
    }
    *position=clock>INT32_MAX?INT32_MAX:(uint32_t)clock;
    return true;
}
