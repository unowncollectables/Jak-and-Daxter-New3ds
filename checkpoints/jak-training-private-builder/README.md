# Private Geyser Rock test builder source

This is a source checkpoint, not an installer and not a release. It uses
the existing Ports Builder Python engine. No disc data, test save or
executable is included in this source checkpoint.

The wrapper requires Python 3.11+, the existing Ports Builder checkout,
the exact private asset checklist and matching port-code payload, and
port-converted files that the owner produced from their own game. An ISO
file is not a converted folder. The public Ports Builder GUI is unchanged;
this is a local command using that same build engine.

Supply an optional new folder only after verifying inputs. Use a folder
on your PC rather than the actual SD root. The wrapper never installs a
title or writes directly to existing saves, and refuses to build over an
existing folder. It checks all files against the pinned checklist before
copying and verifies destination contents afterward. On failure it removes
only the incomplete folder created by this invocation.

Run `python build-jak-training-test.py --help` for the inputs. Use
`--overlay-folder` for a separate output from a local converter; when
multiple folders hold the same filename, the last named folder wins.
A wrong hash in that folder is an error, never a silent fallback.
Do not share the resulting SD files or point a public upload at them.

## Verification recorded with this checkpoint

- The exact pinned emulator candidate's ARM code was regenerated as a
  code-only CIA with MakeROM and reassembled byte-for-byte through the
  existing Ports Builder, with no RomFS. The production-shaped test payload
  is separate from the old do-not-install smoke version.
- The matching 889 privately prepared inputs verified read-only across
  a base and two separate local conversion folders. The resulting
  copy requires approximately 360 MB plus free-space headroom.
- Twelve disposable cases using short synthetic input files passed,
  including real Builder copying and output hash verification,
  overlay precedence, bad digests, existing-folder preservation,
  excluded saves, and incomplete-folder rollback.
- A full 889-file output copy and the emulator and console tests of the
  resulting CIA are not claimed here. This does not change the exact
  game build or replace the ongoing normal Geyser Rock acceptance test.
