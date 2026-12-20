/* Check the actual camera ray solver and the data it reads. */
static u8 pristine[16<<20];
static SourceTrainingViewBatch saved[12000];
static unsigned ends[sizeof(source_training_view_chunk_end)/sizeof(unsigned)];
static float rays[64][3];
static int collision_test(bool after){
    CHECK(source_training_view_count==7377 && geom_size<=sizeof pristine);
    size_t bytes=source_training_view_count*sizeof(*saved);
    if(!after){
        memcpy(pristine,geom,geom_size);
        memcpy(saved,source_training_view_batches,bytes);
        memcpy(ends,source_training_view_chunk_end,sizeof ends);
    }else{
        CHECK(!memcmp(pristine,geom,geom_size));
        CHECK(!memcmp(saved,source_training_view_batches,bytes));
        CHECK(!memcmp(ends,source_training_view_chunk_end,sizeof ends));
    }
    unsigned hits=0;
    for(unsigned i=0;i<64;i++){
        const SourceTrainingViewBatch *b=saved+i*113;
        const j3d_chunk *ch=chunks+b->chunk;
        const u16 *ix=ch->indices+b->start;
        float *p=ch->verts[ix[0]].position,*q=ch->verts[ix[1]].position,*r=ch->verts[ix[2]].position;
        float a[3],d[3],norm[3],eye[3],focus[3],old[3];
        for(unsigned j=0;j<3;j++){a[j]=q[j]-p[j];d[j]=r[j]-p[j];}
        gkt_cross(norm,a,d);
        float scale=5.f/fmaxf(1.e-8f,sqrtf(gkt_dot(norm,norm)));
        for(unsigned j=0;j<3;j++){
            float mid=(p[j]+q[j]+r[j])/3.f;
            eye[j]=old[j]=mid+norm[j]*scale;focus[j]=mid-norm[j]*scale;
        }
        source_training_camera_clip_uncached(eye,focus);
        if(memcmp(eye,old,sizeof eye))hits++;
        if(after){CHECK(!memcmp(eye,rays[i],sizeof eye));}
        else memcpy(rays[i],eye,sizeof eye);
    }
    CHECK(hits>=48);
    return 0;
}
static int fallback_test(void){
    C3D_Mtx clip; SourceRangePlanes planes; TrimPlan p;
    Mtx_Multiply(&clip,&projection,&modelView);
    source_range_planes_bind(&planes,&clip);
    for(unsigned c=1;c<50;c++)for(unsigned d=0;d<chunks[c].dcount;d++){
        if(!trim_plan(c,d,&clip,&planes,&p))continue;
        SourceTrainingViewBatch *buf0=source_training_view_batches;
        source_training_view_batches=NULL;
        CHECK(!trim_plan(c,d,&clip,&planes,&p)&&!p.count);
        source_training_view_batches=buf0;
        unsigned end=source_training_view_chunk_end[c];
        source_training_view_chunk_end[c]=source_training_view_count+1;
        CHECK(!trim_plan(c,d,&clip,&planes,&p)&&!p.count);
        source_training_view_chunk_end[c]=end;
        unsigned k=source_training_view_chunk_end[c-1];
        while(k<end&&buf0[k].start!=chunks[c].draws[d].index_start)k++;
        CHECK(k<end);
        SourceTrainingViewBatch save=buf0[k];
        buf0[k].chunk=0; CHECK(!trim_plan(c,d,&clip,&planes,&p)&&!p.count);buf0[k]=save;
        buf0[k].count--; CHECK(!trim_plan(c,d,&clip,&planes,&p)&&!p.count);buf0[k]=save;
        buf0[k].start++; CHECK(!trim_plan(c,d,&clip,&planes,&p)&&!p.count);buf0[k]=save;
        planes.ready=false;CHECK(!trim_plan(c,d,&clip,&planes,&p)&&!p.count);
        return 0;
    }
    return __LINE__;
}
