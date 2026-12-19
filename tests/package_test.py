"""Exercise failure paths without changing the working copy or its release files."""
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path


class PackageTests(unittest.TestCase):
    def test_reject_mismatched_version(self):
        root = Path(__file__).resolve().parents[1]
        with tempfile.TemporaryDirectory() as folder:
            target = Path(folder)
            shutil.copytree(root / 'scripts', target / 'scripts', ignore=shutil.ignore_patterns('__pycache__'))
            (target / 'VERSION').write_text('2.1.0', encoding='ascii')
            (target / 'AutoHideCN.exe').write_bytes(b'MZ' + '2.0.0\0'.encode('utf-16le'))
            result = subprocess.run([sys.executable, str(target / 'scripts/release.py')],
                                    cwd=target, capture_output=True, text=True)
            self.assertNotEqual(result.returncode, 0)
            self.assertIn('VERSION 不匹配', result.stderr)
            self.assertFalse(any((target / 'dist').glob('*.zip')))
