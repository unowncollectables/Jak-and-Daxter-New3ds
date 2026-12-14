/* Original D2 facial vertices. Apply authored bind-space frames to the
 * actual MERC bucket permutation before the existing original-pose skin pass.
 * The four private J3BF tracks already belong to the checked 64864 inputs;
 * no original data or manually animated mouth is embedded in this source. */
enum { SOURCE_FACE_ACTORS=5, SOURCE_FACE_START=356, SOURCE_FACE_FRAMES=119 };
typedef struct {
    float *position_owner;
    float *frames,*base;
    uint32_t *packed_slot;
    unsigned count,last;
    bool active;
} SourceFaceTrack;
static SourceFaceTrack source_face_tracks[SOURCE_FACE_ACTORS];

static void source_face_drop(unsigned slot,Char *ch)
{
    SourceFaceTrack *a=source_face_tracks+slot;
    if(a->active&&ch&&ch->layout.pos==a->position_owner){
        for(unsigned j=0;j<a->count;++j)
            memcpy(ch->layout.pos+3u*a->packed_slot[j],a->base+3u*j,3*sizeof(float));
        ch->skinned_once=false;
    }
    free(a->frames);free(a->base);free(a->packed_slot);
    memset(a,0,sizeof *a);
}
static void source_face_reset_scene(void)
{
    for(unsigned i=0;i<SOURCE_FACE_ACTORS;++i)source_face_drop(i,NULL);
}

static bool source_face_load(unsigned slot,Char *ch,const char *name,
                             unsigned first,unsigned duration)
{
    source_face_drop(slot,ch);
    SourceFaceTrack *a=source_face_tracks+slot;
    static const struct {const char *actor,*model;unsigned verts,edited;} pins[]={
        {"eichar","eichar-lod0",3328,578},
        {"sidekick","sidekick-lod0",1311,311},
        {"sage","sage-lod0",4153,434},
        {"assistant","assistant-lod0",3981,644}
    };
    unsigned known=0;
    while(known<sizeof pins/sizeof pins[0]&&strcmp(name,pins[known].actor))++known;
    if(known==sizeof pins/sizeof pins[0]||!ch->loaded||!ch->layout.pos||!ch->layout.perm||
       (unsigned)ch->layout.n!=ch->vcount||strcmp(ch->name,pins[known].model)||
       ch->vcount!=pins[known].verts||first!=SOURCE_FACE_START||duration!=SOURCE_FACE_FRAMES)
        return false;
    char path[96];
    snprintf(path,sizeof path,"sdmc:/jak3ds/%s-d2-3.j3bf",name);
    FILE *f=fopen(path,"rb");
    if(!f)return false;
    uint8_t header[56];
    const unsigned n=pins[known].edited,total=n*duration*3u;
    bool ok=fread(header,sizeof header,1,f)==1&&!memcmp(header,"J3BF",4)&&
        rd32(header+4)==1u&&rd32(header+8)==first&&rd32(header+12)==duration&&
        rd32(header+16)==ch->vcount&&rd32(header+20)==n;
    const int *perm=ch->layout.perm;
    unsigned *inverse=ok?malloc(ch->vcount*sizeof *inverse):NULL;
    a->packed_slot=ok?malloc(n*sizeof *a->packed_slot):NULL;
    a->frames=ok?malloc(total*sizeof *a->frames):NULL;
    a->base=ok?malloc(n*3u*sizeof *a->base):NULL;
    ok=ok&&inverse&&a->packed_slot&&a->frames&&a->base;
    if(ok)for(unsigned j=0;j<ch->vcount;++j){
        inverse[j]=UINT32_MAX;
    }
    if(ok)for(unsigned j=0;j<ch->vcount;++j){
        if(perm[j]<0||(unsigned)perm[j]>=ch->vcount||inverse[perm[j]]!=UINT32_MAX){ok=false;break;}
        inverse[perm[j]]=j;
    }
    unsigned prior=0;
    if(ok)for(unsigned j=0;j<n;++j){
        uint32_t i;
        if(fread(&i,4,1,f)!=1||i>=ch->vcount||(j&&i<=prior)){ok=false;break;}
        prior=i;
        a->packed_slot[j]=inverse[i];
        memcpy(a->base+3u*j,ch->layout.pos+3u*inverse[i],3*sizeof(float));
    }
    if(ok)ok=fread(a->frames,sizeof *a->frames,total,f)==total&&fgetc(f)==EOF&&!ferror(f);
    fclose(f);free(inverse);
    if(ok)for(unsigned j=0;j<total;++j)if(!isfinite(a->frames[j])||fabsf(a->frames[j])>100.f){ok=false;break;}
    if(!ok){source_face_drop(slot,NULL);return false;}
    a->position_owner=ch->layout.pos;
    a->count=n;a->last=UINT32_MAX;a->active=true;
    gk_logf("SOURCE original D2 face track %s admitted: %u authored vertices at artist %u",name,n,first);
    return true;
}
static void source_face_frame(unsigned slot,Char *ch,unsigned artist)
{
    SourceFaceTrack *a=source_face_tracks+slot;
    if(!a->active||a->position_owner!=ch->layout.pos||artist<SOURCE_FACE_START||
       artist>=SOURCE_FACE_START+SOURCE_FACE_FRAMES||artist==a->last)return;
    const float *f=a->frames+(artist-SOURCE_FACE_START)*a->count*3u;
    for(unsigned j=0;j<a->count;++j)
        memcpy(ch->layout.pos+3u*a->packed_slot[j],f+3u*j,3*sizeof(float));
    a->last=artist;ch->skinned_once=false;
}
