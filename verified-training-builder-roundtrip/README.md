# Code-only training preview: Ports Builder round-trip

This checkpoint is verification source, not a release or an installer.
Use the exact qualified ARM ELF, existing authored icon, and New 3DS
RSF on a private copy. The preview packager checks the ARM layout and
the original heap words, preserves the 48 MiB linear-heap setting, and
verifies the title, version, single content entry, and ExeFS hashes of
the output. It requires no disc image. It rejects RomFS, and the
validated ExeFS contains only port code and the authored icon.

The smoke test used Project_CTR MakeROM v0.18.4. It passed with the
existing Ports Builder Python assembler unmodified: the local payload
rebuilt the code-only package byte for byte, and a one-byte change to
the program part was rejected. The experimental version used for this
local round-trip is not an installation or release version. The tool
does not install anything or write to an SD card.

The Ports Builder UI for Jak remains disabled in main. This test is
only the installer assembly, not the end-to-end extraction of assets
from an owned disc, gameplay validation, or a physical console test.
No disc data, executable, cartridge or installable package is included
in this source checkpoint.
