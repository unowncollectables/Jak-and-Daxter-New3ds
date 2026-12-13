# Original Geyser Rock ambient loops on the same build

Apply the zero-fuzz delta inside the v179 cumulative `source/` directory.
It adds exact original SBK repeat-end/start relationships and rejects
missing or ambiguous original loop delimiters. The first PCM prologue
and loop tail are distinct. Looping effects use a reserved voice pool
separate from one-shot effects and from the existing cinematic channel.
Original stop and group commands stop the corresponding voices;
CSND pause mutes the advancing cursor, rather than claiming a native
pause/resume position model. The source-only tests have no game data.

The exact candidate d49c4053a875a7aaf517ee2ff72de426510753a8273364e090c54699a32c9d86
built and replayed in Azahar from ordinary title/load and the original
Geyser Rock area. CSND accepted both native ambient grains with the
actual original first block/loop start (PCM sample 28) on distinct
channels. At the two original-pitch rates the loop periods were about
8.85 s and 1.38 s. A further neutral window measured 678,876 nonzero
sample frames without added clipping. The same run accepted native
grass footsteps and landings on independent voices, and exited 0/0.
This establishes real playback, not isolated loop seam or mix parity,
complete music, later area sound, NDSP verification or physical hardware.
