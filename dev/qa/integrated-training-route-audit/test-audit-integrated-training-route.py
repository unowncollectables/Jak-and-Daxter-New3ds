#!/usr/bin/env python3
"""Exercise the provenance gates using authored, synthetic receipts."""
from hashlib import sha256
from importlib.util import module_from_spec, spec_from_file_location
from pathlib import Path
from tempfile import TemporaryDirectory
import json
import unittest

s=spec_from_file_location('training_route',Path(__file__).with_name('audit-integrated-training-route.py'))
qa=module_from_spec(s)
s.loader.exec_module(qa)

class RouteAcceptance(unittest.TestCase):
    def setUp(self):
        holder=TemporaryDirectory()
        self.addCleanup(holder.cleanup)
        self.w=Path(holder.name); self.build=self.w/'candidate.3dsx'
        self.build.write_bytes(b'current authored fixture')
        self.sha=sha256(self.build.read_bytes()).hexdigest()
        self.cases={}
        previous=None
        for key,pointer,proof in qa.LANES:
            l=self.w/key
            l.mkdir()
            self.cases[key]=l
            (self.w/pointer).write_text(str(l))
            (l/'private-game-build').write_text(str(self.build))
            (l/'result.log').write_text('\n'.join(proof))
            (l/'exit.txt').write_text('0 0\n')
            (l/'play.state').write_bytes(key.encode())
            (l/'normal-inputs.log').write_text('p 123 -456 100 22 55\n100 24 200\n')
            if key not in ('cold','reload'):
                (l/'load.state').symlink_to(previous/'play.state')
            if key=='reload':
                m=json.dumps({'builds_sha':self.sha,'cells':4})
                (l/'source-receipt.json').write_text(m)
                (previous/'earned-four-cell-native-cold-input.json').write_text(m)
            previous=l

    def result(self):
        return qa.stages(self.w,self.sha)

    def test_chain_is_accepted_only_when_complete(self):
        self.assertTrue(self.result()['normal_training_return_and_cold_reload_passed'])
        (self.cases['portal']/'exit.txt').unlink()
        r=self.result()
        self.assertFalse(r['normal_training_return_and_cold_reload_passed'])
        self.assertEqual(r['stages'][4]['state'],'running')

    def test_older_build_is_not_a_portal_result(self):
        old=self.w/'prior.3dsx'; old.write_bytes(b'previous fixture')
        (self.cases['portal']/'private-game-build').write_text(str(old))
        r=self.result()
        self.assertFalse(r['normal_training_return_and_cold_reload_passed'])
        self.assertIn('older candidate',r['stages'][4]['state'])
        self.assertIn('not linked',r['stages'][5]['state'])

    def test_replay_cannot_use_unrelated_same_build_state(self):
        p=self.cases['cell']/'load.state'; p.unlink(); p.symlink_to(self.cases['cold']/'play.state')
        self.assertIn('preceding same-build',self.result()['stages'][3]['reason'])

    def test_other_input_is_refused(self):
        (self.cases['door']/'normal-inputs.log').write_text('J 0 0 0\n')
        self.assertIn('non-native',self.result()['stages'][2]['reason'])

if __name__=='__main__':
    unittest.main()
