#!/usr/bin/env python3
"""Gives six functions of the engine text the game's own results.

  game_math.py corpus-b84.gc OUT.gc

The port's first builds replaced a few of the game's functions with plain
rewrites (phase1/spike2-b41/gklite/corpus.gc and tools/rung3/b84-title-*), and
the rewrites are what gkslice.s still holds. Compared form by form with the
pinned game source, these give other numbers than the game:

 vector-normalize!  scaled w with x, y and z; the game leaves w alone
 vector-cross!      put a's z into w, and read a and b again after it had
                    begun to write the result, so dst = a or dst = b was wrong
 vector+!           added the two w; the game stores 1
 vector+*!          a.w + b.w * scale; the game stores 1
 quaternion*!       four signs of the cross product were wrong (one in y, three
                    in z), so one turn after another was right only when the
                    first was no turn at all: once Jak leaned (a slope while he
                    ducks) rotate-toward-orientation! could not turn him back
                    and he lay on his side until something reset him
 fill-using-line-sphere (collide-cache)
                    counted the move's w as movement; the game shifts it out

A w that is not 0 in the first three rows of a bone adds the bone's place in
the world to its axes: the Jungle's snake, more than a million units long.
(vector-cross! leaves w undefined in the game: it is what the VU register held.
In the snake's code, and wherever a vector was normalized before, that is 0.)

(1.0 and 0.0 are written as their bits: a float constant would renumber the
static data of the whole text.)

make-slice.sh compiles the text before and after this; merge_slice.py takes the
functions that changed. Each rewrite must be found exactly as expected, or
nothing is written."""
import sys

CHANGES = [
    ('vector+!', 1, """  (set! (-> dst w) (+ (-> a w) (-> b w)))
""", """  (set! (-> (the-as (pointer uint32) dst) 3) #x3f800000)
"""),
    ('vector+*!', 1, """  (set! (-> dst w) (+ (-> a w) (* (-> b w) scale)))
""", """  (set! (-> (the-as (pointer uint32) dst) 3) #x3f800000)
"""),
    ('vector-cross!', 1, """  (set! (-> dst x) (- (* (-> a y) (-> b z)) (* (-> a z) (-> b y))))
  (set! (-> dst y) (- (* (-> a z) (-> b x)) (* (-> a x) (-> b z))))
  (set! (-> dst z) (- (* (-> a x) (-> b y)) (* (-> a y) (-> b x))))
  (set! (-> dst w) (-> a z))
""", """  (let ((cx (- (* (-> a y) (-> b z)) (* (-> a z) (-> b y))))
        (cy (- (* (-> a z) (-> b x)) (* (-> a x) (-> b z))))
        (cz (- (* (-> a x) (-> b y)) (* (-> a y) (-> b x)))))
    (set! (-> dst x) cx)
    (set! (-> dst y) cy)
    (set! (-> dst z) cz)
    (set! (-> (the-as (pointer uint32) dst) 3) 0))
"""),
    ('vector-normalize!', 1, """    (set! (-> vec w) (* (-> vec w) inv))
""", ''),
    ('quaternion*!', 1, """    (set! (-> dst y) (- (+ (- (* aw by) (* ax bz)) (* ay bw)) (* az bx)))
    (set! (-> dst z) (- (+ (- (* aw bz) (* ax by)) (* ay bx)) (* az bw)))
""", """    (set! (-> dst y) (+ (+ (- (* aw by) (* ax bz)) (* ay bw)) (* az bx)))
    (set! (-> dst z) (+ (- (+ (* aw bz) (* ax by)) (* ay bx)) (* az bw)))
"""),
    ('fill-using-line-sphere', 1, """         (> (abs (the int (-> arg1 z))) #x1000)
         (> (abs (the int (-> arg1 w))) 0))
""", """         (> (abs (the int (-> arg1 z))) #x1000))
"""),
]


def main():
    text = open(sys.argv[1], encoding='utf-8').read()
    for name, times, old, new in CHANGES:
        if text.count(old) != times:
            raise SystemExit(f"game_math.py: {name} is not the rewrite I know ({text.count(old)} found); nothing written")
        text = text.replace(old, new)
    open(sys.argv[2], 'w', encoding='utf-8').write(text)


if __name__ == '__main__':
    main()
