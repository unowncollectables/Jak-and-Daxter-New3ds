# New Game through a normal save slot

Replace the earlier native card service with these three source/fixture
files. The typed original progress process now binds the service at the
New Game save selector as well as Load Game. The original GOAL save
serializer and 64-byte preview pass through unchanged. The service first
writes a temporary bank, closes it, and rereads and compares every byte
before rotating it into the less recent bank. The newest previously valid
bank stays unchanged even if the temporary write, validation or rename
fails. A fresh slot begins at generation 1.

- The standalone fixture passed generation rotation, earlier-bank safety,
  bad-checksum recovery, invalid ABI detection, failed rename and cold load.
- The unchanged original New Game and slot 1 controls created a 67,584-byte
  generation 1 bank in Azahar. A separate verifier passed its checksum,
  duplicated headers, and unmodified initial game flags.
- An independent emulator boot decoded that same bank via Load Game and
  entered Training, with the file unchanged. Later in the entry transition,
  a native state callback was unbound, so uninterrupted cold play is not
  established. No physical New 3DS proof. The full voiced opening still needs
  verification in the integrated port.
