# Keep the original title art queue moving
Apply this authored patch only to the matching reconstructed title
diagnostic with the original font and typed native input bridge. The
stock art-control methods and guest ABI must match. No package or game
assets are supplied.

The original second logo stream has 15 parts. Early START reproduced
an active older part ahead of the next already-linked locked part.
Replaying the adjacent swap passed the initial obstruction but confirmed
the three-slot queue could then fill with already-seen equal-priority
parts, so the stock push could not admit the next real request.

For only the actual sequential request in the original logo-intro-2
stream, the hook recognizes same-owner, unreserved, typed request and
buffer records. It can retire one stale unbuffered older third record,
and the original spool-push admits its own next request. Existing
bounded update repair lets the stock code activate the next linked
part. Neither callback seeks, fabricates an art request or changes
progress, input or saves. The separate idle logo-loop is unchanged.

Sanitizer fixtures passed for sequential ordering, byte-bounded record
changes and refusal controls. ARM native link passed. A cold Azahar
replay linked all 15 stock parts and visibly opened the original main menu, beyond the part 4
stall. New Game, physical hardware and a combined package are separate checks.
