# Preserve native GOAL symbol identities across original DGO loading

Static fixups from the existing GOAL program and the original data linker
previously chose the same first spare native symbol slot. The linker could
then accidentally rename a valid stock state. The exact gate switch still
pointed at its original state object, but the name read back as the
unrelated `continue-name` after a cold original load. The correction
registers the static quoted names and hands the remaining table tail to the
DGO linker, which shares a cell when the original name already exists.

The test candidate preserved the original live-eye/HUD source and the
previous additive gate. Exact 3DSX SHA-256:
`ee4cf44edc8fac80c48d0db63b8f3227282608c7279658dc7cc11699fa485c2f`.
On cold Azahar startup, normal title/Load Game, and live Geyser Rock with
ordinary controls, the same gate switch read back as `basebutton-up-idle`.
All four stock Training task bits were separately read and were complete
(92–95, status 0x120); no task bits were changed. Ground approach, a
punch/jump, and B use were not enough to trigger the original switch
event in this build. No natural Sandover crossing is claimed.

The box labels and input behavior are not substitutes for actual original
game events. The next test should verify stock touch/attack contact at the
switch and the resulting child process, then the actual travel and
regained movement. No physical New 3DS result.
