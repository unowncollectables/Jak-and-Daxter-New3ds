# Restore native boundary registration without quoted pairs

The original unmodified templates produce 168 typed rows. The original
static template macro reverses the rows, and the native constructor
prepends each object. Both behaviors matter: the live list must be in the
original declaration order. The generated functions reproduce that order
using the original load-boundary constructor, typed member writes, and
separate symbolic or string operands. They do not call any crossing action,
hardcode a Beach exit, or write a continue point while installing.

This is a compiler-checked bootstrap, not a playable transition fix.
Host tests cover input rejection, exact numeric types, absent commands,
reverse construction order, and bounded groups of eight constructors.
The complete 168-row output compiled to an OpenGOAL object under the
pinned host compiler using the original boundary structures and method
signatures with a compile-only four-float vector declaration. This does
not attest to ARMv6 codegen, memory allocation, or runtime execution.

1. Feed the authorized local original load-boundary-data source into
   `export_typed_level_boundaries.py` and then run
   `emit_native_load_boundaries.py PRIVATE.json PRIVATE.gc`.
2. For a host static check, compile the emitted source with the original
   boundary-h structural definitions and type information available. Do
   not pass the retail data, emitted files, test binaries, or save banks
   into source control.
3. Before integration, compile with the port's ARMv6 compiler and test
   list traversal and lifetimes during boot, ensuring installer invocation
   after native heap initialization and before the first stock boundary
   update. The source is not invoked automatically. In Azahar verify all
   rows and the original walk from Sandover to Beach on the same save,
   in both directions, without a diagnostic relocation or display command.
4. The stock update seeds camera/target positions and only checks when the
   level's boundary switch is enabled. Verify this path independently;
   a resident Beach asset and a populated list do not prove activation.
