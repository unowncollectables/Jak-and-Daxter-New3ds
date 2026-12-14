# Keep room for the ordinary route test

The optional rolling save-state copy filled the temporary volume while
an otherwise healthy exact-build emulator session was still running.
This stopped the harness from reading complete probe responses. It was
not a retail save fault or evidence of a gameplay regression.

Set `JAK_QA_ROLLING_SPOOL` to the existing dedicated workspace state
spool for the combined training QA runner. The watcher checks capacity
before making an optional duplicate and leaves a 48 MiB reserve. A
full-volume race discards only an incomplete working copy, preserving
the last valid proof. The recovery validator still requires the
previous closed genuine controller run, unchanged exact executable,
snapshot digest, native position and recorded rewards.

A low-space synthetic fixture skipped the optional copy and a
higher-space fixture verified its byte-for-byte checkpoint. The real
same-build Azahar replay then recovered from an independently recorded
grounded checkpoint without using a warp. This patch does not touch
the game runtime, loaded original files, or native player saves.
