/* Private transition-only owner. owner_arm.py extracts the pinned pending
 * controller through its last pre-dispatch check. No production adapter.
 * ONE root owns a frozen logical frame and all display routes. Never return
 * PENDING or PINNED into an ordinary gameplay / fallback decision. */
#include "owner_gate.inc"
extern bool aptMainLoop(void);
extern bool source_render_opening_a(float);
extern bool source_render_opening_bc(float);
extern bool gk_source_journal_prompt_active(void);
extern bool gk_source_field_journal(void);
#ifdef HOT_OFFLINE
extern bool od_startup(void); /* bound to the frozen startup context */
extern bool od_counts(U *); /* non-GX top and bottom publications this ticket */
#else
static bool od_startup(void) { return false; }
static bool od_counts(U *x) { (void)x; return false; }
#endif

typedef enum { STARTUP, OPEN_A, OPEN_BC, WORLD, PROMPT, JOURNAL, BLIT, COMPLETE } Route;
typedef struct {
    Hot gate;
    U frames, title, top, bottom, back, touched, native, lifecycle, held;
    Route next;
} Owner;
typedef struct { Result code; } Decision;

/* One zero-initialized, persistent ticket. No rearm, reuse or destruction
 * from an APT hook. Only the dispatch thread reads the other fields.
 * STOP is cooperative while context and observation authority are valid.
 * DEAD is irreversible. It quarantines ALL possible resources of the
 * transaction, irrespective of native, generation, held or return value. */
enum { DRIVE=1, CALL=2, STOP=4, DEAD=8, EXEC=16, REVOKE=32 };
#define QUIET ((Result)8)
_Static_assert(__atomic_always_lock_free(sizeof(U),0),"requires atomic word");
static U status(const Owner *o) {
    return __atomic_load_n(&o->lifecycle,__ATOMIC_ACQUIRE);
}
void owner_invalidate(Owner *o) {
    if(!o) return;
    U old=status(o);
    for(;;) {
        /* An admitted body owns the context through its return. Record
         * the loss immediately, defer the invalid phase, never tear down. */
        U next=old|((old&EXEC)?REVOKE:DEAD);
        if(__atomic_compare_exchange_n(&o->lifecycle,&old,next,false,
                                      __ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE)) return;
    }
}
void owner_stop(Owner *o) {
    if(o) __atomic_fetch_or(&o->lifecycle,STOP,__ATOMIC_ACQ_REL);
}
/* aptHook callback ABI. Register once outside dispatch, after C3D_Init,
 * with a cookie and control block that outlive all callback deliveries.
 * No queue/graphics access or waiting here. Even restore is a new epoch. */
void owner_apt(int event,void *param) {
    (void)event;
    owner_invalidate(param);
}
Decision owner_open(Owner *o,const Request *r,U frames,U title) {
    if(!o || status(o)) return (Decision){PINNED};
    if(o->gate.state==EMPTY) { o->frames=frames; o->title=title; }
    Result d=enter(&o->gate,r);
    if(d==PINNED) owner_invalidate(o);
    return (Decision){status(o)&DEAD ? PINNED:d};
}
/* Single atomic order with both kinds of close. A successful claim
 * reserves dispatch. Only the body entry CAS can start execution.
 * Nothing may tear down the context while a call is outstanding. */
__attribute__((noinline,noclone))
static bool claim(Owner *o) {
    U expected=DRIVE;
    return __atomic_compare_exchange_n(&o->lifecycle,&expected,DRIVE|CALL,
                                       false,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE);
}
__attribute__((noinline,noclone))
static bool admitted(Owner *o) {
    return status(o)==(DRIVE|CALL);
}
static U leave(Owner *o) {
    U old=status(o);
    for(;;) {
        U next=old&~(U)(CALL|EXEC|REVOKE);
        if(old&REVOKE) next|=DEAD;
        if(__atomic_compare_exchange_n(&o->lifecycle,&old,next,false,
                                      __ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE)) return next;
    }
}

/* The private renderer entry point for every display route. Admission
 * and hard invalidation are mutually exclusive transitions on ONE word.
 * After EXEC wins, even before the first stock instruction, all resources
 * stay leased through the call and any later outstanding publication. */
__attribute__((noinline,noclone))
static bool renderer_entry(Owner *o,Route action,bool *issued) {
    U expected=DRIVE|CALL;
    if(!__atomic_compare_exchange_n(&o->lifecycle,&expected,DRIVE|CALL|EXEC,
                                    false,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE))
        return false;
    Request *r=&o->gate.req;
    bool submitted=false;
    /* A call can publish before it returns. Keep this label through
     * validation of the next quiet boundary, even on a false return. */
    o->held=1+(U)action;
    o->touched=1;
    switch(action) {
    case STARTUP: submitted=od_startup(); o->next=OPEN_A; break;
    case OPEN_A: submitted=source_render_opening_a(r->time); o->next=OPEN_BC; break;
    case OPEN_BC: submitted=source_render_opening_bc(r->time); o->next=WORLD; break;
    case WORLD:
        submitted=source_render_world(r->time);
        o->next=(submitted||o->title)?PROMPT:BLIT;
        break;
    case PROMPT:
        o->next=(gk_source_journal_prompt_active() ||
            (o->native && !(o->frames&7)))?JOURNAL:(o->native?COMPLETE:BLIT);
        break;
    case JOURNAL:
        (void)gk_source_field_journal(); /* cached true need not publish */
        o->next=o->native?COMPLETE:BLIT;
        break;
    case BLIT:
        hp_software(r->frame);
        o->next=COMPLETE;
        break;
    default: owner_invalidate(o); break;
    }
    *issued=submitted;
    return true;
}

