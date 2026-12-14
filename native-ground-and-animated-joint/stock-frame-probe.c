/* Private QA only. Capture the original game data before either contact
 * dispatch mutates the list. No events emitted and no guest memory written. */
#include "gklite.h"
#include <stdint.h>
#include <string.h>

static bool span(uint32_t p,uint32_t size)
{
    return gk_ee_base&&p>=0x10000u&&!(p&3u)&&size<=GK_EE_SIZE&&p<=GK_EE_SIZE-size;
}
static uint32_t rd(uint32_t p)
{
    uint32_t x=0;
    if(span(p,4))memcpy(&x,gk_ee_base+p,4);
    return x;
}
static uint32_t symbol(const char *s)
{
    const int64_t i=gk_sym_index(s);
    return i<0?0u:GK_SYMTAB_OFF+(GK_SYM_RESERVED+(uint32_t)i)*GK_SYM_SLOT;
}
static uint32_t actor_id(uint32_t proc)
{
    if(!span(proc,52))return 0u;
    const uint32_t ent=rd(proc+48);
    if(!span(ent,52)||rd(ent-4)!=gk_type_offset("entity-actor"))return 0u;
    return rd(ent+44);
}
static uint32_t target_root(uint32_t t)
{
    const uint32_t target_type=gk_type_offset("target");
    if(!target_type||!span(t,476)||t!=gk_sym_value("*target*")||
       rd(t-4)!=target_type)return 0u;
    const uint32_t l=rd(t+472);
    if(!span(l,24)||rd(l)!=symbol("training")||rd(l+16)!=symbol("active"))return 0u;
    return rd(t+108);
}
static bool attack_state(uint32_t s)
{
    if(!span(s,32))return false;
    return s==gk_sym_value("target-running-attack")||s==gk_sym_value("target-attack")||
           s==gk_sym_value("target-attack-air")||s==gk_sym_value("target-attack-uppercut")||
           s==gk_sym_value("target-attack-dive");
}
void qa_training_crate_touch(uint32_t list);
void qa_training_crate_attack(uint32_t recipient,uint32_t entry,uint32_t from);
void qa_training_crate_touch(uint32_t list)
{
    static unsigned n;
    const uint32_t pp=gk_sym_value("*target*"),root=target_root(pp);
    if(n>=120u||!span(root,272)||!attack_state(rd(pp+52))||list!=gk_sym_value("*touching-list*"))return;
    const uint32_t ct=rd(list),stone=rd(root+264),motion=rd(root+268);
    if(ct>128u||!span(list,8u+ct*16u))return;
    unsigned target_pairs=0,authored_crate_pairs=0;
    for(uint32_t i=0;i<ct;++i){
        const uint32_t e=list+8u+16u*i,a=rd(e),b=rd(e+4);
        if(a!=root&&b!=root)continue;
        ++target_pairs;
        const uint32_t other=a==root?b:a;
        if(!span(other,140))continue;
        const uint32_t proc=rd(other+136), aid=actor_id(proc);
        if(!aid)continue;
        if(aid==17623u||aid==17622u||aid==17627u)++authored_crate_pairs;
        const uint32_t h=rd(e+12);
        gk_logf("QA TRAINING CONTACT aid=%lu shape=%lx proc=%lx head=%lx p1=%lx p2=%lx pat1=%lx pat2=%lx",
                (unsigned long)aid,(unsigned long)other,(unsigned long)proc,(unsigned long)h,
                (unsigned long)rd(h+16u),(unsigned long)rd(h+128u),
                (unsigned long)rd(h+112u),(unsigned long)rd(h+224u));
    }
    if(n<14u||target_pairs||(n%8u)==0u)
        gk_logf("QA TRAINING CONTACT totals slot=%u raw=%lu target=%u authored-crates=%u state=%lx motion=%lx ground=%lx",
                n,(unsigned long)ct,target_pairs,authored_crate_pairs,(unsigned long)rd(pp+52),
                (unsigned long)motion,(unsigned long)stone);
    ++n;
}
void qa_training_crate_attack(uint32_t recipient,uint32_t entry,uint32_t from)
{
    static unsigned n;
    const uint32_t root=target_root(from);
    if(n++>=96u||!span(root,272))return;
    const uint32_t a=rd(entry),b=rd(entry+4);
    gk_logf("QA TRAINING ATTACK sent aid=%lu receiver=%lx entry=%lx pair=%lx/%lx ground=%lx motion=%lx",
            (unsigned long)actor_id(recipient),(unsigned long)recipient,(unsigned long)entry,
            (unsigned long)a,(unsigned long)b,(unsigned long)rd(root+264),(unsigned long)rd(root+268));
}

