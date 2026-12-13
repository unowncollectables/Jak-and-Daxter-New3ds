"""Stage all original initial-area death animations from the matching local ISO.

This is intended for the existing ports builder's private asset stage.
It does not include game data or change an installed game or save.
"""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from runpy import run_path

CORE = run_path(str(Path(__file__).with_name("stage-single-disc-death-clip.py")))
LIMIT = 128*1024*1024

def verified_clips(file, total_bytes, expected, clips):
    read,files=CORE["iso_files"](file,total_bytes,set(expected)|set(clips))
    for key,want in expected.items():
        off,length=files[key]
        if length>48*1024*1024 or sha256(read(off,length)).hexdigest()!=want:
            raise ValueError("not the original revision required by the build")
    if sum(files[k][1] for k in clips)>LIMIT:
        raise ValueError("source stream set exceeds safe staging budget")
    result={}
    for name in sorted(clips):
        off,length=files[name]
        if not 4096<=length<=64*1024*1024:
            raise ValueError(f"invalid stream length: {name}")
        data=read(off,length)
        if not CORE["validate_stream"](data):
            raise ValueError(f"invalid stock animation chunk table: {name}")
        result[name]=data
    return result

def stage(out, inputs):
    planned=[]
    for name, data in sorted(inputs.items()):
        if name not in CORE["CLIPS"]:
            raise ValueError(f"unexpected input filename {name}")
        dst=out/name
        if dst.is_symlink() or (dst.exists() and not dst.is_file()):
            raise ValueError(f"refusing to replace a non-regular file: {name}")
        if dst.exists():
            if dst.stat().st_size!=len(data) or sha256(dst.read_bytes()).digest()!=sha256(data).digest():
                raise ValueError(f"an existing file differs and was left untouched: {name}")
            continue
        planned.append((dst,data))
    made=[]
    try:
        for dst,data in planned:
            with dst.open("xb") as f:
                made.append(dst)
                f.write(data)
            if sha256(dst.read_bytes()).digest()!=sha256(data).digest():
                raise OSError(f"copied original stream did not verify: {dst.name}")
    except BaseException:
        for dst in made:
            dst.unlink(missing_ok=True)
        raise
    return len(made)

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument("local_matching_iso",type=Path)
    p.add_argument("existing_private_builder_stage",type=Path)
    a=p.parse_args()
    iso=a.local_matching_iso.resolve(strict=True)
    out=a.existing_private_builder_stage.resolve(strict=True)
    if not out.is_dir() or out.is_relative_to(iso.parent) or iso.is_relative_to(out):
        p.error("use an existing build-stage folder outside the original image folder")
    with iso.open("rb") as source:
        inputs=verified_clips(source,iso.stat().st_size,CORE["ANCHORS"],CORE["CLIPS"])
    new=stage(out,inputs)
    print(f"Verified all {len(inputs)} original death-animation archives; added {new} to the private asset stage.")

if __name__=="__main__":
    main()
