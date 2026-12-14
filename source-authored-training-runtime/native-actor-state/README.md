# Native Geyser Rock actor initialization and state linking

Stack on the original visibility and entity-cache patches. Apply in this order:
1. `allow-linked-training-actor-initializer.diff`
2. `validate-linked-training-initializer-arm.diff`
3. `link-original-money-states-after-parent.diff`
4. `raise-original-actor-thread-capacity.diff` (integration candidate)

The stock actor birth still uses the original level, AID, visibility and
placement. A compiled initializer can be recognized only for an exact
registered process type and linked Training entity. Unbound dynamic classes
are not treated as registered; their effects are not claimed as restored.

The mono-slice top level encountered money states before their eco-collectable
parents. Disassembly of the exact baseline confirmed that stock inherit-state
read the fallback method (ARM instructions) as state data. The original
money wait, notice-blue and pickup overrides change only the code callback.
The patch re-links the five other handlers after both tables are populated.
Reference: [OpenGOAL's corresponding original money states](https://github.com/open-goal/jak-project/blob/acf0c39262c03b9df5f4e2b7ff377c593cd2ae88/goal_src/jak1/engine/common-obs/collectables.gc#L690-L748).

- V155 (SHA-256 `2f68627d4abc432b53449d56ce820e5632bc372d98c4f9896b65467a003ca30e`):
  real money initializer reached for AID 17601; then undefined-instruction
  crash entering the inherited wait state.
- V156 (SHA-256 `eb5cdbcf26211a3b28d8d3f0e87bb1763d96a7bc2bc34c9ab3176614026a834f`):
  original money state handlers linked, original initializer reached again,
  prior crash absent. The cold Training test found the ARM thread table full
  at 64 live contexts and failed movement. No pickup or rendering claim.
- V157 (SHA-256 `aa61745d2b52439390dc46328d7c5c542db980c0fb2c2f990b36f0733e850f8e`):
  expanded the lazily allocated host thread registry to cover the authentic
  actor population. This is not a fully accepted gameplay build.
- Portable UBSan test: from this directory run
  `python3 test-native-money-state-link.py /path/to/patched/source/gklite.c`.
  It invokes the actual production routine and checks all three states,
  their original code overrides, and all-or-nothing validation failures.

This is source only. No original assets, executables, test saves or logs.
