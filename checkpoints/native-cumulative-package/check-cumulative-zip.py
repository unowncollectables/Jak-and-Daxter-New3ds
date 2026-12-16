#!/usr/bin/env python3
"""List and hash the exact candidate ZIP; no runtime/FPS inference."""
import argparse
from hashlib import file_digest, sha256
import json
from pathlib import Path, PurePosixPath
import re
from stat import S_IFLNK, S_IFMT
from zipfile import BadZipFile, ZipFile

FILES={
    "jak3ds/money-lod0.j3dm": (8372, "dc6b6af7e9cfc99c83d48998805f15cbe0d9b81e5f9df784826b903614f4bfdc"),
    "jak3ds/money-lod0.j3da": (557, "0e0df83042d27e70f05dab7ef20a9edf7442feec775ea84321b9e844f3d662a9"),
    "jak3ds/money-lod0.j3dl": (38454, "326b5a062d491a3efa7a0b2622e5b1c4d19d930dad3603845e5f4967805f578c"),
    "jak3ds/journal/field-journal.raw": (355970, "2e70c6776ae101f561baedc7056971d4059b985646c11e79b6143824551e97e9"),
    "jak3ds/journal/autosave-notice.raw": (109344, "2ec717ca2b721a0c312c0c906db4f40bc96b734fe468a0bf0b473c4301f67a52"),
    "jak3ds/journal/autosave-wait.raw": (109344, "f59ee2f92357299c271084a70345bb363d69e76140b0ab50056604efa9d3830c"),
    "jak3ds/NDINTRO.STR": (460800, "b4875dbc4e4ebd9bf6834f5c13cf4d92dc7b1ae7274ad40693fd6fea8fdd05ff"),
    "jak3ds/LOINTRO.STR": (278528, "4b3e99b9edbd8be8487abcac185ed53c952569d4f9a469b405dd1bef2edaea3f"),
    "jak3ds/VAG/NDINTRO.VAG": (419744, "a07d8457cd40f0c32a3bb33a0eafed0d4c3a0213f296023432f72fb600274994"),
    "jak3ds/VAG/LOINTRO.VAG": (183088, "7d88e3c40af22b4de8a836f123f56f84d48971121f5f8610041271f96a96e0da"),
    "jak3ds/SBK/COMMON.SBK": (831360, "0cf9864758c0c64b9c7cd2fe9379accdcabe93c2830151acb1ab0de8a22bc541"),
    "jak3ds/SBK/TRAINING.SBK": (118016, "90a1d5900f35ded1e7512566b30c3b7e77a41d029fa01209e4dc61b14a7f8d49"),
    "jak3ds/TIT.DGO": (1325888, "3bacb6a080e966503a7cc3145fa835cac57adbb70cd3e299a9f16d6c71c2f98f"),
    "jak3ds/ndi-intro-startup-camera.j3tc": (18568, "b5fa54c7133daa7de312fd48d01fec8f3ee70100f7c3a4a2a3894e42c6f9eab3"),
    "jak3ds/logo-intro-startup-camera.j3tc": (8152, "df7f7d4dc98a1abc204050d1b809c1cf36e21a9e32d1c37ce109db75875dbb55"),
    "jak3ds/logo-intro-2-startup-camera.j3tc": (35664, "d254e7e5eb5b4e482b62bd354402bab6c2ed1673b2d798655034477e7c87d017"),
    "jak3ds/logo-loop-startup-camera.j3tc": (39776, "21e7d3315e76309afdd7a31f6866792e2345046a216d632de00dfa3a8a314f8b"),
    "jak3ds/STR/SAISA.STR": (2623488, "2dcaf4d1c08826ea59b4668ecc28c6d4993b2c56efe90932cf24510cccd5eb48"),
    "jak3ds/STR/SAISD1.STR": (2246656, "86d124943d24c05ebf28f25e2670d4aab8768708e33ea8eff7098d9b2a47fb07"),
    "jak3ds/STR/SAISD2.STR": (3905536, "b627b74251cd029b97f40bae1ec908a4a7dbe1e3a1cfe4a1b5268bde428f02b6"),
    "jak3ds/STR/SIHISB.STR": (1744896, "15d4443a9be879b35ec075100b67bd7b82fc3062fe40600dc255a2a112396325"),
    "jak3ds/STR/SIHISC.STR": (2852864, "5b46595d63e2cd2f7f228490a5a1a1481c166f4cee122df4285c6bd6ba119675"),
    "jak3ds/VAG/SAISA.VAG": (2358016, "b353b5f2c7d4719263b1c25edda10dd85c92c5b5161575402e884f6d2721f649"),
    "jak3ds/VAG/SAISD1.VAG": (1870816, "78e93910963ac079abc6aad0eb02e6f5a021547d34657f5c1ca8f3d0cfe40620"),
    "jak3ds/VAG/SAISD2.VAG": (2168256, "c7d07120cf903ef69eb7fff7c349cf1338e47b00be3fe4ffac2e4fa3e6fc99e5"),
    "jak3ds/VAG/SIHISB.VAG": (1175984, "470adf35886cdd1b18b27db1a2c7c0d27b1303b09d5232571fe9cc6417f1fe59"),
    "jak3ds/VAG/SIHISC.VAG": (2391744, "8b90be660df56e84621dde8be832d46d473f4d91f80fec1e665011bfb3d6188e"),
}
MAX_ASSET_BYTES=1024*1024*1024
SAFE_NAME=re.compile(r'[A-Za-z0-9_. /()+-]+')

