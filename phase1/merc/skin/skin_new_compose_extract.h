// skin_new_compose_extract.h -- Build 10's composeBones, extracted
// VERBATIM from phase1/spike2-b10/source/main.c for the host bench.
// bench_skin.c includes it with `bones`/`composeBones` macro-renamed
// to bonesF/composeBonesFast so both versions coexist; the bench
// memcmps the two palettes over the whole idle cycle.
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

	// Build 10 hoisting: SR = sway*rise and SRR = SR*rock are the same
	// for every bone, but Build 9 recomputed them inside this loop
	// (two matmuls for each of ~50 bones). Hoisting performs the same
	// operations on the same values, so every composed bone matrix is
	// bit-identical to Build 9's (the host bench memcmps the full
	// palette over the whole idle cycle -- skin-optimisation.md).
	float SR[16], SRR[16];
	mMul(SR, sway, rise);
	mMul(SRR, SR, rock);

	for (int i = 0; i < merc_bones; i++)
	{
		float* B = bones[i];
		bool staff = boneIn(i, 35, 39);
		bool riseSet = (i == 4 || i == 74 || boneIn(i, 5, 27) || boneIn(i, 42, 65));
		bool rockSet = (boneIn(i, 4, 27) || boneIn(i, 42, 65));
		// Base: sway for everything (staff included -- it is planted at
		// the sway pivot, so its base slides by millimetres at most).
		// (rockSet is a subset of riseSet, and staff bones are in
		// neither set, so these branches reproduce Build 9's sequence
		// of values exactly.)
		if (!staff && rockSet)
			memcpy(B, SRR, sizeof(SRR)); // (sway * rise) * rock
		else if (!staff && riseSet)
			memcpy(B, SR, sizeof(SR));   // sway * rise
		else
			memcpy(B, sway, sizeof(sway));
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