void qa_training_unsupported_fg_primitive(uint32_t prim,uint32_t method);
void qa_training_unsupported_fg_primitive(uint32_t prim,uint32_t method)
{
    static struct {uint32_t key,aid,role,method;} seen[48];
    static unsigned used;
    if(used>=sizeof seen/sizeof *seen||(method!=12u&&method!=14u)||!span(prim,20))
        return;
    const uint32_t target=gk_sym_value("*target*"),r=target_root(target);
    if(!span(r,272))return;
    const uint32_t root=rd(prim);
    if(!span(root,140))return;
    const uint32_t owner=rd(root+136u),aid=actor_id(owner);
    const bool attacking=attack_state(rd(target+52u));
    if(owner!=target&&aid!=17623u&&aid!=17622u&&aid!=17627u&&!attacking)return;
    const uint32_t typ=rd(prim-4u),role=(owner==target?1u:0u)|(attacking?2u:0u);
    for(unsigned i=0;i<used;++i)
        if(seen[i].key==typ&&seen[i].aid==aid&&seen[i].role==role&&seen[i].method==method)return;
    seen[used].key=typ;seen[used].aid=aid;seen[used].role=role;seen[used].method=method;++used;
    const uint32_t method_addr=span(typ,16u+4u*(method+1u))&&rd(typ-4u)==gk_type_offset("type")?
                               rd(typ+16u+4u*method):0u;
    gk_logf("QA TRAINING FG BASE method=%lu primitive=%lx type=%lx sphere=%lx group=%lx owner=%lx aid=%lu role=%lx slot=%lx",
            (unsigned long)method,(unsigned long)prim,(unsigned long)typ,
            (unsigned long)gk_type_offset("collide-shape-prim-sphere"),
            (unsigned long)gk_type_offset("collide-shape-prim-group"),
            (unsigned long)owner,(unsigned long)aid,(unsigned long)role,(unsigned long)method_addr);
}

