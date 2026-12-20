static void io(int id,void*x,unsigned n){
    register int r7 asm("r7")=id;register int r0 asm("r0")=id-3;
    register void *r1 asm("r1")=x;register unsigned r2 asm("r2")=n;
    asm volatile("svc 0":"+r"(r0):"r"(r7),"r"(r1),"r"(r2):"memory");CHECK((unsigned)r0==n);
}
void _start(void){
    io(3,&schedule,4);CHECK(schedule<6);
    q->entries=entries;q->maxEntries=32;__C3D_Context.flags=1;__C3D_Context.base=buf;__C3D_Context.size=1024;
    C3Di_RenderQueueInit();C3D_RenderTargetSetOutput(&t,GFX_TOP,GFX_LEFT,4096);
    s=(FetchLease){.queue=q,.entries=entries,.epoch=7,.owner=19,.copy=dst};
    CHECK(fetch_begin(&s,C3D_FrameBegin(0),q,entries,7));
    CHECK(fetch_reference(&s,dst,19));send_frame();CHECK(fetch_detach(&s,19));
    /* Existing transition edge. No test frees anything at the unsafe point. */
    C3D_FrameSync();
    unsigned r[]={schedule,waits,q->lastEntry,render_done,transfer_done,swaps,0,0,0,0};
    CHECK(!fetch_take(&s,19,true));
    if(schedule!=3){
        CHECK(!C3D_FrameBegin(C3D_FRAME_NONBLOCK)&&r[1]==waits);
        CHECK(!fetch_begin(&s,false,q,entries,7)&&!fetch_take(&s,19,true));
    }
    /* Only exercise a later successful Begin when pairing it with a real End. */
    bool acquired=C3D_FrameBegin(0);
    CHECK(acquired&&waits==5&&swaps==1);
    r[6]=seen;r[7]=acquired;r[8]=transfer_done;r[9]=stale;
    FetchLease lost=s;
    CHECK(!fetch_begin(&lost,acquired,q,entries,8)&&!fetch_take(&lost,19,true));
    CHECK(fetch_begin(&s,acquired,q,entries,7)&&!fetch_take(&s,19,false));
    if(!stale){CHECK(fetch_take(&s,19,true)==dst);}
    /* No release for modelled contamination. Library could not see the labels. */
    send_frame();CHECK(gxCmdQueueWait(q,-1)&&waits==10&&swaps==2&&!errors&&!lock);
    io(4,r,sizeof r);quit(0);
}
