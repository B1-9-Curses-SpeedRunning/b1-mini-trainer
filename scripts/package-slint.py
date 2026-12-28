"""Package just the release executable, attribution files and usage notes."""
from pathlib import Path
import hashlib
import json
import shutil
import sys
import zipfile

root = Path(__file__).resolve().parents[1]
delivery = Path(sys.argv[1]) if len(sys.argv)>1 else root/'delivery/final-validation'
package = delivery/'b1-mini-trainer-x64'
archive = package.with_suffix('.zip')
binary = root/'build/slint/windows/x64/release/b1-mini-trainer.exe'
data = binary.read_bytes()
if b'keybd_event' not in data or 'actions.txt'.encode('utf-16le') in data:
    raise SystemExit('Expected a production Release build')
if package.exists() or archive.exists():
    raise SystemExit('Output exists. Specify a new delivery directory.')

package.mkdir(parents=True)
shutil.copy2(binary,package)
shutil.copytree(root/'thirdparty/slint/notices',package/'licenses')
shutil.copy2(root/'scripts/体验说明.txt',package)
files = {p.relative_to(package).as_posix():p for p in package.rglob('*') if p.is_file()}
with zipfile.ZipFile(archive,'x',zipfile.ZIP_DEFLATED,compresslevel=9) as z:
    for name in sorted(files):
        z.write(files[name],name)
with zipfile.ZipFile(archive) as z:
    assert set(z.namelist()) == set(files)
    for name,p in files.items():
        assert z.read(name) == p.read_bytes()
files[archive.name] = archive
manifest = {name:dict(bytes=p.stat().st_size,sha256=hashlib.sha256(p.read_bytes()).hexdigest())
            for name,p in files.items()}
(delivery/'package.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2),encoding='utf8')
print(package,archive,manifest[binary.name])
