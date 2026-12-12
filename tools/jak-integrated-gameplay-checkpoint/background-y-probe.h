#ifndef JAK_BG_Y_PROBE_H
#define JAK_BG_Y_PROBE_H
#include "background-collision.h"
typedef struct {
    float u;
    float intersect[4], normal[4];
} JakBackgroundHit;
/* One-sided authored triangle query. Update only on a closer hit. */
bool jak_background_y_probe(const JakBackgroundFace *face,const float start[4],
                            const float movement[4],uint32_t ignore,JakBackgroundHit *hit);
#endif
