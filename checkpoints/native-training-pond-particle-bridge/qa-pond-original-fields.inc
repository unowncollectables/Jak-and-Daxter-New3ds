/* Live proof of the existing native field initializer, not an emitter.
 * Bound to already authenticated owner/control. Substitute a local RNG
 * only for this synchronous sample; restore both stock entries before
 * resuming ordinary guest execution. */
static uint32_t qa_pond_fixture_rng(void)
{
    return 0x2364d2u;
}
static float qa_pond_f32(uint32_t x)
{
    float f;
    memcpy(&f,&x,sizeof f);
    return f;
}
static void qa_pond_fields(const GkPondSplashAuth *auth,uint32_t launcher,unsigned id)
{
    static uint32_t seen;
    if(id<124u||id>133u||(seen&(1u<<(id-124u))))return;
    const uint32_t x=qa_pond_word(launcher+8);
    const uint32_t init=gk_func_value("sp-init-fields!");
    const uint32_t random_pc=gk_sym_value("pc-rand"), random_vu=gk_sym_value("*_vu-reg-R_*");
    if(!pond_ee_span(auth,x,16u*64u)||!init||!random_pc||random_pc==GK_SYMTAB_OFF||!random_vu)return;
    unsigned prior=0;
    for(unsigned i=0;;++i){
        if(i==64u)return;
        const uint32_t spec=qa_pond_word(x+i*16u);
        const unsigned field=spec&65535u,mode=spec>>16;
        if(field>prior&&field>=52u&&field<=67u)break;
        if(field<=prior||mode>6u)return;
        prior=field;
        if(mode==3u){
            const int delta=(int32_t)qa_pond_word(x+i*16u+4u);
            const unsigned first=field<8u?1u:(field<22u?10u:24u);
            if(delta>=0||delta< -51||(int)field+delta<(int)first)return;
        }
    }
    _Alignas(16) uint32_t misc[16]={0},sprite[16]={0},cpu[32]={0};
    const uintptr_t ee=(uintptr_t)gk_ee_base;
    const void *fn=(const void *)(ee+init);
    const uint32_t tmp_rand=(uint32_t)((uintptr_t)&qa_pond_fixture_rng-ee);
    gk_set_sym_value("pc-rand",tmp_rand);
    gk_set_sym_value("*_vu-reg-R_*",0x3f800000u);
    uint32_t next=gk_call5(fn,gk_ee_base,auth->tracker,GK_SYMTAB_OFF,
        (uint32_t)((uintptr_t)misc-ee),x,0,8,GK_SYMTAB_OFF+8u);
    if(pond_ee_span(auth,next,16u))
        next=gk_call5(fn,gk_ee_base,auth->tracker,GK_SYMTAB_OFF,
           (uint32_t)((uintptr_t)sprite-ee),next,9,22,GK_SYMTAB_OFF+8u);
    if(pond_ee_span(auth,next,16u))
        (void)gk_call5(fn,gk_ee_base,auth->tracker,GK_SYMTAB_OFF,
           (uint32_t)((uintptr_t)cpu-ee),next,23,52,GK_SYMTAB_OFF+8u);
    gk_set_sym_value("*_vu-reg-R_*",random_vu);
    gk_set_sym_value("pc-rand",random_pc);
    seen|=1u<<(id-124u);
    gk_logf("QA POND authored fields launcher=%u tex=%08lx num=%.5f sx=%.4f sy=%.4f alpha=%.4f life=%ld flags=%08lx rng=restored",
        id,(unsigned long)misc[0],qa_pond_f32(misc[5]),qa_pond_f32(sprite[3]),qa_pond_f32(sprite[7]),
        qa_pond_f32(sprite[11]),(long)(int32_t)cpu[22],(unsigned long)cpu[23]);
}
