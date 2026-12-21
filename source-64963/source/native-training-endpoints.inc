/* Pure render-only endpoint trimming of immutable native Geyser scenery. */
#if JAK_TRAINING_RANGE_CULL && JAK_TRAINING_RANGE_PLANES && JAK_TERRAIN_SPARSE
static bool source_training_endpoint_plan(unsigned c,unsigned d,const C3D_Mtx *clip,
                      const SourceRangePlanes *planes,TrainingEndpointSpan *out)
{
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
            SourceTrainingSceneBox bound={0};
            for(unsigned axis=0;axis<3;++axis){
                if(!(b->min[axis]>=db->lo[axis]&&b->min[axis]<=b->max[axis]&&
                     b->max[axis]<=db->hi[axis]))return false;
                bound.lo[axis]=b->min[axis];bound.hi[axis]=b->max[axis];
            }
            /* Never omit a batch crossing the near plane, and leave
               headroom for host/staged PICA arithmetic differences. */
            const float batch_w=source_range_corner_dot(clip->r[3],&bound,planes->w_min);
            if(!(batch_w>0.75f))break;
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
    *out=(TrainingEndpointSpan){first,stop-first};
    return true;
}
#endif
