"""Validate the built executable, release archives and their checksums."""
import hashlib
import re
import subprocess
import sys
from pathlib import Path
from zipfile import ZipFile
from check_icons import verify as verify_icons

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'scripts'))
from version import ROOT, VERSION, FILE_VERSION

dist = ROOT / 'dist'
exe = dist / 'AutoHideCN.exe'
data = exe.read_bytes()
verify_icons(data)
assert data == (ROOT / exe.name).read_bytes()
assert 0 < len(data) <= 100 * 1024, len(data)
assert (ROOT / 'build/AutoHideCN.manifest').read_bytes() in data
assert f'version="{FILE_VERSION}"'.encode() in data
headers = subprocess.check_output(['objdump', '-p', str(exe)], text=True)
assert 'pei-x86-64' in headers and '(Windows GUI)' in headers
dlls = set(re.findall(r'DLL Name:\s+(\S+)', headers.lower(), re.I))
allowed = {p.stem + '.dll' for p in (ROOT / 'imports').glob('*.def')}
assert dlls and dlls <= allowed, dlls - allowed
print(f'{len(data)} bytes, imports: {sorted(dlls)}')

assets = {exe.name}
for kind in ('source', 'windows-x64'):
    name = f'AutoHideCN-{VERSION}-{kind}'
    path = dist / (name + '.zip')
    assets.add(path.name)
    with ZipFile(path) as z:
        assert z.testzip() is None
        assert all(p.startswith(name + '/') and '..' not in p.split('/') for p in z.namelist())
        entries = {p[len(name)+1:] for p in z.namelist()}
        assert not any(p.endswith(('.ini', '.pyc', '.obj', '.res')) for p in entries)
        for license_path in ('LICENSE', 'licenses/Octicons-MIT.txt'):
            target = license_path if kind == 'source' else Path(license_path).name
            assert z.read(name + '/' + target) == (ROOT / license_path).read_bytes()
        if kind == 'source':
            assert not any(p.endswith('.exe') for p in entries)
            for module in (ROOT / 'src').rglob('*'):
                if module.suffix in ('.c', '.h'):
                    relative = module.relative_to(ROOT).as_posix()
                    assert z.read(name + '/' + relative) == module.read_bytes(), relative
            assert {'tests/logic_cases.h', 'scripts/version.py', 'tests/run-portable.sh',
                    'src/AutoHideCN_native.c', 'resources/AutoHideCN.ico', 'VERSION'} <= entries
        else:
            assert z.read(name + '/AutoHideCN.exe') == data
lines = (dist / 'SHA256SUMS.txt').read_text(encoding='utf8').splitlines()
expected = {hashlib.sha256((dist / p).read_bytes()).hexdigest() + '  ' + p for p in assets}
assert len(lines) == len(expected) and set(lines) == expected
assert (dist / 'notes.md').read_text(encoding='utf8').strip()
print('Release archives, licenses and SHA256 verified')
