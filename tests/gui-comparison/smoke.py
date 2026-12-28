"""Launch only the two local PoCs. No game or trainer actions."""
import ctypes as c
import os
from pathlib import Path
import statistics
import subprocess
import sys
import time

import psutil

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import gui

U = gui.U
gui.OUT = gui.ROOT / 'docs/gui-comparison'


def window(pid):
    found = []

    @c.WINFUNCTYPE(c.c_bool, c.c_void_p, c.c_void_p)
    def check(h, _):
        owner = c.c_uint()
        U.GetWindowThreadProcessId(h, c.byref(owner))
        if owner.value == pid and U.IsWindowVisible(h) and gui.size(h)[0] >= 400:
            found.append(h)
        return True

    U.EnumWindows(check, 0)
    return next(iter(found), None)


def test(name, folder=None, delay=3):
    exe = folder / 'slint-poc.exe' if folder else gui.ROOT / 'delivery/gui-comparison' / name / (name + '.exe')
    folder = exe.parent
    env = dict(os.environ, PATH=os.environ['SystemRoot'] + r'\System32')
    p = subprocess.Popen([exe], cwd=gui.BUILD, env=env)
    try:
        h = gui.wait_for(lambda: window(p.pid))
        proc = psutil.Process(p.pid)
        time.sleep(delay)
        samples = []
        for _ in range(5):
            samples.append(proc.memory_info().rss / 2**20)
            time.sleep(.5)
        print(name, gui.size(h), U.GetDpiForWindow(h), samples, statistics.median(samples))
        local = {Path(m.path).name.lower() for m in proc.memory_maps() if Path(m.path).parent == folder}
        print(sorted(local))
        assert all(dll.name.lower() in local for dll in folder.glob('*.dll'))
        image = gui.screenshot(h, name)
        assert image.getextrema()[0][1] - image.getextrema()[0][0] > 50
        gui.post(h, 0x10, 0, 0)
        assert p.wait(4) == 0
    finally:
        if p.poll() is None:
            p.kill()
        print('exit', p.wait())


if __name__ == '__main__' and sys.argv[1:] == ['--minimal']:
    gui.OUT = gui.BUILD / 'slint-minimal'
    gui.OUT.mkdir(parents=True, exist_ok=True)
    test('official', gui.ROOT / 'delivery/gui-comparison/slint-poc', 15)
    for variant in ['software', 'femtovg', 'static']:
        test(variant, gui.ROOT / 'delivery/slint-minimal' / variant, 15)
elif __name__ == '__main__':
    for name in sys.argv[1:] or ['slint-poc', 'soui4-poc']:
        test(name)
