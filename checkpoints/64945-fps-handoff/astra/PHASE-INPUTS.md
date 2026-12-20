# Private input contract for phase_probe.py

No reviewed handheld triplet is present. This is a future interface. The current linked A program generates JQ1 only. Do not fill unknown fields with assumptions.

## Descriptive review

Use schema JQ1-observed-1 for origin.json. The top-level fields are source set to owner-verified-New3DS, elf_sha256 matching armed-A-sites.json, device_profile, review_ref and arms. The last is an ordered array of one A or three A, B, A objects. Each contains unique capture_id, variant, log_sha256 of the complete input bytes, gen equal to [119,120,121] and interruption set to false. Pin the physical device, clock, software, data and operating conditions in external review. Source declarations and hashes bind records to that review, and cannot authenticate the review themselves.

## Controlled review

The fourth argument following A B A is a review directory containing review.json and nine raw final list files. Use A1-119.bin, A1-120.bin, A1-121.bin and corresponding B and A2 names. Use little-endian submitted bytes, including the SDK tail. These artifacts are private. Do not reconstruct missing hardware packets from the frozen pixel test or from an emulator.

Use the descriptive fields with schema JQ1-review-1. Add recorder_calibration_ref, null_triplet_ref, input_review_ref, prespecified and same_logging_path both true, and positive integer null_span_ticks, observer_jitter_ticks, log_jitter_ticks and pairwise_limit_ticks. Their interpretation is in PHASE-DECISION.md. Supply independent, reviewed conservative pairwise bounds in the same system tick units for every screened duration. No bounds are inferred by the analyzer.

Each arm also needs list_sha256, pose_fx, gpu_inputs and inherited_state. Each is an array of three SHA-256 digests in 119, 120, 121 order. The latter three bind the complete, ordered dynamic inputs, referenced memory and relevant starting state, independently reviewed for completeness. Provide logging_in_interval false only with reviewed evidence of no logging or flush in the issue-through-acquisition interval. pending_same_type must be unknown or excluded. Excluded requires a separate producer_ref. A pending indication is disqualifying. A callback timestamp is insufficient evidence of exclusion.

Tests use artificial timestamps and packet syntax fixtures in a temporary directory. No synthetic review is retained, and no raw packets from the pixel comparison are required.