def check(archive, expected_cia):
    if not re.fullmatch(r"[0-9a-f]{64}",expected_cia):
        raise ValueError("expected SHA-256 of the exact Builder-validated CIA")
    with archive.open("rb") as raw:
        zip_digest=file_digest(raw,"sha256").hexdigest()
        raw.seek(0)
        with ZipFile(raw) as z:
            names=set()
            rows={}
            sd=0
            for item in z.infolist():
                name=item.filename
                normalized=name.rstrip("/")
                parts=normalized.split("/")
                if (not SAFE_NAME.fullmatch(name) or not normalized or
                        any(part in ("", ".", "..") or part.endswith((".", " ")) or
                            re.fullmatch(r"(?:CON|PRN|AUX|NUL|COM[1-9]|LPT[1-9])(?:\..*)?",part,re.I)
                            for part in parts) or S_IFMT(item.external_attr>>16)==S_IFLNK):
                    raise ValueError(f"unsafe ZIP entry: {name!r}")
                key=normalized.casefold()
                if key in names:
                    raise ValueError(f"duplicate/case alias ZIP entry: {name}")
                names.add(key)
                if item.is_dir():
                    if parts[0] not in ("jak3ds","cias"):
                        raise ValueError(f"unexpected directory: {name}")
                    continue
                if (len(parts) < 2 or parts[0] not in ("jak3ds","cias") or
                        any(part.casefold() in ("save","saves","romfs") for part in parts[1:]) or
                        PurePosixPath(name).suffix.casefold() in (".sav",".bin1",".iso",".chd",".cso") or
                        re.search(r"(?:witness|jakp0-s2-log|save[-_. ]?slot)",name,re.I)):
                    raise ValueError(f"unexpected or non-deliverable ZIP entry: {name}")
                sd+=item.file_size
                if not item.file_size or sd>MAX_ASSET_BYTES:
                    raise ValueError(f"empty entry or excessive ZIP size: {name}")
                with z.open(item) as f:
                    digest=file_digest(f,"sha256").hexdigest()
                rows[name]={"bytes":item.file_size,"sha256":digest}
    missing=sorted(set(FILES)-set(rows))
    if missing:
        raise ValueError("missing named assets: "+", ".join(missing))
    for name,(length,digest) in FILES.items():
        if rows[name]!={"bytes":length,"sha256":digest}:
            raise ValueError("wrong approved bytes: "+name)
    cias=[n for n in rows if n.startswith("cias/") or n.casefold().endswith(".cia")]
    if (len(cias)!=1 or not re.fullmatch(r"cias/[^/]+\.cia",cias[0]) or
            rows[cias[0]]["sha256"]!=expected_cia):
        raise ValueError("ZIP does not contain exactly the Builder-validated CIA")
    return {"zip_sha256":zip_digest,"cia_path":cias[0],"cia_sha256":expected_cia,
            "files":dict(sorted(rows.items()))}

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("zip",type=Path)
    p.add_argument("--expect-cia-sha256",required=True)
    a=p.parse_args()
    try:
        print(json.dumps(check(a.zip,a.expect_cia_sha256),indent=2))
    except (ValueError, OSError, RuntimeError, BadZipFile) as exc:
        p.exit(1,f"FAILED package gate: {exc}\n")

if __name__=="__main__":
    main()
