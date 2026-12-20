/* CPU submission thread only. One sealed, independently owned render copy.
   No CPU collision reader and no release of the rest of the scene implied.
   Session and owner IDs come from non-recycling registries. Every queue
   recording path must enter this tracker. Lost tracking pins the allocation. */
#include <stdbool.h>
#include <stdint.h>
typedef struct {
    const void *queue,*entries,*copy;
    uint64_t epoch,owner,serial,used,completed;
    bool open,drawn,sealed,poison;
} FetchLease;
static inline bool fetch_begin(FetchLease *s,bool acquired,const void *q,const void *entries,uint64_t epoch){
    if(!s||s->poison)return false;
    if(!s->queue||q!=s->queue||!s->entries||entries!=s->entries||
       !epoch||epoch!=s->epoch||s->open||s->serial==UINT64_MAX){s->poison=true;return false;}
    if(!acquired)return false;
    s->completed=s->serial;
    ++s->serial;s->open=true;s->drawn=false;return true;
}
static inline bool fetch_reference(FetchLease *s,const void *copy,uint64_t owner){
    if(!s||!s->open||s->poison||s->sealed||!owner||s->owner!=owner||!copy||copy!=s->copy)return false;
    s->drawn=true;return true; /* Caller may only bind after true. */
}
static inline bool fetch_end(FetchLease *s,const void *q,const void *entries,uint64_t epoch,bool observed_submission){
    if(!s||s->poison)return false;
    if(!s->open||q!=s->queue||entries!=s->entries||epoch!=s->epoch||!observed_submission){
        s->poison=true;return false;
    }
    if(s->drawn)s->used=s->serial;
    s->open=false;s->drawn=false;return true;
}
static inline bool fetch_detach(FetchLease *s,uint64_t owner){
    if(!s||s->poison||s->open||s->sealed||!owner||owner!=s->owner||!s->used)return false;
    s->sealed=true;return true;
}
static inline const void *fetch_take(FetchLease *s,uint64_t owner,bool cpu_detached){
    if(!s||s->poison||!s->open||!s->sealed||s->drawn||!cpu_detached||!s->used||
       s->completed<s->used||!owner||owner!=s->owner)return 0;
    const void *p=s->copy;s->copy=0;return p;
}
