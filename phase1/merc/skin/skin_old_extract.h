// skin_old.h -- Build 9's skinning path, extracted VERBATIM from
// phase1/spike2-b9/source/main.c (mat4 helpers, procedural idle
// composeBones, and skinMerc) for the host correctness bench.
// The only edits are mechanical: GSPGPU_FlushDataCache is stubbed by
// the bench, and the globals/types live in bench_skin.c.
static void mIdent(float* m)
{
	memset(m, 0, 16 * sizeof(float));
	m[0] = m[5] = m[10] = m[15] = 1.0f;
}
static void mMul(float* o, const float* a, const float* b) // o = a * b (b applied first)
{
	float r[16];
	for (int i = 0; i < 4; i++)
		for (int j = 0; j < 4; j++)
		{
			float s = 0.0f;
			for (int k = 0; k < 4; k++)
				s += a[i * 4 + k] * b[k * 4 + j];
			r[i * 4 + j] = s;
		}
	memcpy(o, r, sizeof(r));
}
static void mTrans(float* m, float x, float y, float z)
{
	mIdent(m);
	m[3] = x; m[7] = y; m[11] = z;
}
static void mRotX(float* m, float a)
{
	mIdent(m);
	float c = cosf(a), s = sinf(a);
	m[5] = c; m[6] = -s; m[9] = s; m[10] = c;
}
static void mRotY(float* m, float a)
{
	mIdent(m);
	float c = cosf(a), s = sinf(a);
	m[0] = c; m[2] = s; m[8] = -s; m[10] = c;
}
static void mRotZ(float* m, float a)
{
	mIdent(m);
	float c = cosf(a), s = sinf(a);
	m[0] = c; m[1] = -s; m[4] = s; m[5] = c;
}
// Rotation about an arbitrary pivot: T(p) * R * T(-p), axis 0=X,1=Y,2=Z.
static void mRotPivot(float* m, const float* pivot, int axis, float a)
{
	float T[16], R[16], Ti[16], tmp[16];
	mTrans(T, pivot[0], pivot[1], pivot[2]);
	mTrans(Ti, -pivot[0], -pivot[1], -pivot[2]);
	if (axis == 0) mRotX(R, a); else if (axis == 1) mRotY(R, a); else mRotZ(R, a);
	mMul(tmp, T, R);
	mMul(m, tmp, Ti);
}

// ---- Procedural idle (animation-design.md SS4) ------------------------------
// Pivots in metres, model space, estimated from the FR3 vertex clusters.
static const float PIV_LSH[3] = { 0.325f, 1.540f, -0.170f };
static const float PIV_LEL[3] = { 0.576f, 1.545f, -0.187f };
static const float PIV_LHA[3] = { 0.920f, 1.533f, -0.160f };
static const float PIV_RSH[3] = { -0.272f, 1.537f, -0.173f };
static const float PIV_REL[3] = { -0.613f, 1.546f, -0.186f };
static const float PIV_RHA[3] = { -0.911f, 1.534f, -0.166f };
static const float PIV_NECK[3] = { 0.062f, 1.443f, 0.068f };
static const float PIV_CHEST[3] = { 0.0f, 1.294f, 0.0f };
static const float PIV_BIRD[3] = { -0.337f, 2.246f, -0.293f };
static const float DEG = 0.0174532925f;

static float bones[MERC_MAX_BONES][16];

static bool boneIn(int i, int lo, int hi) { return i >= lo && i <= hi; }

