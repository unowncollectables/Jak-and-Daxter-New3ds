# Geyser Rock early depth decision and the next throughput experiment

## Decision

Keep explicit PICA early depth disabled, including on the 253 verified opaque sparse draws. The control path, effect order and reset writes are established. The hardware history invariant needed to make this optimization safe is missing. No game path, setting, raw GPU write, effect or asset was changed. No emulator pixel comparison is offered as evidence that early rejection works.

## Exact observations

The earlier comparison retained hashes but discarded the two original command buffers. One bounded, stock-only File1 checkpoint added a copy of the immediately preceding command list and its three GX submissions before the SDK reused their storage. view-6.txt records one pass. The six comparison passes were never rerun. This is a new linked diagnostic on the verified patch-39 reconstruction. depth-source.txt pins the exact delivered reference, libraries and research ELF. The earlier and new frame-120 command hashes differ. Phase fields 3, 8, 9, 14, 15 and 38 differ across launches, including elapsed time, cloud and sky. The camera, PVS, all 512 terrain tuples, sparse shader upload, D24S8 target, material eligibility and unmasked viewport passed the same checks. No cross-launch pixel equivalence assumed.

depth-state.json archives the two list hashes, GX descriptors, register positions and all 630 draw trigger, effect and category associations for frame 120. Frame 119 has matching trigger locations and depth, stencil, alpha and blend boundaries. Both list lengths were 146512 bytes. The prior frame tag captured at command issue was 119. Only frame 120 has the full authenticated geometry and material witness. These are CPU-issued packets, not internal PICA state readbacks.

| Zero-based command word | Both 119 and 120 |
|---|---|
| Before list | GX memory fill of 384000 bytes each at 0x1f000000 and 0x1f300000, RGBA clear 0x203040ff and depth/stencil zero |
| 0 | 0x110 framebuffer invalidate, value 1 |
| 2 to 19 | Depth and color addresses, 240 by 400 resolution, D24S8 format 3, RGBA8, read/write gates 15,15,3,3 |
| 28 | Scissor disabled |
| 80 through 31834 | 52 effect blocks beginning at register 0x104. Each also writes 0x62=0, 0x118=0, 0x61=1, 0x6a=0 at offsets +18, +20, +22, +24 |
| 36620, 36622, 36624, 36626 | Flush 0x111, invalidate 0x110, trigger early clear 0x63, list end 0x10 |
| After list | One 240 by 400 mono top transfer with flags 0x1000. Destination alternates 0x3008ca00 then 0x30000000 |

There is one early clear at the end of each list and none at the beginning. The ordinary memory fill, framebuffer invalidation and early clear are three distinct operations. The reference at the preceding clear is zero. An early-depth data write sets the clear value. Neither changing that field nor enabling testing issues a new clear. No evidence here establishes the physical contents of the early-depth store after a disabled period.

### Ordered passes

| Draw ordinal | Count | Late state |
|---|---:|---|
| 0 | 1 | Sky, GREATER, full writes |
| 1 to 2 | 2 | Additive cloud, GEQUAL, full writes, alpha test disabled |
| 3 to 510 | 508 | Sparse terrain, GREATER, full writes, 404 alpha > 37 and 104 untested |
| 511 | 1 | Blended pond, GREATER, color writes only |
| 512 to 545 | 34 | GREATER, full writes, alpha > 15 |
| 546 to 629 | 84 | GREATER, full writes, alpha disabled |

Stencil test 0xff000010 is disabled, ops zero. All 96000 stencil bytes read zero. Depth map mode is Z, scale -1, offset zero. Ordinary 0x1f61 is strict GREATER with RGBA and depth writes. Only 0x1f71 on the two clouds is GEQUAL. The eligible 253 terrain draws form 47 separate runs interleaved with other materials, including 151 excluded alpha-tested draws. Those 151 are not all proven to have holes. Conservative admission does not rely on any of them. Zero history contamination from alpha failures or no-write draws would need an independent guarantee. An early accept must still run the normal alpha, stencil, depth, blend and write path.

### Linked audit

In exact 64945, C3D_Init calls C3D_EarlyDepthTest at 0x4d4374. The setter at 0x4d51f8 stores enable, function and reference separately from normal depth and alpha. C3D_FrameBufClear calls GX_MemoryFill at 0x4d5750 or 0x4d5780. C3Di_UpdateContext calls C3Di_FrameBufBind at 0x4d4538 and C3Di_EffectBind at 0x4d4864 before primitive issue. C3D_FrameEnd calls C3Di_SplitFrame at 0x4d5f30, which conditionally appends flush, invalidate and early clear when drawing occurred, then calls GPUCMD_Split. GX_ProcessCommandList is issued at 0x4d5f4c. This order was checked against the observed writes. The installed enums use ordinary GREATER=6 and GEQUAL=7 but early GREATER=1 and GEQUAL=0. Copying the ordinary function code would be incorrect.

