"""Check the Slint rule in a temporary checkout after installing the package."""
from pathlib import Path
import hashlib
import shutil
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
work = Path(tempfile.mkdtemp(prefix='slint incremental ', dir=root/'build'))
for name in ('rules', 'src', 'thirdparty'):
    shutil.copytree(root/name, work/name)
shutil.copy(root/'xmake.lua', work)
ui = work/'src/gui/trainer-ui.slint'
control = ui.with_name('controls.slint')
resource = ui.with_name('test icon.svg')


def svg(color):
    resource.write_text(f'<svg xmlns="http://www.w3.org/2000/svg" width="16" height="16">'
                        f'<rect width="16" height="16" fill="{color}"/></svg>')


def build(name, regenerate):
    log = subprocess.check_output(['xmake','-v','-j','8','-P','.'],cwd=work)
    count = log.count(b'slint-compiler.exe')
    view = b'view.cpp.obj src' in log
    print(name,'slint-compiler',count,'view.cpp',view,flush=True)
    assert count == int(regenerate) and view == regenerate and b'cargo.exe' not in log
    return hashlib.sha256(next(work.rglob('trainer-ui.h')).read_bytes()).digest()


svg('blue')
ui.write_text(ui.read_text('utf8').replace('title: "小风灵', 'icon: @image-url("test icon.svg"); title: "小风灵', 1),
              encoding='utf8')
subprocess.run(['xmake','f','-y','-P','.','-p','windows','-a','x64','-m','release','--vs=2019'],cwd=work,check=True)
first = build('first',True)
assert build('noop',False) == first
control.write_text(control.read_text('utf8').replace('#6854cb','#734fcc'),encoding='utf8')
second = build('imported control',True)
assert first != second
svg('red')
third = build('embedded SVG',True)
assert third != second
ui.write_text(ui.read_text('utf8').replace('小风灵','测试应用'),encoding='utf8')
last = build('main slint',True)
assert last != third
(work/'src/controller.cpp').touch()
assert build('controller only',False) == last
assert build('noop again',False) == last
