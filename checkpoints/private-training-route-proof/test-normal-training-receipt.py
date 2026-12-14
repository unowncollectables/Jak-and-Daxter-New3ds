"""Synthetic checks: no ROMs, saves or emulator needed."""
from hashlib import sha256
from importlib.machinery import SourceFileLoader
from pathlib import Path
import tempfile
import unittest

receipt=SourceFileLoader("normal_training_receipt",str(Path(__file__).with_name("verify-normal-training-receipt.py"))).load_module()


class TrainingReceipt(unittest.TestCase):
    def write_lanes(self, root, split=False):
        exe=root/"executable"
        exe.write_bytes(b"synthetic application")
        exe_sha=sha256(exe.read_bytes()).hexdigest()
        stages=receipt.EVENTS
        capture=root/"synthetic-capture"
        capture.mkdir()
        bridge=capture/"first.state"
        bridge.write_bytes(b"synthetic replay checkpoint")
        proof=f"Disposable evidence replay point: actual-original-first-round-platform QA SAVE frame 9 ok 1 bytes {bridge.stat().st_size}"
        if split:
            stages=stages[:-1]+(stages[-1][:4]+(proof,"AssertionError: ('Next original platform landing not established",),
                                ("Rejoined the same normally played original first pond platform:",
                                 "Ordinary jump grounded on the second original platform:")+stages[-1][4:])
        for i, events in enumerate(stages):
            lane=root/str(i)
            lane.mkdir()
            (lane/"exit.txt").write_text("1 0\n" if split and i==4 else "0 0\n")
            (lane/"private-game-build").write_text(str(exe))
            (lane/"play.state").write_text(f"synthetic final state {i}")
            (lane/"result.log").write_text("\n".join(events))
            diagnostics="Normal emulator event\n"
            if split and i==4:
                diagnostics+=("QA RECOVER PLAYER frame=9 level=2af8 mode=2a50 feet=1,2,3 cells=3 orbs=22 flies=7\n"
                              "QA BEACH frame=9 target=aa state=baa14 level=aa name=2af8 xyz=1,2,3\n")
            (lane/"emulator.log").write_text(diagnostics)
            if i:
                (lane/"load.state").symlink_to(bridge if split and i==5 else root/str(i-1)/"play.state")
                (lane/"normal-inputs.log").write_text("p -10 30 0 60 25\nH 0 0 100 10\n0 95 0\n")
        archived=capture/"receipt.txt" if split else None
        if archived:
            archived.write_text(f"{root/'4'}\n{proof}\n{exe_sha}\n{receipt.digest(bridge)}\n")
        return exe_sha,[root/str(i) for i in range(len(stages))],archived

    def test_plain_and_controller_steering_resume(self):
        for split in (False,True):
            with tempfile.TemporaryDirectory() as td:
                proof=receipt.certify(*self.write_lanes(Path(td),split))
                self.assertEqual(proof["status"],"passed")
                self.assertEqual(proof["warm_replay_joins_verified"],5 if split else 4)
                self.assertIn("no physical hardware",proof["scope"])

    def test_incomplete_or_crashed_run_and_placement_are_rejected(self):
        bad=(
            ("exit.txt","1 153","expected completed"),
            ("emulator.log","Exception Type: data abort","crash"),
            ("emulator.log","QA DIRECT WARP","external guest placement"),
            ("normal-inputs.log","warp","non-controller"),
            ("result.log",receipt.EVENTS[-1][0],"missing"),
        )
        for filename,value,reason in bad:
            with self.subTest(filename=filename,value=value), tempfile.TemporaryDirectory() as td:
                args=self.write_lanes(Path(td))
                (args[1][-1]/filename).write_text(value)
                with self.assertRaisesRegex(ValueError,reason):receipt.certify(*args)

    def test_mismatched_checkpoint_rejected(self):
        with tempfile.TemporaryDirectory() as td:
            root=Path(td); args=self.write_lanes(root,True)
            state=args[-1].with_name("first.state")
            state.write_bytes(b"corrupted checkpoint")
            with self.assertRaisesRegex(ValueError,"doesn't match"):receipt.certify(*args)

    def test_clean_ridge_observation_stop_can_continue_on_real_ledger(self):
        with tempfile.TemporaryDirectory() as td:
            root=Path(td); sha, lanes, archived=self.write_lanes(root,True)
            stop=lanes[-1]
            (stop/"exit.txt").write_text("1 0\n")
            (stop/"result.log").write_text(
                "Rejoined the same normally played original first pond platform:\n"
                "Ordinary jump grounded on the second original platform:\n"
                "Disposable evidence replay point: actual-grounded-before-pond-ridge-jump\n"
                "Controlled jump onto the original pond ridge shelf:\n"
                f"Disposable evidence replay point: actual-climb-or-portal-stopped QA SAVE frame 99 ok 1 bytes {(stop/'play.state').stat().st_size}\n"
                "AssertionError: QA BEACH frame=99\n")
            (stop/"emulator.log").write_text(
                "QA BEACH frame=99 target=aa state=75d24 level=aa name=2af8 xyz=-1287.93,34.06,923.32\n"
                "QA ORIGINAL HEALTH frame=99 current=1.000 max=3.000\n"
                "QA RECOVER PLAYER frame=99 level=2af8 mode=2a50 feet=-1287.93,34.06,923.32 cells=3 orbs=22 flies=7\n")
            final=root/"6"
            final.mkdir()
            (final/"exit.txt").write_text("0 0\n")
            (final/"private-game-build").write_text(str(root/"executable"))
            (final/"play.state").write_text("synthetic portal arrival")
            (final/"load.state").symlink_to(stop/"play.state")
            (final/"normal-inputs.log").write_text("0 25 0\n")
            (final/"emulator.log").write_text("Ordinary emulator observation\n")
            (final/"result.log").write_text("\n".join(
                ("Rejoined the same normally played ridge during its landing:",
                 "Original ridge jump settled on the safe shelf with just neutral pad:")+receipt.EVENTS[-1][4:]))
            joined=[*lanes,final]
            self.assertEqual(receipt.certify(sha,joined,archived,True)["warm_replay_joins_verified"],6)
            log=stop/"emulator.log"
            log.write_text(log.read_text().replace("current=1.000","current=0.000"))
            with self.assertRaisesRegex(ValueError,"health missing"):
                receipt.certify(sha,joined,archived,True)

    def test_invalid_pad_values_rejected(self):
        for line in ("warp","H 7","p 35000 0 1 25 0","H 0 0 1 301","p 0 0 10000 24 0","g 0 0 0","1 5001 0","H 0 0 0 0"):
            self.assertFalse(receipt.is_pad_receipt(line),line)


if __name__=="__main__":
    unittest.main()
