/* Private, single display owner. Prototype only. No installed hooks.
 * The caller owns ONE zero-initialized transaction until terminal disposition.
 * On PENDING retain frame + render leases and return to the scheduler. Do not
 * fall through to another presenter, retry gameplay dispatch or advance time.
 * External authority has to serialize request, snapshot and commit with
 * producer/epoch changes. Absence of that authority never grants permission.
 */
#include <stdbool.h>
#include <stdint.h>
typedef uint32_t U;
typedef struct tag_gxCmdQueue_s Queue;
extern bool gxCmdQueueWait(Queue *, int64_t);
extern bool gspHasGpuRight(void);
extern bool gspIsPresentPending(unsigned);
extern U C3D_FrameCounter(int);
extern unsigned char *gfxGetFramebuffer(int,int,uint16_t *,uint16_t *);
extern bool source_render_world(float);
extern int source_world_id;

typedef enum { PENDING, NATIVE, SOFTWARE, CANCELLED, PINNED, CLOSED, LATE_CANCEL } Result;
typedef enum { EMPTY, DRAIN, RELAY, RUNNING, RETRY_SW, FINISHED, BLOCKED } Phase;
typedef struct {
    U ticket, epoch, generation, old, wanted, target, destination, alternate;
    Queue *queue;
    void *frame;
    float time;
} Request;
typedef struct {
    Request req;
    Phase state;
    U v[2], cancel, after_world;
} Hot;

/* Observation belongs to the sealed OLD submission. No new work is allowed
 * through the last software authorization. A retry must supply fresh facts.
 * Explicit failure/unknown invalidates this transaction. These are necessary
 * preconditions, never inferred from the queue flag or a VBlank. */
enum { EXACT=1, EXCLUSIVE=2, ORDERED=4, FROZEN=8, CLOSED_FRAME=16,
       NO_READERS=32, FINISH_RETURN=64, CANCEL=128 };
typedef struct {
    U ticket, epoch, generation, target, destination, wanted;
    Queue *queue;
    U flags;
    void *frame;
} Observation;
#ifdef HOT_OFFLINE
extern bool hp_snapshot(Observation *);
extern void hp_software(void *frame);
#else
static bool hp_snapshot(Observation *o) { (void)o; return false; }
static void hp_software(void *f) { (void)f; } /* unreachable without adapter */
#endif

static Result pin(Hot *h) { h->state=BLOCKED; return PINNED; }
static Result done(Hot *h,Result r) { h->state=FINISHED; return r; }
static bool read_gate(Hot *h,Observation *o) {
    const Request *r=&h->req;
    if(!hp_snapshot(o) || !gspHasGpuRight()) return false;
    if(o->ticket!=r->ticket || o->epoch!=r->epoch || o->generation!=r->generation ||
       o->target!=r->target || o->destination!=r->destination || o->queue!=r->queue ||
       o->wanted!=r->wanted || o->frame!=r->frame ||
       (o->flags & ~(U)(CANCEL|FINISH_RETURN)) !=
           (EXACT|EXCLUSIVE|ORDERED|FROZEN|CLOSED_FRAME|NO_READERS)) return false;
    h->cancel |= o->flags & CANCEL;
    return true;
}
/* The audited top path is 240 x 400 BGR8. Separately require actual
 * allocation identity, format, size and no physical alias in EXACT. */
static bool disjoint(U a,U b) {
    const U size=240u*400u*3u;
    return a<=UINT32_MAX-(size-1) && b<=UINT32_MAX-(size-1) &&
        (a<b ? b-a : a-b)>=size;
}
static bool alternate(const Request *r) {
    uint16_t w=0,h=0;
    uintptr_t p=(uintptr_t)gfxGetFramebuffer(0,0,&w,&h);
    return p==r->alternate && w==240 && h==400;
}
static Result enter(Hot *h,const Request *r) {
    if(!h) return PINNED;
    if(h->state==BLOCKED) return PINNED;
    if(h->state!=EMPTY) return h->state==FINISHED ? CLOSED : PENDING;
    if(!r || !r->ticket || !r->epoch || !r->generation || !r->target ||
       !r->queue || !r->frame || !r->destination || !r->alternate ||
       !disjoint(r->destination,r->alternate) || r->old<1 || r->old>3 ||
       r->wanted<1 || r->wanted>3 || r->old==r->wanted ||
       source_world_id!=(int)r->old) return pin(h);
    h->req=*r;
    h->state=DRAIN;
    return PENDING;
}
static Result advance(Hot *h) {
    if(!h || h->state==BLOCKED || h->state==EMPTY) return PINNED;
    if(h->state==FINISHED) return CLOSED;
    if(h->state==RUNNING) return PENDING;
    if(h->state!=DRAIN && h->state!=RELAY && h->state!=RETRY_SW) return pin(h);
    const Request *r=&h->req;
    Observation o;
    if(!read_gate(h,&o) || source_world_id!=(int)(h->state==RETRY_SW?h->after_world:r->old)) return pin(h);
    if(!gxCmdQueueWait(r->queue,0)) return h->state==DRAIN?PENDING:pin(h);
    if(h->state==DRAIN) {
        h->v[0]=C3D_FrameCounter(0);
        h->v[1]=C3D_FrameCounter(1);
        h->state=RELAY;
        return PENDING;
    }
    U top=C3D_FrameCounter(0)-h->v[0], bot=C3D_FrameCounter(1)-h->v[1];
    if((top|bot)>>31) return pin(h);
    if(!top || !bot || !(o.flags & FINISH_RETURN)) return PENDING;
    if(gspIsPresentPending(0)||gspIsPresentPending(1)) return PENDING;
    if(!alternate(r) ||
       !read_gate(h,&o) || !(o.flags&FINISH_RETURN) || !gxCmdQueueWait(r->queue,0)) return pin(h);
    if(gspIsPresentPending(0)||gspIsPresentPending(1)) return PENDING;
    if(h->state==RELAY) {
        if(source_world_id!=(int)r->old) return pin(h);
        if(h->cancel) return done(h,CANCELLED);
        /* Sole admission before source_render_world can touch world:609.
         * Frozen actor/level and display ownership are required across this call.
         * Keep its original sync, load behavior and actual Begin/End sites. */
        h->state=RUNNING;
        if(source_render_world(r->time)) return done(h,NATIVE);
        h->after_world=(U)source_world_id;
        if(h->after_world && h->after_world!=r->wanted && h->after_world!=r->old) return pin(h);
        h->state=RETRY_SW;
    }
    /* Load/camera/rejection failed. Never run the loader a second time. */
    if(!read_gate(h,&o) || !(o.flags&FINISH_RETURN) || !gxCmdQueueWait(r->queue,0)) return pin(h);
    if(gspIsPresentPending(0)||gspIsPresentPending(1)) return PENDING;
    if(!alternate(r) ||
       source_world_id!=(int)h->after_world) return pin(h);
    if(h->cancel) return done(h,LATE_CANCEL);
    h->state=RUNNING;
    hp_software(r->frame);
    return done(h,SOFTWARE);
}


/* A structure cannot silently become the former bool gameplay. Both NATIVE
 * and SOFTWARE already performed their work. No return value grants a
 * second blit. PINNED retains leases, CLOSED is a duplicate terminal call. */
typedef struct { Result code; } DisplayDecision;
DisplayDecision hot_open(Hot *h,const Request *r) {
    return (DisplayDecision){enter(h,r)};
}
DisplayDecision hot_step(Hot *h) {
    return (DisplayDecision){advance(h)};
}
