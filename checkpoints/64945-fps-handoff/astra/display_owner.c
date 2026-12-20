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
    U frames, title, top, bottom, back, touched, native, invalid, inside;
    Route next;
} Owner;
typedef struct { Result code; } Decision;

Decision owner_open(Owner *o,const Request *r,U frames,U title) {
    if(!o || o->invalid) return (Decision){PINNED};
    if(o->gate.state==EMPTY) { o->frames=frames; o->title=title; }
    return (Decision){enter(&o->gate,r)};
}
/* Serialized by the outer context owner. Never manipulate GSP callbacks.
 * Suspend, restore, sleep, close, ownership loss all invalidate this ticket. */
void owner_invalidate(Owner *o) { if(o) o->invalid=1; }

static bool counts(Owner *o,U add_top,U may_bottom) {
    U n[2];
    if(o->invalid || !od_counts(n) || n[0]!=o->top+add_top ||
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
    if(o->invalid || h->state==EMPTY || h->state==BLOCKED) return pin(h);
    if(h->state==FINISHED) return CLOSED;
    /* This is the existing outer APT pump at a dispatch/resume boundary.
     * A positive return does not repair an invalidated epoch. */
    if(!aptMainLoop() || o->invalid) return pin(h);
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
        if(o->next==COMPLETE) return done(h,o->native?NATIVE:SOFTWARE);
        if(h->cancel) return done(h,o->touched?LATE_CANCEL:CANCELLED);
        Route action=o->next;
        bool submitted=false;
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
        default: return pin(h);
        }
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
    if(o->inside) return (Decision){PENDING};
    o->inside=1;
    Result d=drive(o);
    o->inside=0;
    return (Decision){d};
}

