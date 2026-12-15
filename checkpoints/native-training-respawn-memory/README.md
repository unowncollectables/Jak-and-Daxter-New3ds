# Native Training respawn memory fix

The ARM runtime can put a method-missing function into virtual slot 13 before the original entity loader uses the same slot as an entity-info cache. When treated as data, the function body can produce a negative heap request and allow a newly spawned actor to overlap the live HUD.

Stage `gk-source-entity-info.c` in the 3DS source directory and run `python typed-entity-info.py source/gkslice.s` on the existing generated ARM source. The transform preserves the original lookup and valid typed cache hits (including cached misses). A non-record goes through the original table lookup. The native heap also rejects requests larger than its address arena, including negative signed values, before updating the allocation records. Do not commit generated ARM source or game data.

The exact integrated Azahar replay completed 18,500 host frames on December 15, 2026, using a disposable local Training save. Before the patch, the same replay corrupted the Power Cell HUD and crashed when Jak respawned. With the fix, Jak fell through a weak spot in the level twice, respawned twice without crashing, and could move again. The collision holes, crate interactions, full game progression and physical New 3DS are not verified. No new installer is included.

Tested 3DSX SHA-256: `96e85af997c67ab801ac18e7b828035888eb5800bf5353b9c3a5dcbb4e8320a3`. A standalone host check of the typed cache passed ASan and UBSan:
```sh
cc -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined -I/path/to/3ds/source check.c gk-source-entity-info.c -o check
./check
```
