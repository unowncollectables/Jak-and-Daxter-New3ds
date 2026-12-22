/* Presentation only: the original training entity and original pose own
 * its lifecycle. No automatic opening or collision changes. */
static uint32_t source_iris_level,source_iris_link;
static bool source_iris_ready,source_iris_logged;
static void source_iris_load(void)
{
    source_iris_level=source_iris_link=0;
    source_iris_ready=source_iris_logged=false;
    if(num_chars!=2||MAX_CHARS<3)return;
    Char *door=chars+2;
    memset(door,0,sizeof *door);
    num_chars=3;
    door->name="jng-iris-door-lod0";
    door->attach=-1;door->rate_div=1;door->t_override_on=true;
    door->apply_mtx=true;door->fold_invmain=false;
    mIdent(door->invmain);mIdent(door->attach_off);
    source_iris_ready=
        loadMercFor(door,"sdmc:/jak3ds/jng-iris-door-lod0.j3dm",door->name)&&
        loadAnimFor(door,"sdmc:/jak3ds/jng-iris-door-lod0.j3da","jng-iris-door-idle")&&
        door->frames==6&&door->fps>0.f&&
        source_world_inline_textures("jng-iris-door-lod0.j3dl",door);
}
static bool source_iris_frame(uint32_t level)
{
    if(!source_iris_ready||!source_vs_span(level,284)||
       source_vs_word(level)!=source_lv_symbol("training")||
       source_vs_word(level+16)!=source_lv_symbol("active"))return false;
    const uint32_t arr=source_vs_word(level+280), et=gk_type_offset("entity-actor");
    if(!et||!source_vs_span(arr,12))return false;
    const uint32_t n=source_vs_word(arr);
    if(!n||n>2048||!source_vs_span(arr,12u+64u*n))return false;
    if(source_iris_level!=level||source_iris_link<arr+12u||
       source_iris_link>=arr+12u+64u*n||
       source_vs_word(source_iris_link+60)!=20713u){
        source_iris_link=0;source_iris_level=level;
        for(uint32_t i=0;i<n;++i){
            const uint32_t l=arr+12u+i*64u;
            if(source_vs_word(l+60)==20713u){source_iris_link=l;break;}
        }
    }
    if(!source_iris_link)return false;
    const uint32_t link=source_iris_link,ent=source_vs_word(link+8),p=source_vs_word(link+12);
    const uint32_t kind=gk_type_offset("tra-iris-door"), drawt=gk_type_offset("draw-control"),
                   jointt=gk_type_offset("joint-control"), animt=gk_type_offset("art-joint-anim"),
                   str=gk_type_offset("string");
    if(!kind||!drawt||!jointt||!animt||!str||!source_vs_span(ent,56)||
       source_vs_word(ent-4)!=et||source_vs_word(ent+20)!=link||
       source_vs_word(ent+44)!=20713u||source_vs_word(ent+52)!=kind||
       source_vs_word(link+16)!=level||!source_vs_span(p,124)||
       source_vs_word(p-4)!=kind||!source_vs_word(p+36)||source_vs_word(p+48)!=ent)return false;
    const uint32_t draw=source_vs_word(p+116),skel=source_vs_word(p+120);
    if(!source_vs_span(draw,4)||source_vs_word(draw-4)!=drawt||
       !source_vs_span(skel,16)||source_vs_word(skel-4)!=jointt)return false;
    if(source_vs_word(draw)&2u)return false; /* native draw-status hidden */
    const uint32_t ch=source_vs_word(skel+12),art=source_vs_word(ch+12),name=source_vs_word(art+4);
    if(!source_vs_span(ch,20)||!source_vs_span(art,8)||source_vs_word(art-4)!=animt||
       !source_vs_span(name,23)||source_vs_word(name-4)!=str||source_vs_word(name)!=18u||
       memcmp(gk_ee_base+name+4,"jng-iris-door-idle",19))return false;
    float f,trans[3],q[4];
    const uint32_t v=source_vs_word(ch+16),root=source_vs_word(p+108);
    memcpy(&f,&v,4);
    if(!isfinite(f)||f<-.01f||f>5.01f||!source_vs_span(root,44)||
       !source_vs_vector(root+12,trans))return false;
    memcpy(q,gk_ee_base+root+28,sizeof q);
    const float norm=q[0]*q[0]+q[1]*q[1]+q[2]*q[2]+q[3]*q[3];
    if(!(norm>.85f&&norm<1.15f)||fabsf(q[0])>.01f||fabsf(q[2])>.01f)return false;
    Char *door=chars+2;
    for(unsigned i=0;i<3;++i)door->pos3[i]=trans[i]/4096.f;
    door->yaw=atan2f(2.f*q[3]*q[1],1.f-2.f*q[1]*q[1]);
    door->t_override=fmaxf(0.f,fminf(5.f,f))/door->fps;
    if(!source_iris_logged){
        source_iris_logged=true;
        gk_logf("SOURCE original Geyser iris bound to native entity 20713 artist %.3f",
                (double)f);
    }
    return true;
}
