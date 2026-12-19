import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'scripts'))
from version import windows_version


class VersionTests(unittest.TestCase):
    def test_candidate(self):
        self.assertEqual(windows_version('2.3.4-rc.7'), ('2.3.4.7', 0x20003, 0x40007))

    def test_order(self):
        versions = ['1.0.0-rc.1', '1.0.0-rc.65534', '1.0.0', '1.0.1-rc.1']
        fields = [windows_version(v)[1:] for v in versions]
        self.assertEqual(fields, sorted(set(fields)))

    def test_invalid(self):
        for value in ('', 'v1.0.0', '01.2.3', '1.2', '65536.0.0', '1.0.0-rc.0',
                      '1.0.0-rc.65535', '1.2.3\nextra', '1.2.3-beta'):
            with self.subTest(value=value), self.assertRaises(ValueError):
                windows_version(value)


if __name__ == '__main__':
    unittest.main()
