/* Native collision leaves used by the existing authored edge-grab
 * dispatcher. Bind only missing runtime slots after original top-level
 * registration; keep stock callbacks, geometry, controls and events. */
static uint32_t source_edge_tri_tests, source_edge_positive_tri_tests;
static uint32_t source_edge_edges_registered(uint32_t work)
{
    gk_edge_collect_edges(gk_ee_base,GK_EE_SIZE,work,GK_SYMTAB_OFF);
    return 0;
}
static uint32_t source_edge_tris_registered(uint32_t work)
{
    gk_edge_collect_tris(gk_ee_base,GK_EE_SIZE,work);
    const uint32_t count=source_actor_span(work,20)?ee32(work+16u):0;
    if(source_edge_tri_tests++<2u || (count && source_edge_positive_tri_tests++<6u))
        gk_logf("GK AUTHORED LEDGE TRI work=%lx count=%lu",(unsigned long)work,(unsigned long)count);
    return 0;
}
static uint32_t source_edge_hold_add_registered(uint32_t list,uint32_t item)
{
    gk_edge_add_hold(gk_ee_base,GK_EE_SIZE,list,item,GK_SYMTAB_OFF);
    return 0;
}
static uint32_t source_edge_call_original(void* ctx,unsigned id,uint32_t work,
                                         uint32_t item,uint32_t value)
{
    (void)ctx;
    const uint32_t tp=gk_type_offset("collide-edge-work");
    if(!tp||(id!=17u&&id!=19u))return GK_SYMTAB_OFF;
    const uint32_t pp=gk_sym_value("*target*");
    if(!source_actor_span(pp,112)||source_actor_word(pp-4u)!=gk_type_offset("target"))
        return GK_SYMTAB_OFF;
    const uint32_t fn=type_obj(tp)->methods[id];
    const uint32_t addr=(uint32_t)(uintptr_t)gk_ee_base+fn;
    if(!fn||!source_linked_state_handler(fn)||addr==(uint32_t)(uintptr_t)bridge_unset_method)
        return GK_SYMTAB_OFF;
    uint32_t args[8]={work,item,value,0,0,0,0,0};
    return gk_callv((const void*)(uintptr_t)addr,gk_ee_base,pp,GK_SYMTAB_OFF,args);
}
static uint32_t source_edge_find_hold_registered(uint32_t work,uint32_t list,uint32_t info)
{
    return gk_edge_find_hold(gk_ee_base,GK_EE_SIZE,work,list,info,GK_SYMTAB_OFF,source_edge_call_original,NULL);
}
static unsigned source_edge_bind_missing(const char* type,unsigned slot,uintptr_t fn)
{
    const uint32_t t=gk_type_offset(type);
    if(!t)return 0;
    const uint32_t base=(uint32_t)(uintptr_t)gk_ee_base, prior=type_obj(t)->methods[slot];
    const uint32_t a=base+prior;
    if(prior && prior!=GK_SYMTAB_OFF && a!=(uint32_t)(uintptr_t)bridge_unset_method &&
       a!=(uint32_t)(uintptr_t)bridge_mips2c_stub)return 0;
    bridge_method_set(t,slot,(uint32_t)fn-base);
    return 1;
}
static void source_restore_original_edge_search(void)
{
    source_edge_tri_tests=source_edge_positive_tri_tests=0;
    const uint32_t t=gk_type_offset("collide-edge-work");
    if(!t)return;
    if(!source_linked_state_handler(type_obj(t)->methods[17])||
       !source_linked_state_handler(type_obj(t)->methods[19]))
    {
        gk_logf("GK AUTHORED LEDGE BINDINGS not installed: missing original checks");
        return;
    }
    unsigned n=0;
    n+=source_edge_bind_missing("collide-edge-work",15,(uintptr_t)source_edge_edges_registered);
    n+=source_edge_bind_missing("collide-edge-work",16,(uintptr_t)source_edge_tris_registered);
    n+=source_edge_bind_missing("collide-edge-work",18,(uintptr_t)source_edge_find_hold_registered);
    n+=source_edge_bind_missing("collide-edge-hold-list",10,(uintptr_t)source_edge_hold_add_registered);
    gk_logf("GK AUTHORED LEDGE BINDINGS restored=%u",n);
}
