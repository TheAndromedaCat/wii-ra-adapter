"""Host-only transport checks (no ESP32 or Wii hardware required)."""
import pathlib
import struct
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
HEADER = ROOT / "main" / "ra_achievement_page.h"
WIIFLOW = ROOT.parent / "WiiFlow_Lite" / "source" / "retroachievements" / "ra_achievement_page.h"

class AchievementPageProtocol(unittest.TestCase):
    def test_identical_definitions(self):
        if WIIFLOW.exists():
            self.assertEqual(HEADER.read_bytes(), WIIFLOW.read_bytes())

    def test_size_and_offsets(self):
        # 8-byte envelope + two 104-byte entries = 216-byte payload.
        entry_format = ">IHBB40s56s"
        self.assertEqual(struct.calcsize(entry_format), 104)
        self.assertEqual(struct.calcsize(">BBHHBB") + 2 * 104, 216)
        self.assertLessEqual(216, 256)

    def test_fixture_round_trip(self):
        entry = struct.pack(">IHBB40s56s", 0x89ABCDEF, 50, 1, 100,
                            b"First achievement", b"Complete the intro")
        frame = struct.pack(">BBHHBB", 1, 1, 0x1234, 301, 2, 0x81)
        frame += entry + bytes(104)
        self.assertEqual(len(frame), 216)
        self.assertEqual(frame[:8], bytes([1,1,0x12,0x34,1,0x2D,2,0x81]))
        self.assertEqual(struct.unpack(">I", frame[8:12])[0], 0x89ABCDEF)
        self.assertEqual(struct.unpack(">H", frame[12:14])[0], 50)

if __name__ == "__main__":
    unittest.main()