# Private cumulative test build 64935

## Exact package checks

The owner-local Ports Builder package contained one CIA and 646 SD files. The contents were extracted into an empty Azahar profile; the launched CXI was derived from the CIA inside this exact ZIP. The private ZIP is not published here.

Verified package members:

- `cias/Jak-and-Daxter-64935.cia`
- `jak3ds/money-lod0.j3da`, `jak3ds/money-lod0.j3dl`, and `jak3ds/money-lod0.j3dm`
- `jak3ds/journal/field-journal.raw`, `jak3ds/journal/autosave-notice.raw`, and `jak3ds/journal/autosave-wait.raw`
- `jak3ds/SBK/COMMON.SBK` and `jak3ds/SBK/TRAINING.SBK`

| Item | SHA-256 |
| --- | --- |
| Owner-local ZIP | `be8a3e8c065baba155a7d22b3bb5dcc9e7cf4ce97d54bbdc30c0f565eef713e7` |
| CIA | `10adb8d95001a98fa76a48f35a5cf73a5f4c5afbadbbdabfde46e780067340b5` |
| Azahar replay CXI | `503ef2a360a5da001d624715f602c7ee9080255132dc8d05e67b5ff54409d49a` |

## Azahar acceptance

One clean boot went through the original title and New Game, the A/B/C/D1/D2 opening, then ordinary controller movement in Geyser Rock. The original Orb actor (AID 17604) awarded one Orb, queued the original pickup sound, and retired. The Field Journal drew the total changing from 0 to 1.

The two startup cues and D2 voice were released on the first rendered picture. The Beach cutaway drew its authored centered sky, moving waves, and original Power Cell from the game's placement data. Both Geyser Rock ambience loops were accepted. A Geyser Rock sample culled 233 of 663 terrain draw ranges; that count is not an FPS estimate.

The cutaway still shows a distant-water seam and does not establish PS2 water-effect parity. Later areas, full-game effects, and physical New 3DS performance and audio sync are outside this replay's coverage.

[Source-only checkpoints for the cumulative work](https://github.com/unowncollectables/Jak-and-Daxter-New3ds/tree/e0dbc47fd12920fd053a95809262b12c70b0a7bd/dot/checkpoints/jak-cumulative). All original disc data remains owner-local.
