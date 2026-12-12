# Materialize original Geyser Rock effect definitions

This source-only tool reads the owner's original North American Training DGO.
It packages typed native fields without running the disc's MIPS code.
Run next to the audit tool:

```sh
python3 build-geyser-original-effect-definitions.py /private/game/TRA.DGO /private/output/geyser-original-effects.j3fp
cc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
  gk-geyser-effect-defs.c gk-geyser-effect-materialize.c test-geyser-effect-defs.c -o /tmp/test-geyser-effect-defs
/tmp/test-geyser-effect-defs /private/output/geyser-original-effects.j3fp
```

The original data contains nine groups, 45 launchers, 302 group entries,
731 initialization records and a stock geyser sound definition. The private
package hashes to `0532ed6c5546c5a70803a0b4bc9d16ea7fbce1d09fab769882f1ecf98710a6d3`
for the tested disc. The reader verifies identity, bounds, links and canonical
wire format, then the materializer rebuilds original typed layouts in a
caller-owned EE staging arena. Tests verify every callback/sound relocation,
exact group inputs, rejection of modified data, and zero arena changes when
a callback cell is absent. Reader and materializer compile for ARM.

The data packet is not included. The runtime still needs to resolve the
authentic callback functions without stubs, commit the native table entries,
allow the original emitter type to inherit part-spawner, and render live
simulation output. Do not distribute the extracted effects or their assets.

The small optional-exit ARM diff is separately stacked on the prior native
HUD changes. Original New Game reached Geyser Rock, but a departing native
actor passed a false exit callback to an unconditional indirect ARM call.
This guard skips only the original false callback while leaving genuine
cleanup handlers and the original process removal in place; full fresh
integration validation remains separate.