static bool counts(Owner *o,U add_top,U may_bottom) {
    U n[2];
    if((status(o)&DEAD) || !od_counts(n) || n[0]!=o->top+add_top ||
       n[1]<o->bottom || n[1]-o->bottom>may_bottom) return false;
    uint16_t w=0,h=0;
    U b=(U)(uintptr_t)gfxGetFramebuffer(1,0,&w,&h);
    if(!b || w!=240 || h!=320 ||
       !disjoint(b,o->gate.req.destination) || !disjoint(b,o->gate.req.alternate)) return false;
    if(o->back && ((n[1]!=o->bottom)!=(o->back!=b))) return false;
    o->back=b; o->top=n[0]; o->bottom=n[1];
    return true;
}
static Result drive(Owner *o) {
    Hot *h=&o->gate;
    Request *r=&h->req;
    if((status(o)&DEAD) || h->state==EMPTY || h->state==BLOCKED) return pin(h);
    if(h->state==FINISHED) return CLOSED;
    /* This is the existing outer APT pump at a dispatch/resume boundary.
     * A positive return does not repair an invalidated epoch. */
    if(!aptMainLoop() || (status(o)&DEAD)) return pin(h);
    if(h->state==DRAIN || h->state==RELAY) {
        Result result=admit(h);
        if(result!=GRANTED) return result;
        h->after_world=(U)source_world_id;
    }
    if(h->state!=RUNNING) return pin(h);
    /* Acyclic route chain. Return on the FIRST missing prerequisite. No
     * internal retry loop, extra Begin, service-event read or idle frame. */
    for(unsigned i=0;i<=COMPLETE;i++) {
        Observation p;
        if(!read_gate(h,&p) || !(p.flags&FINISH_RETURN) || !counts(o,0,0) ||
           source_world_id!=(int)h->after_world || !gxCmdQueueWait(r->queue,0)) return pin(h);
        if(gspIsPresentPending(0)||gspIsPresentPending(1)) return PENDING;
        if(o->top) {
            if(o->next!=COMPLETE || o->native ||
               (uintptr_t)gfxGetFramebuffer(0,0,0,0)!=r->destination) return pin(h);
        } else if(!alternate(r)) return pin(h);
        /* A validated quiet boundary. A stop never skips the previous
         * ticket checks, callback return, display acks or route counts. */
        U life=status(o);
        if(life&DEAD) return pin(h);
        o->held=0;
        if(life&STOP) return done(h,QUIET);
        if(o->next==COMPLETE) return done(h,o->native?NATIVE:SOFTWARE);
        if(h->cancel) return done(h,o->touched?LATE_CANCEL:CANCELLED);
        Route action=o->next;
        if(!claim(o)) return (status(o)&DEAD)?pin(h):PENDING;
        if(!admitted(o)) {
            U old=leave(o);
            return (old&DEAD)?pin(h):PENDING;
        }
        bool submitted=false;
        if(!renderer_entry(o,action,&submitted)) {
            U old=leave(o);
            return (old&DEAD)?pin(h):PENDING;
        }
        /* Never treat an interrupted return as a clean failure. A DEAD
         * ticket may own a successor not yet represented by h->req. */
        if(leave(o)&DEAD) return pin(h);
        if(!counts(o,action==BLIT,action==STARTUP||action==JOURNAL)) return pin(h);
        h->after_world=(U)source_world_id;
        if(submitted) {
            /* The old receipt cannot authorize Journal over a fresh transfer.
             * Only an exactly adjacent mono generation is supported. */
            if(o->native || r->generation==UINT32_MAX) return pin(h);
            o->native=1;
            if(action!=WORLD) o->next=COMPLETE;
            U prev=r->destination;
            r->destination=r->alternate; r->alternate=prev;
            r->old=h->after_world; ++r->generation;
            h->state=DRAIN;
            if(!read_gate(h,&p)) return pin(h);
            return PENDING;
        }
        if(action==BLIT) {
            /* CPU swap flips the writable top pointer. Recheck the old
             * queue independently; no next native generation was issued. */
            if(!read_gate(h,&p) || !(p.flags&FINISH_RETURN) ||
               !gxCmdQueueWait(r->queue,0) ||
               (uintptr_t)gfxGetFramebuffer(0,0,0,0)!=r->destination) return pin(h);
            return PENDING;
        }
    }
    return pin(h);
}
Decision owner_step(Owner *o) {
    if(!o) return (Decision){PINNED};
    U seen=status(o);
    for(;;) {
        if(seen&(REVOKE|DEAD)) return (Decision){PINNED};
        if(seen&(DRIVE|CALL)) return (Decision){PENDING};
        if(__atomic_compare_exchange_n(&o->lifecycle,&seen,seen|DRIVE,
                                       false,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE)) break;
    }
    Result d=drive(o);
    if(d==PINNED) owner_invalidate(o);
    /* No non-atomic ticket access after releasing DRIVE. This point
     * orders a terminal result against concurrent stops. QUIET denotes
     * a settled ticket only. It never grants permission to free memory. */
    U prior=__atomic_fetch_and(&o->lifecycle,~(U)DRIVE,__ATOMIC_ACQ_REL);
    if(prior&DEAD) d=PINNED;
    else if((prior&STOP) && d!=CLOSED && d!=PENDING) d=QUIET;
    return (Decision){d};
}