/* QA measurements only. The game performs all overlap and event handling. */
static float qfloat(uint32_t off)
{
    const uint32_t bits=rd(off);
    float v;
    memcpy(&v,&bits,4);
    return v;
}
static bool qa_attack_scope(uint32_t *t,uint32_t *r)
{
    *t=gk_sym_value("*target*"); *r=target_root(*t);
    return span(*r,2384u)&&attack_state(rd(*t+52u));
}
static void qa_log_primitive(const char *where,uint32_t p)
{
    if(!span(p,72))return;
    static unsigned pairs;
    const int idx=(int)(int8_t)gk_ee_base[p+8];
    const uint32_t owner=rd(rd(p)+136u);
    if(pairs<24u&&idx>=0&&span(owner,116)){
        const uint32_t nodes=rd(owner+112u),rec=nodes+32u*(unsigned)idx;
        const uint32_t mat=span(nodes,32u*(1u+(unsigned)idx))?rd(rec+28):0;
        if(span(mat,64)){
            ++pairs;
            gk_logf("QA ATTACK JOINT %s owner=%lx array=%lx node=%lx matrix=%lx j=%d trans=(%.4f,%.4f,%.4f) w=%08lx basis-w=%08lx/%08lx/%08lx basisdiag=%.5f/%.5f/%.5f",
                    where,(unsigned long)owner,(unsigned long)nodes,(unsigned long)rec,(unsigned long)mat,idx,
                    (double)qfloat(mat+48)/4096.,(double)qfloat(mat+52)/4096.,(double)qfloat(mat+56)/4096.,(unsigned long)rd(mat+60),
                    (unsigned long)rd(mat+12),(unsigned long)rd(mat+28),(unsigned long)rd(mat+44),
                    (double)qfloat(mat),(double)qfloat(mat+20),(double)qfloat(mat+40));
        }
    }
    gk_logf("QA ATTACK PRIM %s ptr=%lx owner=%lx id=%lu type=%lx joint=%d as=%lx:%lx with=%lx:%lx offense=%lu world=%.3f/%.3f/%.3f/%.3f local=%.3f/%.3f/%.3f/%.3f",
            where,(unsigned long)p,(unsigned long)rd(p),(unsigned long)rd(p+4),(unsigned long)rd(p-4),
            (int)(int8_t)gk_ee_base[p+8],(unsigned long)rd(p+32),(unsigned long)rd(p+28),(unsigned long)rd(p+64),(unsigned long)rd(p+60),
            (unsigned long)gk_ee_base[p+40],
            (double)qfloat(p+12)/4096.,(double)qfloat(p+16)/4096.,(double)qfloat(p+20)/4096.,(double)qfloat(p+24)/4096.,
            (double)qfloat(p+44)/4096.,(double)qfloat(p+48)/4096.,(double)qfloat(p+52)/4096.,(double)qfloat(p+56)/4096.);
}
/* Private QA, obtain the runtime's own animation samples without writing any
 * node matrices, touching lists, rewards, or save data. */
