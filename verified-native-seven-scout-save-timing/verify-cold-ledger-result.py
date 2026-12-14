"""Verify real title-load evidence for counts separately from crate activation."""
import argparse, hashlib, math, re
from pathlib import Path
from runpy import run_path

def verify(outputs, native_log, receipt, original, loaded):
    if original != loaded:
        raise ValueError("Cold bank differs from the original earned bank")
    fields = receipt.split()
    if len(fields)!=2 or fields[0]!="slot3.b" or fields[1]!=hashlib.sha256(loaded).hexdigest():
        raise ValueError("The loaded native bank digest does not match the witness")
    if re.search(r"^QA RESTORE\b",native_log,re.M):
        raise ValueError("Emulator-state restore is not a cold boot")
    native_menu = re.search(r"^QA RECOVER MENU frame=(\d+) .* screens=10,10 option=2$",outputs,re.M)
    ledger = re.search(r"^Retained two actual Cells, thirteen Orbs and all seven Flies after full cold launch: "
                       r"QA ORIGINAL TRAINING LEDGER frame=(\d+) cells=2 orbs=13 flies=7 ",outputs,re.M)
    motion = re.search(r"^All seven original Scout Flies, 2 Cells and 13 earned Orbs survived a full cold restart;"
                       r" normal control returned\..* \(([^()]+)\) \(([^()]+)\)$",outputs,re.M)
    if not native_menu or not ledger or int(native_menu[1])>=int(ledger[1]) or not motion:
        raise ValueError("No complete normal title, ledger, and motion witness")
    a,b=(tuple(map(float,row.split(','))) for row in motion.groups())
    if math.hypot(a[0]-b[0],a[2]-b[2])<=.2:
        raise ValueError("No real horizontal movement after cold boot")
    if not re.search(r"^Cold-loaded seven-Fly journal screenshot QA CAPTURE frame \d+$",outputs,re.M):
        raise ValueError("No capture from the restored original game")
    return ledger[1],fields[1]

if __name__=="__main__":
    cli=argparse.ArgumentParser(description=__doc__)
    for n in ("original","loaded","result","native_log","receipt"):
        cli.add_argument(n,type=Path)
    a=cli.parse_args()
    if a.original.resolve()==a.loaded.resolve():
        cli.error("The cold launch must use its own disposable copy.")
    frame,digest=verify(a.result.read_text(),a.native_log.read_text(),a.receipt.read_text(),
                        a.original.read_bytes(),a.loaded.read_bytes())
    print(f"Native cold-load ledger and control confirmed on frame {frame}; bank SHA-256 {digest}.")
