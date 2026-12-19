"""Compare the only PE icon group and every RT_ICON with the source ICO."""
from pathlib import Path
from struct import unpack_from
import sys

ICO = (Path(__file__).resolve().parents[1] / 'resources/AutoHideCN.ico').read_bytes()


def verify(data):
    pe = unpack_from('<I', data, 60)[0]
    assert data[pe:pe+4] == b'PE\0\0'
    opt = pe + 24
    assert unpack_from('<H', data, opt)[0] == 0x20b
    sections = opt + unpack_from('<H', data, pe + 20)[0]
    count = unpack_from('<H', data, pe + 6)[0]

    def offset(rva):
        for i in range(count):
            va, size, raw = unpack_from('<III', data, sections + 40*i + 12)
            if va <= rva < va + size:
                return raw + rva - va
        raise ValueError('Invalid resource address')

    root = offset(unpack_from('<I', data, opt + 128)[0])

    def entries(directory):
        pos = root + (directory & 0x7fffffff)
        n = sum(unpack_from('<HH', data, pos + 12))
        return dict(unpack_from('<II', data, pos + 16 + 8*i) for i in range(n))

    def resource(directory):
        leaf, = entries(directory).values()
        rva, size = unpack_from('<II', data, root + leaf)
        start = offset(rva)
        return data[start:start+size]

    types = entries(0)
    groups, icons = entries(types[14]), entries(types[3])
    assert set(groups) == {1}, 'Unexpected icon group'
    group = resource(groups[1])
    assert group[:6] == ICO[:6]
    frames = unpack_from('<H', ICO, 4)[0]
    assert len(icons) == frames
    sizes = []
    for i in range(frames):
        a, b = 6 + i*16, 6 + i*14
        assert group[b:b+12] == ICO[a:a+12]
        size, start = unpack_from('<II', ICO, a+8)
        icon = resource(icons[unpack_from('<H', group, b+12)[0]])
        width = ICO[a] or 256
        assert icon == ICO[start:start+size], f'Icon mismatch at {width}px'
        sizes.append(width)
    print('Verified icon group 1 against source ICO:', sizes)


if __name__ == '__main__':
    verify(Path(sys.argv[1]).read_bytes())
