# Training visibility decision, ARM32 correction

v148 verified the original TRA.VIS name, file open and native compressed
data transfer. The Orb still had no process in that version. With the
correct original bit set, the ARM32 translation was still returning false
because the PS2 renderer tests bit 63 after shifting a signed byte by
56–63, while an ARM logical shift that large produces zero.

The strict source recipe changes that method only to shift by 24–31 and
test bit 31. This uses the same original visibility decisions. It does not
enable a visibility bypass or spawn an actor. The executable patch has
been built, and the portable test compares all 2,048 byte/selector pairs.
End-to-end gameplay and physical hardware verification remain separate.

Run `repair-original-arm-visibility-sign-test.py` on the cumulative
generated ARM source before rebuilding. It refuses an unexpected function
body and will not overwrite its input or an existing candidate.
