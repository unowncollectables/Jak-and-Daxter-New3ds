# Verify Geyser Rock's original Scout Fly reward media
The seven-Fly Power Cell uses FUCV2. The original game needs both its
animation (.STR) and matching English voice (.VAG). The same-named voice
alone can leave the original scene waiting for an animation that never arrives.

Run before a full Geyser Rock playthrough with an SD payload built from
the owner's USA Rev 1 disc:

```sh
python3 source-only-native-scout-reward-preflight/verify-geyser-reward-staging.py /path/to/jak3ds --include-scout-reward
python3 source-only-native-scout-reward-preflight/test-geyser-reward-preflight.py
```

Checks all three known Geyser Rock reward pairs, including their original
hashes and stream/header structure. Without the opt-in, the same check
still covers only the two early reward pairs. This reads staged files, not saves,
and does not supply assets or change the executable.
