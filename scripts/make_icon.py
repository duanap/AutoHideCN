"""Pack Inkscape exports into an ICO. Only used when the vector changes."""
from pathlib import Path
from subprocess import check_output
from struct import pack

root = Path(__file__).resolve().parents[1] / 'resources'
sizes = (16, 20, 24, 32, 40, 48, 64, 256)
directory = pack('<HHH', 0, 1, len(sizes))
data = bytearray()
for size in sizes:
    png = check_output(['inkscape', 'AutoHideCN.svg', '-w', str(size), '--export-type=png', '-o', '-'], cwd=root)
    assert png.startswith(b'\x89PNG')
    directory += pack('<BBBBHHII', size % 256, size % 256, 0, 0, 1, 32,
                      len(png), 6 + 16 * len(sizes) + len(data))
    data.extend(png)
(root / 'AutoHideCN.ico').write_bytes(directory + data)
