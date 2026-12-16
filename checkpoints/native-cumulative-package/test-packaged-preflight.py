import importlib.util
from hashlib import sha256
from pathlib import Path
import tempfile
from zipfile import ZipFile

spec=importlib.util.spec_from_file_location("gate",Path(__file__).with_name("check-cumulative-zip.py"))
gate=importlib.util.module_from_spec(spec)
spec.loader.exec_module(gate)

def main():
    with tempfile.TemporaryDirectory() as temp:
        root=Path(temp)
        payload={n:("fixture: "+n).encode() for n in set(gate.FILES)|gate.AUDIO}
        for name in gate.FILES:
            gate.FILES[name]=(len(payload[name]),sha256(payload[name]).hexdigest())
        cia="cias/Jak-Cumulative.cia"
        payload[cia]=b"synthetic builder-validated identity"
        expected=sha256(payload[cia]).hexdigest()
        out=root/"candidate.zip"
        def write(replace=None, extra=None, absent=None):
            with ZipFile(out,"w") as z:
                for name,b in payload.items():
                    if name!=absent:
                        z.writestr(name,b if name!=replace else b"changed")
                if extra:
                    z.writestr(extra,b"extra")
        def reject(text, expected_cia=expected):
            try: gate.check(out,expected_cia)
            except ValueError as exc:
                assert text in str(exc),str(exc)
            else: raise AssertionError(f"accepted invalid fixture: {text}")
        write()
        ok=gate.check(out,expected)
        assert ok["cia_path"]==cia and len(ok["files"])==len(payload)
        reject("Builder-validated CIA", "0"*64)
        for name in gate.FILES:
            write(absent=name); reject("missing named assets")
            write(replace=name); reject("wrong approved bytes")
        for name in ("../other", "jak3ds/COM1.ROM", "jak3ds/a//b", "jak3ds/file. ", "jak3ds/a\\b"):
            write(extra=name); reject("unsafe ZIP entry")
        write(extra="jak3ds/MONEY-lod0.j3da"); reject("duplicate/case alias")
        write(extra="cias/second.cia"); reject("Builder-validated CIA")
        write(extra="jak3ds/saves/old.data"); reject("non-deliverable")
        print("Clean package inventory passed; missing, changed, aliased and unsafe entries rejected")
if __name__=="__main__": main()
