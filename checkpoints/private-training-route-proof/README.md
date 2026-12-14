# Geyser Rock training evidence verifier

This host tool checks a private, completed Azahar replay against its exact
executable. It checks real save provenance, controller commands, consecutive
states, original Blue Eco door/pond progress, four earned Cells, original
lift and portal, and rendering/control in Sandover. It fails closed on an
unfinished lane. A verified emulator run is not a CIA install or a hardware
benchmark.

Run the included synthetic checks with
`python test-normal-training-receipt.py`. No proprietary assets, emulator
or saves are required for these tests. For real verification use
`python verify-normal-training-receipt.py --help`. It reads the local
observer records; original assets and replay states stay private.
