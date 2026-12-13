# Check the staged Geyser Rock reward media
The normal first Power Cell pickup can increment the ledger and write the
autosave before requesting the original celebration animation. A test SD
missing the original animation stream was still able to save, but the
celebration kept retrying and never reached the visible continue prompt.
A voice file is not a substitute for the animation stream with the same name.

Run before launching Azahar or building an SD payload from the owned disc:

```sh
python3 source-only-native-reward-preflight/verify-first-reward-staging.py /path/to/jak3ds
python3 source-only-native-reward-preflight/test-reward-preflight.py
```

This verifies the original FUCV3 and FUCV7 animation and English voice files
against the existing US Rev 1 metadata. It does not copy any disc content,
modify any save, or change the game binary. For another game revision or
language, verify the corresponding original asset metadata separately.
