            if(!skip){
                /* Offline-only extension. Test exact indexed triangles at unresolved
                   ends, stopping at the first survivor or at the per-draw bound. */
                const unsigned count=b->count/3;
                for(unsigned z=0;z<count;z++){
                    if(!remaining){++exhausted;break;}
                    --remaining;++checked_tri;
                    const unsigned at=b->start+(side?count-1-z:z)*3;
                    unsigned common=mask;
                    for(unsigned p=0;p<3&&common;p++){
                        const unsigned ix=ch->indices[at+p];
                        if(ix>=ch->vcount)return false;
                        const float *pos=ch->verts[ix].position;
                        for(unsigned todo=common;todo;todo&=todo-1){
                            unsigned k=(unsigned)__builtin_ctz(todo);
                            if(!(source_clip_xyw_dot(planes->rows[k],pos[0],pos[1],pos[2])>tolerance[k]))
                                common&=~(1u<<k);
                        }
                    }
                    if(!common)break;
                    edge[side]+=3;
                }
                if(edge[side]<b->count)break;
                edge[side]=0;
            }
