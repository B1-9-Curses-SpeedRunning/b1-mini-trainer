"""Build disposable baseline and candidate, compare real Windows messages, files and INI."""
from ctypes import (WINFUNCTYPE, c_bool, c_longlong, c_void_p, c_uint,
                    byref, create_unicode_buffer, windll, addressof)
from pathlib import Path
import configparser
import ctypes as c
import json
import shutil
import subprocess
import sys
import tempfile
import time

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / 'build'
EXE = 'b1-mini-trainer.exe'
MAIN = '小风灵v' + subprocess.check_output([
    'xmake', 'lua', '-P', '.', '-c', "import('core.project.project'); print(project.version())"
], cwd=ROOT, text=True).strip()
U = windll.user32
U.SetProcessDpiAwarenessContext(c_void_p(-4))
U.SendMessageW.argtypes = U.PostMessageW.argtypes = [c_void_p, c_uint, c_longlong, c_longlong]
COMBOS = [1004, 1006, 1009, 1010, 1011, 1012, 1019, 1026, 1021]
send = U.SendMessageW
post = U.PostMessageW


def compile_test(legacy):
    work = Path(tempfile.mkdtemp(dir=BUILD))
    if legacy:
        reference = ROOT/'reference'
        for name in ('main.cpp','resource.h'):
            (work/name).write_text((reference/name).read_text('gbk'), encoding='utf8')
        for name in ('b1-mini-trainer.rc','logo.ico'):
            shutil.copy(reference/name, work)
        shutil.copy(ROOT/'tests/reference.lua', work/'xmake.lua')
    else:
        for directory in ['src','rules','thirdparty']:
            shutil.copytree(ROOT/directory,work/directory)
        shutil.copy(ROOT/'tests/slint-test.h', work)
        shutil.copy(ROOT/'xmake.lua',work)
    shutil.copy(ROOT/'tests/trace.h', work)
    project = work/'xmake.lua'
    contents = project.read_text(encoding='utf-8')
    if not legacy:
        contents = 'add_defines("B1_RECORDER")\n'+contents
    project.write_text('add_includedirs(".")\nadd_cxxflags("/FItrace.h", {force=true})\n'+contents,encoding='utf-8')
    for args in [['f','-y','-p','windows','-a','x64','-m','release'],[]]:
        subprocess.run(['xmake',*args,'-P','.'],cwd=work,check=True)
    exe = next(work.rglob(EXE))
    data = exe.read_bytes()
    # Slint itself imports SendInput. Check every application object before linking it into a test run.
    objects = list(work.rglob('*.cpp.obj'))
    if (not objects or b'keybd_event' in data or (legacy and b'SendInput' in data)
            or any(b'SendInput' in obj.read_bytes() for obj in objects)
            or 'actions.txt'.encode('utf-16-le') not in data):
        raise RuntimeError("Refusing to run a test build without the input recorder")
    return exe


def wait_for(fn, timeout=4):
    until = time.monotonic()+timeout
    while time.monotonic()<until:
        result = fn()
        if result:
            return result
        time.sleep(.005)
    raise AssertionError(fn)


def text(h):
    buf = create_unicode_buffer(1024)
    send(h, 13, len(buf), addressof(buf))
    return buf.value


def window(pid, exclude=0):
    found = []
    @WINFUNCTYPE(c_bool, c_void_p, c_void_p)
    def check(h, _):
        owner = c_uint()
        U.GetWindowThreadProcessId(h, byref(owner))
        buf = create_unicode_buffer(128)
        U.GetClassNameW(h,buf,128)
        if h != exclude and owner.value == pid and U.IsWindowVisible(h) and (buf.value=="#32770" or
                (not exclude and (U.GetDlgItem(h,1021) or text(h) in (MAIN,'Slint  ·  控件体验')))):
            found.append(h)
        return True
    U.EnumWindows(check, 0)
    return found[0] if found else None


def launch(exe, env=None):
    p = subprocess.Popen([exe],cwd=exe.parent,env=env)
    try:
        h = wait_for(lambda: window(p.pid))
        send(h,0,0,0)
        wait_for(lambda: U.GetDlgItem(h,1021) or text(h)==MAIN)
        return p,h
    except Exception:
        if p.poll() is None:
            p.kill()
        raise


def read_values(h):
    if U.GetDlgItem(h,1021):
        return [text(U.GetDlgItem(h,i)) for i in COMBOS]
    buf = create_unicode_buffer(4110)
    result = []
    for i in range(len(COMBOS)):
        send(h,13,4096+i,addressof(buf))
        result.append(buf.value)
    return result


def count(h,i):
    box = U.GetDlgItem(h,COMBOS[i])
    return send(box,326,0,0) if box else send(h,0x8001,i,0)