static void qa_check_native_frame_packet(uint32_t shape)
{
    static uint32_t slot;
    static bool done;
    uint32_t t=gk_sym_value("*target*"),r=target_root(t);
    if(done||!span(r,2384)||shape!=r)return;
    const uint32_t array=rd(t+112),skel=rd(t+120);
    if(!span(array,12)||!span(skel,64)||rd(array-4)!=gk_type_offset("cspace-array")||
       rd(skel-4)!=gk_type_offset("joint-control"))return;
    const uint32_t len=rd(array),channel=rd(skel+12),active=rd(skel+20);
    const uint32_t generate=rd(skel+24),group=rd(channel+12);
    if(len<24||len>128||!span(array,12+len*32)||!active||active>12||
       !span(channel,48)||!span(group,24)||rd(group-4)!=gk_type_offset("art-joint-anim")||
       !generate||generate!=gk_func_value("create-interpolated-joint-animation-frame"))return;
    if(!slot)slot=gk_kmalloc_common(128+128*48);
    if(!span(slot,128+128*48)||slot%16)return;
    done=true;
    memset(gk_ee_base+slot,0xaf,128+128*48);
    const uintptr_t fn=(uint32_t)((uintptr_t)gk_ee_base+generate);
    gk_logf("QA STOCK FRAME begin proc=%lx nodes=%lu active=%lu group=%lx current=%.2f mode=%lx fn=%lx",
            (unsigned long)t,(unsigned long)len,(unsigned long)active,(unsigned long)group,
            (double)qfloat(channel+16),(unsigned long)gk_sym_value("*use-new-decompressor*"),(unsigned long)generate);
    gk_call3((const void*)fn,gk_ee_base,t,GK_SYMTAB_OFF,slot,len-1u,t);
    unsigned changed=0,nonzero=0;
    for(unsigned i=0;i<32u+12u*(len-3u);++i){
        const uint32_t value=rd(slot+4*i);
        changed+=value!=0xafafafafu;nonzero+=value!=0&&value!=0xafafafafu;
    }
    const uint32_t q=slot+128+48*(22u-3u);
    gk_logf("QA STOCK FRAME result wrote=%u nonzero=%u roots=%lx/%lx joint22=(%.3f,%.3f,%.3f) qw=%.5f",
            changed,nonzero,(unsigned long)rd(slot+60),(unsigned long)rd(slot+124),
            (double)qfloat(q),(double)qfloat(q+4),(double)qfloat(q+8),(double)qfloat(q+28));
}
void qa_attack_integrate_control(uint32_t shape);
void qa_attack_integrate_control(uint32_t shape)
{
    qa_check_native_frame_packet(shape);
    static unsigned n;
    uint32_t t,r;
    if(n>=28u||!qa_attack_scope(&t,&r)||shape!=r)return;
    gk_logf("QA ATTACK CONTROL state=%lx flags=%lx motion=%lx mode=%lx y=%.4f vy=%.4f",
            (unsigned long)rd(t+52),(unsigned long)rd(t+160),(unsigned long)rd(r+268),
            (unsigned long)rd(r+2380),(double)qfloat(r+16)/4096.,(double)qfloat(r+64)/4096.);
    const uint32_t cache=gk_sym_value("*collide-cache*");
    if(n<14u&&span(cache,108)){
        const uint32_t np=rd(cache+4u),nt=rd(cache),own=rd(cache+108u+36u);
        gk_logf("QA ATTACK CACHE tris=%lu prims=%lu owner0=%lx background=%lx box=(%ld,%ld,%ld)-(%ld,%ld,%ld)",
                (unsigned long)nt,(unsigned long)np,(unsigned long)own,
                (unsigned long)gk_sym_value("*collide-shape-prim-backgnd*"),
                (long)(int32_t)rd(cache+60u),(long)(int32_t)rd(cache+64u),(long)(int32_t)rd(cache+68u),
                (long)(int32_t)rd(cache+76u),(long)(int32_t)rd(cache+80u),(long)(int32_t)rd(cache+84u));
    }
    if(n<12u||n%4u==0u){
        qa_log_primitive("root",rd(r+156));
        qa_log_primitive("strike-a",rd(r+1628));
        qa_log_primitive("strike-b",rd(r+1632));
        qa_log_primitive("strike-c",rd(r+1636));
    }
    ++n;
}
void qa_attack_narrow_mesh(uint32_t p,uint32_t work,uint32_t record);
void qa_attack_narrow_mesh(uint32_t p,uint32_t work,uint32_t record)
{
    static unsigned n;
    uint32_t t,r;
    if(n>=32u||!qa_attack_scope(&t,&r)||!span(p,72)||!span(record,48)||rd(p)!=r)return;
    const uint32_t other=rd(record+36),owner=rd(rd(other)+136),aid=actor_id(owner);
    if(aid!=17623u&&aid!=17622u&&aid!=17627u)return;
    ++n;
    gk_logf("QA ATTACK NARROW aid=%lu p=%lx record=%lx format=%lx work=%lx",
            (unsigned long)aid,(unsigned long)p,(unsigned long)record,(unsigned long)rd(record+40),(unsigned long)work);
    qa_log_primitive("moving-sphere",p);
    qa_log_primitive("static-mesh",other);
}
void qa_attack_pair_entry(uint32_t list,uint32_t a,uint32_t b);
void qa_attack_pair_entry(uint32_t list,uint32_t a,uint32_t b)
{
    static unsigned n;
    uint32_t t,r;
    if(n>=32u||!qa_attack_scope(&t,&r)||list!=gk_sym_value("*touching-list*")||
       !span(a,68)||!span(b,68)||(rd(a)!=r&&rd(b)!=r))return;
    ++n;
    const uint32_t other=(rd(a)==r)?b:a;
    gk_logf("QA ATTACK PAIR ATTEMPT aid=%lu prims=%lx/%lx", (unsigned long)actor_id(rd(rd(other)+136)),
            (unsigned long)a,(unsigned long)b);
}