The upstream [effect setter and binder](https://github.com/devkitPro/citro3d/blob/master/source/effect.c), [context update](https://github.com/devkitPro/citro3d/blob/master/source/base.c) and [framebuffer binding](https://github.com/devkitPro/citro3d/blob/master/source/framebuffer.c) corroborate this division. The [3dbrew register reference](https://www.3dbrew.org/wiki/GPU/Internal_Registers#GPUREG_EARLYDEPTH_FUNC) documents the two enables, function, 24-bit clear value and trigger. These sources do not establish a per-tile reduction rule, effective comparison precision, rounding, late-test preservation or history updates across enable transitions. Exact local instructions and packets take precedence over upstream master.

### Why even a looser comparison is conditional

For reversed depth let D be the current committed D24 sample and N the new D24 sample. Suppose q is the same monotone quantizer on both and the early reference E is never greater than the minimum q(D) over every sample the comparison represents. N > D would imply q(N) >= E. An early GEQUAL can then conservatively let ties reach ordinary strict GREATER. Correctly ignoring a successful intervening GREATER write only weakens a valid lower bound while depth is monotone. A bound from a different buffer, a failed alpha test or the closest neighboring sample need not be valid. A mismatch between rounding the stored and incoming depths can also violate this argument. Clearing before each run would not establish how new history is formed inside the run.

depth_logic.py exhausts 19200 normal-pass cases with two toy samples and five shared quantizers. GEQUAL under the stated assumptions misses zero. Coarse strict GREATER incorrectly rejects 5808. Under the actual projection, illustrative rounded D24 values 130562 and 130564 both reduce to 510 after eight low bits are dropped. Different rounding on the stored side can make even GEQUAL fail. These examples show what must be proved and do not assert a PICA implementation. depth_negative.py rejected 75 trace corruptions and exercised five geometry controls. See depth-validation.txt.

## Higher-ceiling intervention to measure

Test rejection of later indexed groups using a conservative representation of earlier opaque terrain, preserving order and every selected producer. This attacks vertex processing, primitive setup and overdraw together. The supplied moving-camera 64945 residual fence of 167.708 ms out of 194.954 ms is the motivation. There are no per-generation physical timings linking those numbers to this view. A pure triangle-proportional thought experiment would require about 54.8% of the residual to close the 91.861 ms gap. The result below cannot support a 2x prediction.

* depth_opportunity.py uses the actual 508 sparse ranges and only earlier admitted opaque or unconditional writers. It covers 490095 modeled centers. The broader previous texture-minimum model also counted 21 other alpha-tested draws. For 128-triangle groups, full earlier depth modeled 140976 hidden triangles. Retaining only triangles covering 16 or more centers drops that to 14887. A cheap large-face proxy loses most of the opportunity.
* depth_boundary.py tested exact edge cancellation modulo two on complete earlier blocks. With 128-triangle blocks and a one-pixel exposed-edge guard it retained just 11244 modeled hidden triangles for 128-triangle queries at 120578 boundary edges. Reject that representation as a first implementation.
* depth_prefix.py selected whole earlier draws by marginal loss per source triangle, biased to this view. It then recomputed the result with selected draws always kept. Sixteen ordinals 43, 68, 69, 70, 121, 122, 124, 157, 158, 159, 178, 272, 312, 313, 314, 315 account for 37169 triangles. Fifteen are authenticated opaque RGB8 and one unconditional. Each only contributes after its own submission. No final depth, stale frame, actor, cloud, pond or cutout contributes to a decision.
* The host tests conservative view-space interval boxes with two pixels of outward padding, near/far fallback, 5% reciprocal-depth separation and no reuse of previous camera results. Of 316912 original terrain triangles, 123743 are modeled behind those producers and a disjoint 22688 outside the viewport. Combined 146431 or 46.2%. These overlap previous trim opportunities and must not be added to them. The model would remove 193 entire calls and introduce 108 additional surviving runs, net 85 fewer terrain calls before implementation overhead. No list was modified. The cost of projecting and rasterizing 37169 source triangles on ARM is unknown.
* depth_check.py independently resampled all affected triangles. All 120957 modeled sample attempts at 21426 locations were behind prior selected depth. Final D24S8 was a one-way contradiction check only. Morton decoding with inverted viewport Y matched 35745 producer samples within 16 units compared with 16 in the wrong orientation. Two of 62969 producer locations fell over 128 units below prediction, worst 233, one overlapping proposed centers. The closest native final depth separation across the 1100 entire proposed hidden rectangles was still 6224 units. No failed rectangle. Later draws can conceal errors. Neither the final buffer nor modeled center coverage certifies a safe skip. The 5% and pixel guards are sensitivity parameters, not precision proofs.
* depth_sensitivity.py kept admissions fixed and recomputed the mask at six synthetic shifts or yaw changes. Hidden counts ranged from 116814 to 125769. Eight pixels of padding and a 20% margin at the original view left 96320. These are synthetic views with frozen submissions, not gameplay samples.

### Shortest discriminating next step

Start with the 16-producer set as a private shadow calculation. Measure CPU work separately and derive a guaranteed lower envelope for the actual projected producers. Validate against an isolated depth snapshot taken immediately after each producer prefix, before any candidate group or later actors can hide a hole. Preserve authentic material and order, bound screen rounding and depth, and default to keeping a group on any unresolved pixel, visibility, generation or material change. A tighter reference can disprove the shortcut without shipping or skipping anything. Only after safety is earned compare a stock and candidate list on frozen output and isolate exposed pre-P3D wait from transfer with the existing phase criteria. A per-frame full CPU raster or a cached camera decision is not authorized by this evidence.

### Recheck and cleanup

Use Python -B in this private folder with TEMP, TMP and TMPDIR under its tmp. depth_audit.py rechecks held linked symbols and metadata. depth_logic.py, depth_negative.py, depth_opportunity.py, depth_prefix.py, depth_boundary.py, depth_sensitivity.py and depth_check.py run without a new checkpoint. Full raw validation requires the ephemeral trace. Its provenance is probe.py prepare, depth_build.py, depth_run.py, depth_audit.py capture, depth_negative.py capture and depth_check.py native. view-6 verified the seed and all 1013 staged inputs after exit. depth_cleanup.ps1 verified the private inventory and removed temporary ELF, copies, original game buffers, commands and staging. See depth-cleanup.txt. No installer, shared source, delivered package, user profile or save changes.
