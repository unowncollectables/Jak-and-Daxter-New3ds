# Training portal recovery checkpoint

This is a source-and-tests checkpoint, not a numbered console build or a
release. Nothing in this directory changes the shipping build or the
default branch. It contains no game assets, saves, ROMs, installers, or
compiled outputs.

## What changed

The replacement scene renderer was not advancing the original warp
effect timer. The adapter keeps the stock transition in charge and
only advances a stalled timer for the original Training player and
effect, once per game clock. Existing stock progress, pause, and
other levels are left alone. The C implementation and host fixture
exercise those same conditions; the exact-image experiment uses the
ARM adapter.

## What was verified

- The host fixture covers expiry, pause, unrelated effects, and avoiding
  duplicate progress. The ARM fixture also invokes the original handler
  from a locally supplied exact executable.
- On the separate Azahar checkpoint built from the Build 250 preview,
  fresh Training still worked and insufficient progress kept the gate
  locked. A separate synthetic four-cell test save let ordinary controller
  inputs trigger the stock portal and move Jak inside Sandover.
- The Sandover view is still black after that transition. This is not
  proof of a full unassisted Training run, a complete Sandover renderer,
  or a physical New 3DS pass. Build 250 is still the Training preview.

## Reproduce locally

No game or installer is needed for the host fixture:

```sh
bash tools/training-portal-checkpoint/check-host.sh
```

For the emulator-only recovery, use an existing authorized exact Build 250
preview, Python 3, and GNU devkitARM tools:

```sh
bash tools/training-portal-checkpoint/restore-portal.sh /path/to/Jak-New3DS-Build250-Training-Preview.zip ./new-recovery
python3 ./new-recovery/portal-clock/test_private_arm_adapter.py  # Unicorn required
```

The restore script validates the inputs and verifies that the recovery
candidate matches the tested SHA-256. It refuses an existing output
directory. Do not install the output on physical hardware or commit it.
