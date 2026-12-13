#include "stock-live-eye.h"
#include <math.h>
#include <string.h>

static bool guest_span(uint32_t p, uint32_t bytes)
{
    return !(p & 3u) && p >= 0x10004u && p < 0x4000000u &&
           bytes <= 0x4000000u - p;
}
static float to_float(uint32_t u)
{
    float f;
    memcpy(&f, &u, sizeof f);
    return f;
}
static bool valid_scale(float f) { return isfinite(f) && f >= 0.f && f <= 4.f; }
static bool valid_state(const GkStockEye *p)
{
    return isfinite(p->x) && fabsf(p->x) <= 2.f &&
           isfinite(p->y) && fabsf(p->y) <= 2.f &&
           isfinite(p->lid) && fabsf(p->lid) <= 1.f &&
           valid_scale(p->iris_scale) && valid_scale(p->pupil_scale) &&
           valid_scale(p->lid_scale);
}

bool gk_stock_eye_read(GkEyeRead read, void *ctx, uint32_t eye_array,
                       uint32_t player, GkStockEyePair *out)
{
    /* eye-h.gc, eye.gc and the compiled merc-eye-anim offsets: the
       array begins at +12; each record is 96 bytes. Validate a process
       handle's stable pointer and live PID like handle->process. */
    if (!read || !out || !guest_span(eye_array, 12u + 11u*96u) ||
        !guest_span(player, 40u)) return false;
    const uint32_t pid = read(ctx, player + 36u);
    if (pid == 0) return false;

    GkStockEyePair match = {0};
    bool found = false;
    for (unsigned i = 0; i < 11; ++i) {
        uint32_t slot = eye_array + 12u + i*96u;
        uint32_t handle = read(ctx, slot);
        if (!guest_span(handle, 4) || read(ctx, slot+4u) != pid ||
            read(ctx, handle) != player || !guest_span(read(ctx, slot+16u), 4))
            continue;
        if (found) return false;  /* A stale/duplicate binding is not an eye pose. */
        match.slot = i;
        match.blink = to_float(read(ctx, slot+12u));
        if (!isfinite(match.blink) || match.blink < 0.f || match.blink > 1.f)
            return false;
        for (unsigned side = 0; side < 2; ++side) {
            uint32_t eye = slot + 32u + side*32u;
            match.eye[side] = (GkStockEye){
                to_float(read(ctx, eye)), to_float(read(ctx, eye+4u)),
                to_float(read(ctx, eye+8u)), to_float(read(ctx, eye+16u)),
                to_float(read(ctx, eye+20u)), to_float(read(ctx, eye+24u)),
            };
            if (!valid_state(&match.eye[side])) return false;
        }
        found = true;
    }
    if (found) *out = match;
    return found;
}
static bool valid_map(const GkStockEyeMap *m)
{
    return m && m->rgba && m->w > 0 && m->w <= 32 && m->h > 0 && m->h <= 32;
}
static unsigned texel_index(unsigned x, unsigned y)
{
    return 64*(4*(y/8)+x/8) + (x&1) + 2*(y&1) +
           2*(x&2)+4*(y&2) + 4*(x&4)+8*(y&4);
}
static unsigned edge(int p, unsigned size)
{
    if (p < 0) return 0;
    return (unsigned)p < size ? (unsigned)p : size-1u;
}
static bool sample(const GkStockEyeMap *m, float px, float py, float x,
                   float y, float w, float h, float out[4])
{
    if (w <= 0.f || h <= 0.f) return false;
    float u = (px - x)/w, v = (py - y)/h;
    if (u < 0.f || u >= 1.f || v < 0.f || v >= 1.f) return false;
    u = u*m->w - 0.5f;
    v = v*m->h - 0.5f;
    int i = (int)floorf(u), j = (int)floorf(v);
    unsigned p0 = edge(i,m->w), p1 = edge(i+1,m->w);
    unsigned q0 = edge(j,m->h), q1 = edge(j+1,m->h);
    u -= i; v -= j;
    for (unsigned c = 0; c < 4; ++c) {
        float a = m->rgba[4*(q0*m->w+p0)+c], b = m->rgba[4*(q0*m->w+p1)+c];
        float d = m->rgba[4*(q1*m->w+p0)+c], e = m->rgba[4*(q1*m->w+p1)+c];
        out[c] = ((1-u)*a+u*b)*(1-v) + ((1-u)*d+u*e)*v;
    }
    return true;
}

bool gk_stock_eye_compose(const GkStockEyeMap *iris, const GkStockEyeMap *pupil,
                           const GkStockEyeMap *lid, const GkStockEye *state,
                           float blink, float lid_scale, uint8_t output[GK_EYE_RGBA_BYTES])
{
    if (!state || !output || !valid_state(state) || !valid_map(iris) ||
        !valid_map(pupil) || !valid_map(lid) || !valid_scale(lid_scale) ||
        !isfinite(blink) || blink < 0.f || blink > 1.f) return false;
    const float cx = 16.f+32.f*state->x, cy = 16.f+32.f*state->y;
    const float ih = state->iris_scale*16.f, ph = state->pupil_scale*16.f;
    /* Original render-eyes maps negative lid to its open baseline, then
       folds in the native blink. The caller uses left lid_scale for both
       eyes because the original right-side GS sprite does too. */
    const float l = state->lid < 0.f ? 1.f+state->lid*(1.f-blink) : state->lid;
    const float ly = -32.f+32.f*l;
    for (unsigned y = 0; y < 32; ++y) for (unsigned x = 0; x < 32; ++x) {
        float rgb[4] = {iris->rgba[0],iris->rgba[1],iris->rgba[2],iris->rgba[3]};
        float c[4], px = x+0.5f, py = y+0.5f;
        sample(iris,px,py,cx-ih,cy-ih,2*ih,2*ih,rgb);
        if (sample(pupil,px,py,cx-ph,cy-ph,2*ph,2*ph,c)) {
            const float a = fminf(c[3],128.f)/128.f;
            for (unsigned k = 0; k < 3; ++k) rgb[k] = c[k]*a+rgb[k]*(1-a);
        }
        sample(lid,px,py,0,ly,32,lid_scale*32.f,rgb);
        uint8_t *p = output+4*texel_index(x,y);
        p[0] = 255;
        for (unsigned k = 0; k < 3; ++k)
            p[3-k] = (uint8_t)lrintf(fmaxf(0.f,fminf(255.f,rgb[k])));
    }
    return true;
}
