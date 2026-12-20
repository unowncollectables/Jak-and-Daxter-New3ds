/* Private renderer-only experiment. Existing camera batches are read-only.
   Keep one or more submissions per admitted draw so lazy state still commits.
   Only trim ends and a bounded number of the longest wholly outside holes. */
#ifndef JAK_GAP_TRIANGLES
#define JAK_GAP_TRIANGLES 96
#endif
#ifndef JAK_GAP_LIMIT
#define JAK_GAP_LIMIT 0
#endif
enum { GAP_CAP=JAK_GAP_LIMIT };
typedef struct {unsigned first,n;} TrimRange;
typedef struct {TrimRange part[GAP_CAP+1];unsigned count;} TrimPlan;
static bool trim_plan(unsigned c,unsigned d,const C3D_Mtx *clip,
                      const SourceRangePlanes *planes,TrimPlan *out);


