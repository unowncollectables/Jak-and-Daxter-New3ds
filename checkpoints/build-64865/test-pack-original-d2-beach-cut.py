import importlib.util
from pathlib import Path
from struct import pack, unpack_from
import unittest

import numpy as np

here=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location("d2",here/"pack-original-d2-beach-cut.py")
d2=importlib.util.module_from_spec(spec)
spec.loader.exec_module(d2)


def clip():
    frame=pack("<10f",0,0,0,0,0,1,0,1,0,1.0)
    cuts=[(0,0)]+[(10*i, i%2) for i in range(1,23)]+[(1246,1),(1369,0)]
    return (pack("<4s6I3f",b"J3CA",1,2371,30,1024,len(cuts),20,0,0,0)+
            b"".join(pack("<2I",*q) for q in cuts)+bytes(160)+frame*(2371*2))


class D2Test(unittest.TestCase):
    def test_exact_camera_cut_range(self):
        raw=clip()
        self.assertEqual(d2.poses(raw).shape,(123,10))
        with self.assertRaises(ValueError):
            d2.poses(raw[:-80])
        bad=raw.replace(pack("<2I",1246,1),pack("<2I",1247,1),1)
        with self.assertRaises(ValueError):
            d2.poses(bad)

    def test_frustum_keeps_crossing_original_faces_and_rejects_far_ones(self):
        row=d2.poses(clip())[:1]
        tris=np.array([
            [[0,0,10],[0,2,10],[1,0,10]],
            [[-15,0,10],[15,0,10],[15,8,10]],
            [[100,100,10],[110,100,10],[110,110,10]],
            [[1,1,-25],[0,0,-25],[0,1,-25]],
        ],dtype=np.float32)
        self.assertEqual(d2.visible_faces(tris,row).tolist(),[True,True,False,False])

    def test_packet_with_original_payload_flags_and_winding(self):
        row=d2.poses(clip())[:1]
        orig=np.arange(6*8,dtype="<f4").reshape((6,8))
        orig[:3,:3]=[[0,0,10],[0,2,10],[1,0,10]]
        orig[3:,:3]=[[10,100,10],[11,100,10],[11,101,10]]
        ix=np.array([2,1,0,3,4,5],dtype="<u2")
        tex=pack("<HHBBI",8,8,4,0,256)+bytes(range(256))
        source=([tex],[(orig,ix,[(0,6,0,0x33001)])])
        out,n=d2.pack_stage([("ocean",source),("terrain",source)],row)
        self.assertEqual(n,{"ocean":1,"terrain":1})
        self.assertEqual(out[:12],pack("<4sII",b"J3DL",3,1))
        self.assertEqual(out[12:278],tex)
        self.assertEqual(unpack_from("<4I",out,278),(2,3,3,1))
        self.assertEqual(out[294:390],orig[:3].tobytes())
        self.assertEqual(unpack_from("<3H",out,390),(2,1,0))
        self.assertEqual(unpack_from("<IIiI",out,396),(0,3,0,0x33001))
        with self.assertRaises(ValueError):
            d2.pack_stage([("ocean",source)],row)


if __name__=="__main__":
    unittest.main()
