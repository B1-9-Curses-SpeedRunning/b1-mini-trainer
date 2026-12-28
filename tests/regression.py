"""Build disposable baseline and candidate, compare real Windows messages, files and INI."""
from ctypes import (WINFUNCTYPE, c_bool, c_longlong, c_void_p, c_uint,
                    byref, create_unicode_buffer, windll, addressof)
from pathlib import Path
import configparser
import json
import shutil
import subprocess
import sys
import tempfile
import time

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / 'build'
EXE = 'b1-mini-trainer.exe'
U = windll.user32
U.SetProcessDpiAwarenessContext(c_void_p(-4))
U.SendMessageW.argtypes = U.PostMessageW.argtypes = [c_void_p, c_uint, c_longlong, c_longlong]
COMBOS = [1004, 1006, 1009, 1010, 1011, 1012, 1019, 1026, 1021]
send = U.SendMessageW
post = U.PostMessageW


def compile_test(legacy):
    work = Path(tempfile.mkdtemp(dir=BUILD))
    if legacy:
        subprocess.run(['git','archive','9f0c484','src','xmake.lua','-o',work/'old.tar'],cwd=ROOT,check=True)
        subprocess.run(['tar','-xf','old.tar'],cwd=work,check=True)
    else:
        shutil.copytree(ROOT/'src',work/'src')
        shutil.copy(ROOT/'xmake.lua',work)
    shutil.copy(ROOT/'tests/trace.h', work)
    project = work/'xmake.lua'
    contents = project.read_text(encoding='utf-8').replace('"build/lark/', '"'+BUILD.as_posix()+'/lark/')
    project.write_text('add_includedirs(".")\nadd_cxxflags("/FItrace.h", {force=true})\n'+contents,encoding='utf-8')
    for args in [['f','-p','windows','-a','x64','-m','release','--vs=2019'],[]]:
        subprocess.run(['xmake',*args,'-P','.'],cwd=work,check=True)
    exe = next(work.rglob(EXE))
    data = exe.read_bytes()
    if b'keybd_event' in data or b'SendInput' in data or 'actions.txt'.encode('utf-16-le') not in data:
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
        if h != exclude and owner.value == pid and U.IsWindowVisible(h) and (buf.value=="#32770" or (not exclude and U.GetDlgItem(h,1021))):
            found.append(h)
        return True
    U.EnumWindows(check, 0)
    return found[0] if found else None


def launch(exe):
    p = subprocess.Popen([exe],cwd=exe.parent)
    try:
        h = wait_for(lambda: window(p.pid))
        send(h,0,0,0)
        wait_for(lambda: U.GetDlgItem(h,1021))
        return p,h
    except Exception:
        if p.poll() is None:
            p.kill()
        raise


def run(exe):
    p, h = launch(exe)
    folder = exe.parent
    ini = folder/'XiaoFenglingcf.ini'
    def values():
        return [text(U.GetDlgItem(h,i)) for i in COMBOS]
    def edit(i,v):
        send(U.GetDlgItem(h,COMBOS[i]),12,0,addressof(create_unicode_buffer(v)))
    def markers():
        return sorted(f.name for f in folder.glob('_*') if f.is_file())
    def command(cmd, *replies):
        if replies:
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
        assert send(box,334,item,0)==item
        command(ident | 65536)
    def close():
        post(h,16,0,0)
        assert p.wait(5)==0
    def snapshot():
        config = configparser.RawConfigParser()
        config.read(ini, encoding='mbcs')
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
        results['counts']=[send(U.GetDlgItem(h,i),326,0,0) for i in COMBOS]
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


if __name__=='__main__':
    BUILD.mkdir(exist_ok=True)
    for legacy in [True,False]:
        exe = compile_test(legacy)
        print(exe,flush=True)
        data = run(exe)
        (BUILD/('old.json' if legacy else 'new.json')).write_text(
            json.dumps(data,ensure_ascii=False,indent=2), encoding='utf-8')
        if legacy:
            baseline=data
            if '--baseline' in sys.argv:
                break
        else:
            assert baseline==data, [k for k in baseline if baseline[k]!=data[k]]
            print('MATCH',len(data),'snapshots',len(data['actions']),'move/key events')

