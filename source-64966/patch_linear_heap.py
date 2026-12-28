#!/usr/bin/env python3
"""Build 20 post-build step: raise the .3dsx linear heap 32 -> 48 MiB.

Why: Builds 17/19 dropped warrior/gambler/geologist/sharkey from the
village2 cast because loadMercFor() ran out of linear memory partway
through the cast (village2 geometry 27.84 MB + texcache textures
3.11 MB + cast buffers against the default 32 MiB linear heap).
Full investigation: phase1/village2/fallback-investigation.md.

How: __heap_size / __linear_heap_size are strong symbols baked into
libctru's 3dsx crt0 (a user definition fails the link with a multiple
definition), but they are plain u32 header words at the start of the
.3dsx code segment (+0x10 / +0x14), read by crt0 at startup to size
the heaps. This script patches the linear word in the built .3dsx
and verifies the result by re-reading it. It refuses to touch a file
whose current values are not the known defaults (24 MiB malloc heap)
or an already-patched linear size, so it can never silently corrupt
an unrelated binary.

Usage: patch_linear_heap.py <file.3dsx>   (run by the Makefile)
"""
import struct
import sys

MALLOC_HEAP_DEFAULT = 24 * 1024 * 1024
LINEAR_HEAP_DEFAULT = 32 * 1024 * 1024
LINEAR_HEAP_TARGET = 48 * 1024 * 1024


def main() -> int:
    if len(sys.argv) != 2:
        print("usage: patch_linear_heap.py <file.3dsx>")
        return 2
    path = sys.argv[1]
    with open(path, "r+b") as f:
        data = bytearray(f.read())
        if data[0:4] != b"3DSX":
            print(f"patch_linear_heap: {path}: not a .3dsx file")
            return 1
        header_size, reloc_hdr_size = struct.unpack_from("<HH", data, 4)
        code_off = header_size + 3 * reloc_hdr_size
        heap_off = code_off + 0x10
        linear_off = code_off + 0x14
        heap_size, linear_size = struct.unpack_from("<II", data, heap_off)
        if heap_size != MALLOC_HEAP_DEFAULT:
            print(
                f"patch_linear_heap: {path}: unexpected __heap_size "
                f"{heap_size} (expected {MALLOC_HEAP_DEFAULT}); refusing"
            )
            return 1
        if linear_size == LINEAR_HEAP_TARGET:
            print(f"patch_linear_heap: {path}: linear heap already 48 MiB")
            return 0
        if linear_size != LINEAR_HEAP_DEFAULT:
            print(
                f"patch_linear_heap: {path}: unexpected __linear_heap_size "
                f"{linear_size} (expected {LINEAR_HEAP_DEFAULT}); refusing"
            )
            return 1
        struct.pack_into("<I", data, linear_off, LINEAR_HEAP_TARGET)
        f.seek(0)
        f.write(data)
    # Verify by re-reading from disk.
    with open(path, "rb") as f:
        data = f.read()
    header_size, reloc_hdr_size = struct.unpack_from("<HH", data, 4)
    linear_off = header_size + 3 * reloc_hdr_size + 0x14
    linear_size = struct.unpack_from("<I", data, linear_off)[0]
    if linear_size != LINEAR_HEAP_TARGET:
        print(f"patch_linear_heap: {path}: verify FAILED ({linear_size})")
        return 1
    print(
        f"patch_linear_heap: {path}: __linear_heap_size "
        f"{LINEAR_HEAP_DEFAULT} -> {LINEAR_HEAP_TARGET} (32 -> 48 MiB)"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