static void composeBones(float t)
{
	// Sway: whole body about the ground origin (feet are at the pivot).
	float sway[16], rx[16], rz[16];
	mRotZ(rz, 0.35f * DEG * sinf(t * (2.0f * (float)M_PI / 4.7f) + 1.1f));
	mRotX(rx, 0.50f * DEG * sinf(t * (2.0f * (float)M_PI / 5.9f)));
	mMul(sway, rz, rx);

	// Breath: b in [0,1], 3.6 s cycle.
	float b = 0.5f - 0.5f * cosf(t * (2.0f * (float)M_PI / 3.6f));
	float rise[16];
	mTrans(rise, 0.0f, 0.010f * b, 0.0f);
	float rock[16];
	mRotPivot(rock, PIV_CHEST, 0, 0.6f * DEG * b);

	// Arm chains (bind-space composition: elbow total = Rsh * Rel,
	// hand total = Rsh * Rel * Rha; rightmost applies first).
	float phR = t * (2.0f * (float)M_PI / 4.0f);
	float Rsh[16], Rel[16], Rha[16], tmp[16];
	mRotPivot(Rsh, PIV_RSH, 2, 2.2f * DEG * sinf(phR));
	mRotPivot(tmp, PIV_RSH, 0, 0.8f * DEG * sinf(phR + 0.7f));
	mMul(Rsh, Rsh, tmp); // shoulder total = Rz * Rx (Rx applied first)
	mRotPivot(Rel, PIV_REL, 2, 1.5f * DEG * sinf(phR - 0.6f));
	mRotPivot(Rha, PIV_RHA, 2, 1.0f * DEG * sinf(phR - 1.1f));
	float Relbow[16], Rhand[16];
	mMul(Relbow, Rsh, Rel);
	mMul(Rhand, Relbow, Rha);
	float Lsh[16], Lel[16], Lha[16], Lelbow[16], Lhand[16];
	float phL = phR + 0.4f;
	mRotPivot(Lsh, PIV_LSH, 2, 0.55f * DEG * sinf(phL));
	mRotPivot(Lel, PIV_LEL, 2, 0.38f * DEG * sinf(phL - 0.6f));
	mRotPivot(Lha, PIV_LHA, 2, 0.25f * DEG * sinf(phL - 1.1f));
	mMul(Lelbow, Lsh, Lel);
	mMul(Lhand, Lelbow, Lha);

	// Head: nod + tilt about the neck; lagged copy for hair/ponytail.
	float hnod = 0.8f * DEG * sinf(t * (2.0f * (float)M_PI / 5.1f) + 0.5f);
	float htilt = 1.2f * DEG * sinf(t * (2.0f * (float)M_PI / 6.7f));
	float Head[16], ha[16], hb[16];
	mRotPivot(ha, PIV_NECK, 0, hnod);
	mRotPivot(hb, PIV_NECK, 2, htilt);
	mMul(Head, hb, ha);
	float tl = t - 0.33f; // secondary-motion lag
	float hnod2 = 0.8f * DEG * sinf(tl * (2.0f * (float)M_PI / 5.1f) + 0.5f) * 1.2f;
	float htilt2 = 1.2f * DEG * sinf(tl * (2.0f * (float)M_PI / 6.7f)) * 1.2f;
	float HeadLag[16];
	mRotPivot(ha, PIV_NECK, 0, hnod2);
	mRotPivot(hb, PIV_NECK, 2, htilt2);
	mMul(HeadLag, hb, ha);
	// Bird: rides the head, plus its own sway about its base.
	float Bird[16];
	mRotPivot(ha, PIV_BIRD, 2, 1.5f * DEG * sinf(t * (2.0f * (float)M_PI / 2.3f) + 2.0f));
	mRotPivot(hb, PIV_BIRD, 0, 1.0f * DEG * sinf(t * (2.0f * (float)M_PI / 3.1f)));
	mMul(Bird, ha, hb);
	mMul(Bird, Head, Bird); // Bird = Head * (bird-local sway)

	for (int i = 0; i < merc_bones; i++)
	{
		float* B = bones[i];
		// Base: sway for everything (staff included -- it is planted at
		// the sway pivot, so its base slides by millimetres at most).
		memcpy(B, sway, sizeof(sway));
		bool staff = boneIn(i, 35, 39);
		bool riseSet = (i == 4 || i == 74 || boneIn(i, 5, 27) || boneIn(i, 42, 65));
		bool rockSet = (boneIn(i, 4, 27) || boneIn(i, 42, 65));
		if (!staff)
		{
			if (riseSet)
				mMul(B, sway, rise); // B = sway * rise
			if (rockSet)
			{
				mMul(tmp, B, rock);
				memcpy(B, tmp, sizeof(tmp));
			}
		}
		// Articulation (rightmost = applied first, in bind space).
		const float* chain = NULL;
		if (i == 20) chain = Rsh;
		else if (i == 21) chain = Relbow;
		else if (i == 22 || boneIn(i, 60, 65)) chain = Rhand;
		else if (i == 17) chain = Lsh;
		else if (i == 18) chain = Lelbow;
		else if (i == 19 || boneIn(i, 49, 59)) chain = Lhand;
		else if (boneIn(i, 5, 8) || i == 15 || i == 16) chain = Head;
		else if (boneIn(i, 9, 14) || i == 47 || i == 48) chain = HeadLag;
		else if (boneIn(i, 42, 46)) chain = Bird;
		if (chain)
		{
			mMul(tmp, B, chain);
			memcpy(B, tmp, sizeof(tmp));
		}
	}
}

// Skin the model into merc_dyn (harness vertex format), then apply the
// model->world placement (yaw + translation). Timed by the caller.
static void skinMerc(void)
{
	// Model->world: T(SAGE_POS) * Ry(SAGE_YAW)
	float W[16], Ry[16], Tp[16];
	mRotY(Ry, SAGE_YAW);
	mTrans(Tp, SAGE_POS[0], SAGE_POS[1], SAGE_POS[2]);
	mMul(W, Tp, Ry);

	for (u32 vi = 0; vi < merc_vcount; vi++)
	{
		const merc_vert* v = &merc_src[vi];
		float px = 0.0f, py = 0.0f, pz = 0.0f;
		for (int k = 0; k < 3; k++)
		{
			float w = v->weights[k];
			if (w == 0.0f)
				continue;
			const float* M = bones[v->mats[k]];
			px += w * (M[0] * v->pos[0] + M[1] * v->pos[1] + M[2] * v->pos[2] + M[3]);
			py += w * (M[4] * v->pos[0] + M[5] * v->pos[1] + M[6] * v->pos[2] + M[7]);
			pz += w * (M[8] * v->pos[0] + M[9] * v->pos[1] + M[10] * v->pos[2] + M[11]);
		}
		vertex* o = &merc_dyn[vi];
		o->position[0] = W[0] * px + W[1] * py + W[2] * pz + W[3];
		o->position[1] = W[4] * px + W[5] * py + W[6] * pz + W[7];
		o->position[2] = W[8] * px + W[9] * py + W[10] * pz + W[11];
		o->texcoord[0] = v->uv[0];
		o->texcoord[1] = v->uv[1];
		o->color[0] = v->rgba[0] / 255.0f;
		o->color[1] = v->rgba[1] / 255.0f;
		o->color[2] = v->rgba[2] / 255.0f;
	}
	GSPGPU_FlushDataCache(merc_dyn, sizeof(vertex) * merc_vcount);
}
