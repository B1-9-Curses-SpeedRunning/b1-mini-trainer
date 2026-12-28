"""Validate the Windows Release executable and build the portable distribution."""
import argparse
import hashlib
from pathlib import Path
import re
import struct
import subprocess
import zipfile

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('output', nargs='?', type=Path, default=root/'delivery')
parser.add_argument('--tag', help='Require the published tag to match v<project version>')
args = parser.parse_args()

version = subprocess.check_output([
    'xmake', 'lua', '-P', '.', '-c', "import('core.project.project'); print(project.version())"
], cwd=root, text=True).strip()
if not re.fullmatch(r'[0-9]+\.[0-9]+\.[0-9]+', version):
    raise SystemExit(f'Expected a three-part project version, got {version!r}')
tag = 'v' + version
if args.tag is not None and args.tag != tag:
    raise SystemExit(f'Expected release tag {tag}, got {args.tag!r}')

name = 'b1-mini-trainer'
binary = root/f'build/slint/windows/x64/release/{name}.exe'
data = binary.read_bytes()
pe = struct.unpack_from('<I', data, 0x3c)[0]
if (data[:2] != b'MZ' or data[pe:pe+6] != b'PE\0\0\x64\x86'
        or b'keybd_event' not in data or 'actions.txt'.encode('utf-16le') in data):
    raise SystemExit('Expected a production Windows x64 executable')
versions = subprocess.check_output([
    'powershell.exe', '-NoProfile', '-NonInteractive', '-Command',
    '$v = (Get-Item -LiteralPath .\\b1-mini-trainer.exe).VersionInfo; '
    '$v.ProductVersion; $v.FileVersion; $v.OriginalFilename'
], cwd=binary.parent, text=True).splitlines()
if versions != [version, version + '.0', binary.name]:
    raise SystemExit(f'Unexpected EXE metadata for {tag}: {versions}')

usage = (root/'scripts/体验说明.txt').read_bytes().replace(b'@VERSION@', version.encode('ascii'))
if not usage.startswith(f'小风灵 {tag} '.encode('utf8')):
    raise SystemExit('Invalid version in 体验说明.txt')
sources = {binary.name: data, '体验说明.txt': usage}
for notice in ('CC-BY-ND-4.0.txt', 'LicenseRef-Slint-Royalty-free-2.0.md',
               'OFL-1.1-RFN.txt', 'THIRDPARTY.md'):
    source = root/'thirdparty/slint/notices'/notice
    if not source.is_file() or not source.stat().st_size:
        raise SystemExit(f'Missing or empty file: {source}')
    sources['licenses/' + notice] = source.read_bytes()

package = args.output/name
archive = args.output/f'{name}-{tag}-windows-x64.zip'
checksum = args.output/'SHA256SUMS.txt'
if any(path.exists() for path in (package, archive, checksum)):
    raise SystemExit('Output exists. Specify a new delivery directory.')

package.mkdir(parents=True)
(package/'licenses').mkdir()
with zipfile.ZipFile(archive, 'x', zipfile.ZIP_DEFLATED, compresslevel=9) as z:
    for member, content in sources.items():
        dest = package/member
        dest.write_bytes(content)
        z.write(dest, f'{name}/{member}')
with zipfile.ZipFile(archive) as z:
    if z.namelist() != [f'{name}/{member}' for member in sources]:
        raise SystemExit('Unexpected archive contents')
    for member, content in sources.items():
        if z.read(f'{name}/{member}') != content:
            raise SystemExit(f'Archive verification failed: {member}')

digest = hashlib.sha256(archive.read_bytes()).hexdigest()
checksum.write_text(f'{digest}  {archive.name}\n', encoding='ascii', newline='\n')
print(package, archive, digest, sep='\n')
