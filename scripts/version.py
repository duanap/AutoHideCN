"""Read the single product version and derive Windows version fields."""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def windows_version(value):
    match = re.fullmatch(r'(0|[1-9]\d*)\.(0|[1-9]\d*)\.(0|[1-9]\d*)(?:-rc\.([1-9]\d*))?', value, re.ASCII)
    if not match:
        raise ValueError('VERSION 应为 X.Y.Z 或 X.Y.Z-rc.N')
    major, minor, patch, rc = map(int, match.groups('65535'))
    if max(major, minor, patch, rc) > 65535 or (match[4] and rc == 65535):
        raise ValueError('Windows 版本字段溢出，修订号 65535 保留给正式版')
    return f'{major}.{minor}.{patch}.{rc}', (major << 16) | minor, (patch << 16) | rc


VERSION = (ROOT / 'VERSION').read_text(encoding='utf-8').strip()
FILE_VERSION, MS, LS = windows_version(VERSION)
