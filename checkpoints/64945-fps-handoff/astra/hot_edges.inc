/* Interruption schedules. No timing. Counterfactual source labels live only
   in this fixture, never in libctru or a game log. */
static unsigned schedule,render_done,transfer_done,seen,stale;
static const u8 seq[][5]={
    {2,3,0,5,4}, /* both LCD counters before even the clear */
    {0,2,3,5,4}, /* before render */
    {0,5,2,3,4}, /* after render, before PPF */
    {0,5,4,2,3}, /* queue and publication earlier than both VBlanks */
    {2,3,0,5,4}, /* indistinguishable late same-type PPF */
    {2,3,0,6,5}  /* hypothetical foreign DMA advances the SDK queue */
};
GSPGPU_Event __wrap_gspWaitForAnyEvent(void){
    CHECK(waits<10);
    unsigned e=seq[waits>=5?1:schedule][waits%5];++waits;
    if(waits<=5){
        seen=seen*8+e;
        if(e==5)render_done=1;
        if(e==4&&schedule!=4)transfer_done=1;
        if((e==4&&schedule==4)||e==6)stale=1;
    }
    gxCmdQueueInterrupt(e);
    if(cb[e])cb[e](0);
    return e;
}

