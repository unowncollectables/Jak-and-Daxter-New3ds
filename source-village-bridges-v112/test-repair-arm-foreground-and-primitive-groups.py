"""ROM-free shape and refusal tests for the narrowly scoped ARM repair."""
import importlib.util
from pathlib import Path
import unittest

spec = importlib.util.spec_from_file_location("repair", Path(__file__).with_name("repair-arm-foreground-and-primitive-groups.py"))
repair = importlib.util.module_from_spec(spec)
spec.loader.exec_module(repair)
repair_line = "\tadd sp, sp, #16\n"

def packed():
    return (
        "\tpush {r0, r1}\n\tsub sp, sp, #32\n\tvstmia sp, {s8-s11}\n"
        + "".join(f"\tstrb r0, [sp, #{i}]\n" for i in range(16, 32))
        + "\tvldmia sp!, {s8-s11}\n\tpop {r0, r1}\n"
    )

def source():
    return "".join(
        f"\n{label}:\n" + packed() * count + "\tbx lr\n" + f"\t.size {label}, .-{label}\n"
        for label, count in repair.CACHE_LABELS.items()
    ) + "\nunrelated:\n" + packed()

class TestRepair(unittest.TestCase):
    def test_only_the_expected_reloads_are_repaired(self):
        original = source()
        result = repair.repaired(original)
        self.assertEqual(result.count(repair_line), 32)
        self.assertEqual(result.replace(repair_line, ""), original)
        self.assertTrue(result.endswith("\nunrelated:\n" + packed()))
    def test_different_destination_rejected(self):
        with self.assertRaisesRegex(ValueError, "upper half"):
            repair.repaired(source().replace("[sp, #31]", "[sp, #15]", 1))
    def test_partial_patch_rejected(self):
        with self.assertRaisesRegex(ValueError, "supported operations"):
            repair.repaired(source().replace("\tvldmia sp!", repair_line+"\tvldmia sp!", 1))
    def test_different_register_width_rejected(self):
        with self.assertRaisesRegex(ValueError, "four S registers"):
            repair.repaired(source().replace("s8-s11", "s8-s12", 2))

if __name__ == "__main__":
    unittest.main()
