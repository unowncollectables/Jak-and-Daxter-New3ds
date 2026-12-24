/* Compares two files of ground_bench.c: the second one's triangles must be
 * the first one's, in the same order and with the same GPU state, less some
 * that lie wholly outside one side of the view (all three corners past the
 * same side, worked out here in double precision), which give no pixel, and
 * triangles in view must have the same colours in memory. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct { uint8_t *b; size_t n, at; } In;
static In load(const char *n)
{
	In i = {0};
	FILE *f = fopen(n, "rb");
	if (!f) { perror(n); exit(1); }
	fseek(f, 0, SEEK_END); i.n = (size_t)ftell(f); rewind(f);
	i.b = malloc(i.n);
	if (fread(i.b, 1, i.n, f) != i.n) exit(1);
	fclose(f);
	return i;
}
static uint32_t word(In *i) { uint32_t w; if (i->at + 4 > i->n) exit(3); memcpy(&w, i->b + i->at, 4); i->at += 4; return w; }
typedef struct { uint32_t state, at, flip, color[3]; } Tri; /* flip: which way round a strip gives it */
typedef struct { Tri *t; size_t n; float clip[4][4]; uint32_t sum; } Frame;
static int frame(In *i, Frame *f)
{
	if (i->at + 12 > i->n) return 0;
	if (word(i) != 0xffffffffu) exit(4);
	word(i); word(i);
	f->sum = word(i);
	memcpy(f->clip, i->b + i->at, 64); i->at += 64;
	f->n = 0;
	while (i->at + 16 <= i->n)
	{
		uint32_t s; memcpy(&s, i->b + i->at, 4);
		uint32_t cnt; memcpy(&cnt, i->b + i->at + 8, 4);
		if (s == 0xffffffffu && cnt == 0) break;
		word(i); const uint32_t a = word(i); word(i);
		const uint32_t strip = word(i) == 1u, tris = strip ? cnt - 2u : cnt / 3u, step = strip ? 1u : 3u;
		f->t = realloc(f->t, (f->n + tris) * sizeof *f->t);
		for (uint32_t k = 0; k < tris; k++) {
			f->t[f->n] = (Tri){s, a + 2u * step * k, strip ? k & 1u : 0u, {0}};
			memcpy(f->t[f->n++].color, i->b + i->at + 4u * step * k, 12);
		}
		i->at += 4u * cnt;
	}
	return 1;
}
int main(int argc, char **argv)
{
	if (argc < 3) return 2;
	In a = load(argv[1]), b = load(argv[2]);
	const uint32_t frames = word(&a); if (word(&b) != frames) return 1;
	const uint32_t size = word(&a); if (word(&b) != size) return 1;
	const uint32_t base = word(&a); if (word(&b) != base) return 1;
	const uint8_t *file = a.b + a.at;
	if (memcmp(file + 128, b.b + b.at + 128, size - 128)) { puts("the two levels differ"); return 1; } /* (the header has an address) */
	a.at += size; b.at += size;
	/* which vertices an index buffer goes with: the segment holding it */
	const uint32_t *h = (const uint32_t *)file;
	const uint32_t trees = h[4 + 8 + 2], tt = h[4 + 8 + 3];
	Frame fa = {0}, fb = {0};
	size_t all = 0, kept = 0, inside = 0, total = 0;
	int same = 1;
	uint32_t nf = 0;
	for (; frame(&a, &fa); nf++)
	{
		if (!frame(&b, &fb) || memcmp(fa.clip, fb.clip, 64)) { puts("frames differ"); return 1; }
		same &= fa.sum == fb.sum;
		size_t j = 0;
		for (size_t i = 0; i < fa.n; i++)
		{
			const uint32_t at = fa.t[i].at - base;
			int out = 0;
			const float *vx = NULL;
			for (uint32_t t = 0; t < trees && !vx; t++)
			{
				const uint32_t *tr = (const uint32_t *)(file + tt + 72u * t);
				for (uint32_t s = 0; s < tr[1]; s++)
				{
					const uint32_t *sg = (const uint32_t *)(file + tr[2] + 28u * s);
					if (at >= sg[4] && at < sg[4] + 2u * sg[3]) { vx = (const float *)(file + sg[1]); break; }
				}
			}
			if (!vx) { puts("a draw outside the level's indices"); return 1; }
			const uint16_t *ix = (const uint16_t *)(file + at);
			if (ix[0] == ix[1] || ix[1] == ix[2] || ix[0] == ix[2]) /* no area: neither counts */
			{
				if (j < fb.n && fa.t[i].at == fb.t[j].at) j++;
				continue;
			}
			total++;
			double c[3][4];
			for (int k = 0; k < 3; k++)
			{
				const float *p = vx + 4u * ((const uint16_t *)(file + at))[k];
				for (int r = 0; r < 4; r++) c[k][r] = (double)fa.clip[r][0] * p[0] + (double)fa.clip[r][1] * p[1] + (double)fa.clip[r][2] * p[2] + fa.clip[r][3];
			}
			for (int side = 0; side < 4; side++)
			{
				int n = 0;
				for (int k = 0; k < 3; k++) n += (side & 1 ? -c[k][side / 2] : c[k][side / 2]) > c[k][3];
				out |= n == 3;
			}
			inside += !out;
			if (j < fb.n && fa.t[i].at == fb.t[j].at && fa.t[i].state == fb.t[j].state && fa.t[i].flip == fb.t[j].flip)
			{
				if (!out && memcmp(fa.t[i].color, fb.t[j].color, 12)) { printf("frame %u: a triangle in view has other colours\n", nf); return 1; }
				j++;
			}
			else if (!out) { printf("frame %u: a triangle in view is missing or has another state\n", nf); return 1; }
		}
		if (j != fb.n) { printf("frame %u: %zu triangles too many or out of order\n", nf, fb.n - j); return 1; }
		all += fa.n; kept += fb.n;
	}
	if (nf != frames) { puts("frames missing"); return 1; }
	if (same) printf("%u frames: every command word the same, %zu triangles a frame\n", nf, all / nf);
	else printf("%u frames: %zu triangles a frame before, %zu now, %zu of %zu with an area touch the view\n", nf, all / nf, kept / nf, inside / nf, total / nf);
	return 0;
}
