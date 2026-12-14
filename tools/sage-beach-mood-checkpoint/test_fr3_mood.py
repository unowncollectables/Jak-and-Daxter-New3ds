"""Synthetic FR3 decoder and palette alignment controls requiring no game data."""
from struct import pack
import unittest
import numpy as np
from read_fr3_mood import Palette, Reader


class Fr3Tests(unittest.TestCase):
    def test_palette_and_order(self):
        rows = np.arange(2*8*4*4, dtype="u1").reshape(2,8,4,4)
        ids = np.array([0,6,4,3], dtype="<u2")
        data = pack("<Q", rows.size) + rows.tobytes() + pack("<I", 7)
        binding = Reader(data).palette(ids)
        self.assertEqual(binding.rgb(0).tolist(), [[0,1,2],[136,137,138],
                                                   [128,129,130],[12,13,14]])
        self.assertEqual(binding.rgb(4).tolist(), [[64,65,66],[200,201,202],
                                                   [192,193,194],[76,77,78]])
        target = binding.rgb(0).astype("f4")/np.float32(255)
        binding.bind_color(target)
        with self.assertRaises(ValueError):
            binding.bind_color(target[::-1])
        with self.assertRaises(ValueError):
            Reader(data[:-1]).palette(ids)
        with self.assertRaises(ValueError):
            Reader(data).palette(np.array([7], dtype="<u2"))
        with self.assertRaises(ValueError):
            Palette(ids, rows).rgb(-1)


if __name__ == "__main__":
    unittest.main()
