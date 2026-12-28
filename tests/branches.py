"""Additional Win32/Slint comparison in disposable recorder directories."""
import ctypes as c
import json
import subprocess
from gui import OUT, isolate, close
from regression import U, launch, send, post, text, window, wait_for, read_values, set_value


def branches(source, name):
    exe = isolate(source)
    root = exe.parent
    ini = root/'b1-mini-trainer.ini'
    result = {}
    health_pauses = []
    actions = {}
    end = 0
    p,h = launch(exe)

    def step(label, command, hotkey=False):
        nonlocal end
        send(h,786 if hotkey else 273,command,0)
        events=(root/'actions.txt').read_text().splitlines()
        start,end=end,len(events)
        actions[label]=events[start:]
        if label in ('staff locked hotkey','health equal','health zero','health second fails'):
            release=events.index('-17',start)
            assert events[release+1].lstrip('!').startswith('_maxHP_')
            health_pauses.append(release)
        result[label] = dict(values=read_values(h), markers=sorted(x.name for x in root.glob('_*')),
                             ini=ini.read_text('mbcs') if ini.exists() else '')

    try:
        for field,value in enumerate(['108000','108001','-1','108000','108001','bad','0007','0']):
            set_value(h,field,value)
        step('attack limit',1001,True)
        # Default selection resets the visible checkboxes in reference, not the switch logic.
        box=U.GetDlgItem(h,1021)
        if box:
            assert send(box,334,0,0)==0
            send(h,273,1021|65536,0)
        else:
            assert send(h,0x8002,8,0)
        step('attack after default',1003)
        for field,value in enumerate(['','108001','-1','108000','108001','bad','0007','0']):
            set_value(h,field,value)
        step('empty attack',1003)
        step('max limit',1002,True)
        step('elements limits',1003,True)
        step('staff leading zeros',1013)
        for value in ('-5','108001'):
            set_value(h,6,value)
            step('staff '+value,1013)
        with (root/'_szDu_108000').open('rb'):
            step('elements partial off',1008)
        step('elements retry off',1008)
        with (root/'_maxHP_108000').open('rb'):
            step('max locked off',1005)
        step('max retry off',1005)
        with (root/'_infHP_0').open('rb'):
            step('infinite locked on',1004,True)
        step('infinite retry on',1017)
        with (root/'_infHP_1').open('rb'):
            step('infinite locked off',1017)
        step('infinite retry off',1017)
        with (root/'_gunshi_108000').open('rb'):
            set_value(h,6,'210')
            step('staff locked button',1013)
            step('staff locked hotkey',1005,True)
        set_value(h,1,'360')
        set_value(h,7,'360')
        step('health equal',1007,True)
        set_value(h,7,'0')
        step('health zero',1025)
        set_value(h,7,'169')
        (root/'_maxHP_360').rename(root/'_maxHP_-1')
        (root/'_maxHP_169').touch()
        step('health first fails',1025)
        step('health second fails',1007,True)
        close(p,h)
        result['exit']=sorted(x.name for x in root.glob('_*'))
        events=result['actions']=(root/'actions.txt').read_text().splitlines()
        ctrl_f10=['+17','+121','-121','-17']
        assert actions['health first fails']==['!_maxHP_169','_maxHP_360',*ctrl_f10]
        assert actions['health second fails']==['_maxHP_169',*ctrl_f10,'!_maxHP_360']
        times=list(map(float,(root/'times.txt').read_text().splitlines()))
        assert len(times)==len(events)
        gaps=[round(b-a,3) for a,b in zip(times,times[1:])]
        for i,(a,b,ms) in enumerate(zip(events,events[1:],gaps)):
            if i in health_pauses:
                assert ms>=49,(a,b,ms)
            if b=='+17':
                assert a.startswith('_') and ms>=49,(a,b,ms)
            if a.startswith('+') or b=='-17':
                assert ms>=9,(a,b,ms)
        (OUT/(name+'-branches.json')).write_text(json.dumps(dict(cases=result,gapsMs=gaps),
            ensure_ascii=False,indent=2),encoding='utf8')
        print(name,len(result)-2,'operations',len(events),'events, timing OK',flush=True)
        return result
    finally:
        if p.poll() is None: p.kill()


def startup_failure(source):
    exe=isolate(source)
    (exe.parent/'_atkBase_directory').mkdir()
    p=subprocess.Popen([exe],cwd=exe.parent)
    try:
        h=wait_for(lambda:window(p.pid))
        assert text(h)=='错误' and '缺少必要的文件' in text(U.GetDlgItem(h,65535))
        post(h,16,0,0)
        assert p.wait(4)==1
        assert len([x for x in exe.parent.glob('_*') if x.is_file()])==7
        assert not (exe.parent/'b1-mini-trainer.ini').exists()
    finally:
        if p.poll() is None: p.kill()


def duplicate(reference, source):
    # Use a real reference window, first unchanged, then give it the historical caption.
    exe=isolate(reference)
    p,h=launch(exe)
    try:
        for matching in (False,True):
            if matching:
                title=c.create_unicode_buffer('小风灵（作者：尖奕）')
                assert send(h,12,0,c.addressof(title))
            U.ShowWindow(h,6)
            wait_for(lambda:U.IsIconic(h))
            other=isolate(source)
            second=subprocess.Popen([other],cwd=other.parent)
            try:
                if not matching:
                    prompt=wait_for(lambda:window(second.pid))
                    assert text(prompt)=='提示' and U.IsIconic(h)
                    post(prompt,16,0,0)
                assert second.wait(4)==0
                assert not list(other.parent.glob('_*'))
                if matching:
                    wait_for(lambda:not U.IsIconic(h))
                    print('Matched old caption, restored, foreground HWND matches:',U.GetForegroundWindow()==h)
            finally:
                if second.poll() is None: second.kill()
        close(p,h)
    finally:
        if p.poll() is None: p.kill()