def set_value(h,i,v):
    buf = create_unicode_buffer(v)
    box = U.GetDlgItem(h,COMBOS[i])
    if box:
        send(box,12,0,addressof(buf))
    else:
        data = (c.c_size_t * 3)(i,2*len(v),addressof(buf))
        assert send(h,74,0,addressof(data))


def run(exe):
    folder = exe.parent
    ini = folder/'b1-mini-trainer.ini'
    # Win32 creates ANSI profiles by default. Preserve Chinese names on English runners.
    encoding = 'mbcs' if windll.kernel32.GetACP() == 936 else 'utf-16'
    if encoding == 'utf-16':
        ini.write_text('', encoding=encoding)
    p, h = launch(exe)
    def values():
        return read_values(h)
    def edit(i,v):
        set_value(h,i,v)
    def markers():
        return sorted(f.name for f in folder.glob('_*') if f.is_file())
    def command(cmd, *replies):
        if replies and not U.GetDlgItem(h,1021):
            send(h,273,cmd,0)
            for reply in replies:
                assert send(h,0x8003,reply,0), (cmd,reply,text(h))
        elif replies:
            post(h,273,cmd,0)
            for reply in replies:
                dialog = wait_for(lambda: window(p.pid,h))
                if reply==1:
                    post(dialog,16,0,0)
                else:
                    assert U.GetDlgItem(dialog,reply), (cmd,reply,text(dialog))
                    post(dialog,273,reply,0)
                wait_for(lambda: not U.IsWindow(dialog))
        else:
            send(h,273,cmd,0)
        send(h,0,0,0)
    def select(index,item):
        ident = COMBOS[index]
        box = U.GetDlgItem(h,ident)
        if box:
            assert send(box,334,item,0)==item
            command(ident | 65536)
        else:
            assert send(h,0x8002,index,item)
    def close():
        post(h,16,0,0)
        assert p.wait(5)==0
    def snapshot():
        config = configparser.RawConfigParser()
        config.read(ini, encoding=encoding)
        return {s:dict(config[s]) for s in config.sections()}
    try:
        results = {'first':values(), 'created':markers()}
        assert len(results['created'])==8
        for cmd in (1015,1003,1017,1025,1005,1013,1008):
            command(cmd)
        results['buttons']=markers()
        for key in (1006,1001,1004,1007,1002,1005,1003):
            send(h,786,key,0)
        results['hotkeys']=markers()
        for val in ('-7','108001','bad'):
            edit(0,val)
            command(1003)
            results[val]=values()[0]
            command(1003)
        for val in ('','361'):
            edit(7,val)
            command(1025,1)
        edit(7,'131')
        edit(0,'217')
        command(1041,1)
        edit(0,'invalid')
        command(1041,1)
        edit(0,'0')
        command(1041,1)
        for i,cmd in enumerate([1041,1043,1045,1047,1050,1052,1038,1055]):
            edit(i,str(231+i))
            command(cmd,1)
            command(cmd,1)
        select(6,1)
        results['selection']=snapshot().get('GunshiCombo')
        edit(3,'99')
        command(1047,1)
        edit(3,'79')
        command(1047,1)
        command(1020,1)
        command(1022,1)
        edit(8,'')
        command(1020,1)
        edit(8,'试验甲')
        command(1020,1)
        edit(0,'567')
        command(1020,7)
        results['declined']=snapshot()['SavedValues']
        command(1020,6,1)
        select(8,0)
        results['default']=values()
        select(8,1)
        results['named']=values()
        (folder/'_szHuo_-1').unlink()
        command(1008)
        results['partial']=markers()
        close()
        results['exit']=markers()
        results['ini']=snapshot()
        p,h=launch(exe)
        results['restart']=values()
        results['counts']=[count(h,i) for i in range(len(COMBOS))]
        command(1022,7)
        command(1022,6,1)
        for i,cmd in enumerate([1042,1044,1046,1049,1051,1053,1039,1056]):
            edit(i,str(231+i))
            command(cmd,6,1)
        results['deleted']=values()
        close()
        results['deletedIni']=snapshot()
        results['actions']=(folder/'actions.txt').read_text().splitlines()
        return results
    finally:
        if p.poll() is None:
            p.kill()
            p.wait()


def snapshot(exe, filename):
    print(exe,flush=True)
    data = run(exe)
    (BUILD/filename).write_text(json.dumps(data,ensure_ascii=False,indent=2), encoding='utf-8')
    return data


def compare(baseline_only=False):
    BUILD.mkdir(exist_ok=True)
    old = compile_test(True)
    baseline = snapshot(old,'old.json')
    if baseline_only:
        return
    new = compile_test(False)
    data = snapshot(new,'new.json')
    assert baseline==data, [k for k in baseline if baseline[k]!=data[k]]
    assert data == json.loads((ROOT/'docs/regression-baseline.json').read_text('utf8'))
    print('MATCH',len(data),'snapshots',len(data['actions']),'move/key events')
    return old,new


if __name__=='__main__':
    compare('--baseline' in sys.argv)
