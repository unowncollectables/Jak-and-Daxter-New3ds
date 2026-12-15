# Shorter New Game diagnostic replay

This input schedule is an optional smoke test for the restored title/slot candidate, not a game change or a general replay for unrelated revisions. It uses stock START and two stock confirm presses. It moves the two confirmations forward rather than skipping any part of the title.

Compared in separate disposable Azahar profiles with the exact same candidate and verified inputs, the stream reached the normal stop after all 15 title parts, both runs wrote independently checksum-valid fresh saves with matching initial progression flags, and both hit the same collision fault after New Game requested the next level. Slot confirmation moved from frame 16,600 to 11,600; the emulator recorded the fault at about 81 and 65 seconds in those two runs. Save bytes need not be identical because the runs take different time. This is not a handheld FPS improvement, a successful opening cutscene, or a release.

Use the existing headless replay runner with `new-game-fast.keys` and a bounded frame budget. Use only disposable emulator save data. Check actual native menu progression, the ordinary log, and the save checksum; a timing schedule alone doesn't prove completion.
