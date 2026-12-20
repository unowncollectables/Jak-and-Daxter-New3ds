static bool trim_plan(unsigned c,unsigned d,const C3D_Mtx *clip,
                      const SourceRangePlanes *planes,TrimPlan *out)
{
    out->count=0;
    if(!planes->ready||num_chunks!=51||!c||c>=50||!source_training_view_batches||
       !source_training_view_count||source_training_view_count>12000||
       !source_training_draw_boxes[c]||d>=source_training_draw_count[c]||
       !source_training_boxes[c].ready)return false;
    const j3d_chunk *ch=chunks+c;
    if(!ch->indices||!ch->verts||!ch->draws||d>=ch->dcount)return false;
    const j3d_draw *rd=ch->draws+d;
    const unsigned n=rd->index_count,base=rd->index_start;
    if((rd->flags&~0x00030000u)!=0x34002504u||n<576u||n%3u||
       base>ch->icount||n>ch->icount-base||ch->icount>360000u)return false;
    const SourceTrainingSceneBox *db=source_training_draw_boxes[c]+d;
    if(!db->ready)return false;
    for(unsigned j=0;j<3;j++)
        if(!(db->lo[j]>=-2048.f&&db->lo[j]<=db->hi[j]&&db->hi[j]<=2048.f))return false;
    /* Guard both staged shader arithmetic and the stock XYW epsilon.
       No Z/depth or camera occlusion decision. */
    float tolerance[4];
    const float w0=source_range_corner_dot(clip->r[3],db,planes->w_min);
    const float w1=source_range_corner_dot(clip->r[3],db,planes->w_max);
    if(!isfinite(w0)||!isfinite(w1))return false;
    const float e=.25f+.002f*fmaxf(1.f,fmaxf(fabsf(w0),fabsf(w1)));
    unsigned mask=0;
    for(unsigned k=0;k<4;k++){
        tolerance[k]=e+64.f*planes->guard[k];
        if(source_range_corner_dot(planes->rows[k],db,7u^planes->min_corner[k])>tolerance[k])
            mask|=1u<<k;
    }
    if(!mask)return false;
    unsigned lo=source_training_view_chunk_end[c-1],end=source_training_view_chunk_end[c];
    if(lo>=end||end>source_training_view_count)return false;
    unsigned hi=end;
    while(lo<hi){
        unsigned mid=(lo+hi)/2;
        if(source_training_view_batches[mid].start<base)lo=mid+1;else hi=mid;
    }
#if JAK_GAP_LIMIT==0
    /* Only inspect endpoints. A surviving interval remains one stock draw.
       Validate every batch we would remove against the exact index span. */
    enum { STEP=3*TRAIN_CAMERA_TRI_PER_BATCH };
    unsigned left=0,right=(n+STEP-1)/STEP;
    if(right>end-lo)return false;
    for(unsigned side=0;side<2;++side){
        while(left<right){
            const unsigned k=side?right-1:left,off=k*STEP;
            const SourceTrainingViewBatch *b=source_training_view_batches+lo+k;
            if(b->chunk!=c||b->start!=base+off||b->count!=(n-off<STEP?n-off:STEP))
                return false;
            bool skip=false;
            for(unsigned pending=mask;pending;pending&=pending-1){
                unsigned plane=(unsigned)__builtin_ctz(pending),j=planes->min_corner[plane];
                const float v=source_clip_xyw_dot(planes->rows[plane],
                    j&1?b->max[0]:b->min[0],j&2?b->max[1]:b->min[1],j&4?b->max[2]:b->min[2]);
                if(v>tolerance[plane]){skip=true;break;}
            }
            if(!skip)break;
            if(side)--right;else ++left;
        }
    }
    const unsigned first=left*STEP,stop=right*STEP<n?right*STEP:n;
    if(first>=stop||(!first&&stop==n))return false;
    out->part[0]=(TrimRange){first,stop-first};
    out->count=1;
    return true;
#else

    unsigned start=n,last=0;
    TrimRange holes[GAP_CAP+1]={{0,0}};
    enum { STEP=3*TRAIN_CAMERA_TRI_PER_BATCH };
    for(unsigned off=0;off<n;off+=STEP,lo++){
        if(lo>=end)return false;
        const SourceTrainingViewBatch *b=source_training_view_batches+lo;
        const unsigned count=n-off<STEP?n-off:STEP;
        if(b->chunk!=c||b->start!=base+off||b->count!=count)return false;
        bool skip=false;
        for(unsigned todo=mask;todo;todo&=todo-1){
            const unsigned k=(unsigned)__builtin_ctz(todo),j=planes->min_corner[k];
            const float v=source_clip_xyw_dot(planes->rows[k],
              j&1?b->max[0]:b->min[0],j&2?b->max[1]:b->min[1],j&4?b->max[2]:b->min[2]);
            if(v>tolerance[k]){skip=true;break;}
        }
        if(skip)continue;
        if(start==n)start=off;
        else if(off-last>=3u*JAK_GAP_TRIANGLES){
            TrimRange add={last,off-last};
            for(unsigned i=0;i<GAP_CAP;i++){
                if(add.n>holes[i].n){TrimRange tmp=holes[i];holes[i]=add;add=tmp;}
            }
        }
        last=off+count;
    }
    if(!last||(!start&&last==n&&!holes[0].n))return false;
    /* Emit survivors in index order, retaining any gaps below the budget. */
    for(unsigned i=0;i<GAP_CAP&&holes[i].n;i++){
        unsigned best=i;
        for(unsigned j=i+1;j<GAP_CAP&&holes[j].n;j++)
            if(holes[j].first<holes[best].first)best=j;
        const TrimRange hole=holes[best];holes[best]=holes[i];
        out->part[out->count++]=(TrimRange){start,hole.first-start};
        start=hole.first+hole.n;
    }
    out->part[out->count++]=(TrimRange){start,last-start};
    return true;
#endif
}
