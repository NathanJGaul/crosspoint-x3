import contextlib
import io
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import check_app_slot  # noqa: E402


def run(size, *extra):
    with tempfile.TemporaryDirectory() as tmp:
        image = Path(tmp) / "firmware.bin"
        with open(image, "wb") as handle:
            handle.truncate(size)
        out, err = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            code = check_app_slot.main([str(image), *extra])
    return code, out.getvalue(), err.getvalue()


class AppSlotCheck(unittest.TestCase):
    # Goal: a build leaving under 500,000 bytes of the 6,553,600-byte slot fails.
    def test_slot_and_limit_match_the_partition_table(self):
        partitions = Path(__file__).resolve().parents[1] / "partitions.csv"
        rows = [[c.strip() for c in line.split(",")] for line in partitions.read_text().splitlines()
                if line.strip() and not line.startswith("#")]
        app0 = next(row for row in rows if row[0] == "app0")
        self.assertEqual(check_app_slot.SLOT_BYTES, int(app0[4], 16))
        self.assertEqual(check_app_slot.SLOT_BYTES, 6_553_600)
        self.assertEqual(check_app_slot.MIN_FREE_BYTES, 500_000)

    def test_image_with_exactly_the_minimum_free_passes(self):
        code, out, _ = run(6_053_600)
        self.assertEqual(code, 0)
        self.assertIn("500000 bytes free", out)

    def test_image_one_byte_over_fails_and_names_free_bytes(self):
        code, _, err = run(6_053_601)
        self.assertEqual(code, 1)
        self.assertIn("only 499999 bytes free", err)

    def test_typical_image_passes(self):
        code, _, _ = run(5_400_000)
        self.assertEqual(code, 0)

    def test_image_larger_than_slot_fails(self):
        code, _, err = run(7_000_000)
        self.assertEqual(code, 1)
        self.assertIn("only -446400 bytes free", err)


if __name__ == "__main__":
    unittest.main()
