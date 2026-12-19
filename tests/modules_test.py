"""Check the production unity manifest against independent source files."""
import re
import unittest
from pathlib import Path

SRC = Path(__file__).resolve().parents[1] / 'src'
ENTRY = SRC / 'AutoHideCN_native.c'


class ModuleTests(unittest.TestCase):
    def test_each_implementation_included_once(self):
        includes = re.findall(r'^#include "([^"]+[.]c)"', ENTRY.read_text(encoding='utf8'), re.M)
        sources = [p.relative_to(SRC).as_posix() for p in SRC.rglob('*.c') if p != ENTRY]
        self.assertCountEqual(includes, sources)

    def test_only_entry_includes_implementations(self):
        for source in SRC.rglob('*'):
            if source != ENTRY and source.suffix in ('.c', '.h'):
                with self.subTest(source=source):
                    self.assertNotRegex(source.read_text(encoding='utf8'), r'(?m)^\s*#\s*include\s*["<][^">]+\.c[">]')


if __name__ == '__main__':
    unittest.main()
