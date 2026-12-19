"""Package the current build and extract its Chinese release notes."""
import hashlib
import re
from shutil import copyfile
from zipfile import ZipFile, ZIP_DEFLATED

from version import ROOT, VERSION, FILE_VERSION

dist = ROOT / 'dist'
dist.mkdir(exist_ok=True)
exe = ROOT / 'AutoHideCN.exe'
binary = exe.read_bytes()
if not binary.startswith(b'MZ') or any(
    (field + '\0').encode('utf-16le') not in binary for field in (VERSION, FILE_VERSION)
):
    raise SystemExit('程序与 VERSION 不匹配，请重新构建')

log = (ROOT / 'CHANGELOG.md').read_text(encoding='utf-8')
entries = re.split(r'^## (.+)$', log, flags=re.MULTILINE)
notes = [body.strip() for title, body in zip(entries[1::2], entries[2::2])
         if re.fullmatch(re.escape(VERSION) + r' - \d{4}-\d{2}-\d{2}', title)]
if len(notes) != 1 or not notes[0]:
    raise SystemExit('更新日志中需要唯一且非空的当前版本记录')
(dist / 'notes.md').write_text(notes[0] + '\n', encoding='utf-8')

copyfile(exe, dist / exe.name)
shared = ['LICENSE', 'CHANGELOG.md', 'licenses/Octicons-MIT.txt']
portable = ['AutoHideCN.exe', 'docs/使用说明.txt', *shared]
source = ['VERSION', 'README.md', '.editorconfig', '.gitattributes', '.gitignore', *shared]
for folder, suffixes in {
    'src': ('.c', '.h'), 'scripts': ('.py', '.cmd', '.sh'),
    'tests': ('.c', '.h', '.sh', '.ps1', '.py'), 'resources': ('.svg', '.ico', '.in'),
    'docs': ('.md', '.png', '.webp', '.txt'), 'imports': ('.def',),
}.items():
    source.extend(p.relative_to(ROOT).as_posix() for p in sorted((ROOT / folder).rglob('*'))
                  if p.is_file() and p.suffix in suffixes and not p.is_symlink())

assets = [dist / exe.name]
for label, files in [('windows-x64', portable), ('source', source)]:
    name = f'AutoHideCN-{VERSION}-{label}'
    target = dist / (name + '.zip')
    with ZipFile(target, 'w', ZIP_DEFLATED, compresslevel=9) as archive:
        for path in files:
            destination = path if label == 'source' else path.split('/')[-1]
            archive.write(ROOT / path, name + '/' + destination)
    with ZipFile(target) as archive:
        if archive.testzip() or len(set(archive.namelist())) != len(files):
            raise SystemExit(f'压缩包校验失败 {target}')
    assets.append(target)

with (dist / 'SHA256SUMS.txt').open('w', encoding='utf-8', newline='\n') as sums:
    for asset in assets:
        sums.write(f'{hashlib.sha256(asset.read_bytes()).hexdigest()}  {asset.name}\n')
        print(asset.name, asset.stat().st_size)
