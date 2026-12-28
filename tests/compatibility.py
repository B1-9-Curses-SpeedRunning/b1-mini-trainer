"""Compare additional damaged/legacy cases and click the actual Slint controls in an instrumented build."""
import json
import time
from gui import MAIN, key as press, click, close, dialog, dismiss, isolate, screenshot, OUT
from regression import U, send, post, text, launch, wait_for, read_values, count, set_value, ROOT, compare


def mode_cases(exe):
    root=exe.parent
    ini=root/'b1-mini-trainer.ini'
    ini.write_text('[State]\nFirstRun=0\nComboCurrentText=旧档\n'
                   '[MaxHPState]\nLastNumber=0\nSwitchOn=1\n'
                   '[AtkBaseCombo]\nCurrentText=78\n[AtkBaseState]\nLastNumber=95\n'
                   '[XueliangCombo]\nCurrentText=84\n[GunshiState]\nLastNumber=480\n'
                   '[SavedValues]\n旧档=91,,245,12,34,56,78\n'
                   '[SzHuoCustom]\nValues=-1,0,54,54,101\n'
                   '[NewFeatureHotkey]\nKey=120\nModifiers=6\n'
                   '[XueliangHotkey]\nKey=90\nModifiers=2\n',encoding='utf-16')
    def values():
        return read_values(h)
    def markers():
        return sorted(x.name for x in root.glob('_*'))
    p,h=launch(exe)
    try:
        results={'legacy':values(), 'count':count(h,3)}
        assert results['legacy']==['91','245','12','34','56','78','480','84','旧档'],results['legacy']
        assert results['count']==7
        results['startupFallback']=ini.read_text('utf-16')
        assert 'LastNumber=360' in results['startupFallback']
        assert '[XueliangHotkey]\nKey=57\nModifiers=2' in results['startupFallback']
        (root/'_gunshi_0').unlink()
        send(h,786,1005,0)
        results['missingStaff']=markers()
        assert '_maxHP_245' in results['missingStaff']
        (root/'_maxHP_245').unlink()
        send(h,273,1025,0)
        send(h,273,1003,0)
        results['beforeCrash']=markers()
        p.kill()
        p.wait()
        p,h=launch(exe)
        results['crashRestart']=markers()
        assert '_atkBase_91' in results['crashRestart']
        assert '_maxHP_-1' in results['crashRestart']
        assert '_gunshi_0' in results['crashRestart']
        (root/'_atkBase_42').touch()
        send(h,273,1003,0)
        results['duplicate']=markers()
        close(p,h)
        results['trace']=(root/'actions.txt').read_text().splitlines()
        results['after']=markers()
        results['saved']=ini.read_text('utf-16')
        return results
    finally:
        if p.poll() is None: p.kill()


def file_cases(exe):
    root=exe.parent
    ini=root/'b1-mini-trainer.ini'
    ini.write_text('[State]\nFirstRun=0\nComboCurrentText=AbC中文\n'
                   '[SavedValues]\naBc中文=,,172,,,360,1,2,3,4,100,,\n'
                   '[AtkBaseCustom]\nValues=,,+11x,-1,4294967296,,0, 9,\n',encoding='utf-16')
    source=root/'_atkBase_-1'
    target=root/'_atkBase_172'
    source.write_bytes(b'keep')
    p,h=launch(exe)
    try:
        assert read_values(h)==['172','360','1','2','3','4','100','169','aBc中文']
        assert count(h,0)==7
        assert source.read_bytes()==b'keep'
        target.write_bytes(b'existing')
        send(h,273,1003,0)
        assert target.read_bytes()==b'existing' and source.read_bytes()==b'keep'
        target.unlink()
        with source.open('rb'):
            send(h,273,1003,0)
            assert not target.exists()
        send(h,273,1003,0)
        assert target.read_bytes()==b'keep'
        close(p,h)
        assert source.read_bytes()==b'keep'
        assert (root/'actions.txt').read_text().splitlines()[:3]==['!_atkBase_172']*2+['_atkBase_172']
        print('Chinese path, case, empty tokens, prefix parsing, existing target and locked rename OK')
    finally:
        if p.poll() is None: p.kill()


def modal_hotkeys(exe):
    p,h=launch(exe)
    try:
        set_value(h,0,'851')
        send(h,273,1041,0)
        dialog(p,h,'提示')
        send(h,273,1003,0)
        assert not (exe.parent/'actions.txt').exists()
        send(h,786,1001,0)
        assert (exe.parent/'_atkBase_851').exists()
        for _ in range(3):
            assert send(h,0x8004,0,0)==5 and read_values(h)[0]=='851'
        dismiss(dialog(p,h,'提示'))
        set_value(h,7,'')
        send(h,273,1042,0)
        dialog(p,h,'确认删除')
        for _ in range(2):
            send(h,786,1007,0)
            dialog(p,h,'提示')
        send(h,786,1001,0)
        press(h,13)
        dismiss(dialog(p,h,'提示'))
        press(dialog(p,h,'确认删除'),27)
        wait_for(lambda:text(h)==MAIN)
        assert count(h,0)==5 and (exe.parent/'_atkBase_-1').exists()
        keys=['+17','+112','-112','-17']
        assert (exe.parent/'actions.txt').read_text().splitlines()==['_atkBase_851',*keys,'_atkBase_-1',*keys]
        close(p,h)
        p,h=launch(exe)
        assert count(h,0)==5
        close(p,h)
        print('Modal hotkeys, nested warnings, repeated initialization and restart OK')
    finally:
        if p.poll() is None: p.kill()


def buttons(exe):
    p,h=launch(exe)
    try:
        time.sleep(.25)
        post(h,273,1001,0)
        recorder=dialog(p,h,'设置快捷键')
        for i in range(1001,1008):
            send(h,786,i,0)
        press(recorder,27)
        wait_for(lambda:text(h)==MAIN)
        send(h,0,0,0)
        assert not (exe.parent/'actions.txt').exists()
        print('No MOD actions during initialization or seven WM_HOTKEY messages during recording')
        for i in range(6):
            click(h,860,150+i*56)
            send(h,0,0,0)
        screenshot(h,'active')
        click(h,72,190)
        click(h,860,134)
        send(h,0,0,0)
        screenshot(h,'elements')
        markers=sorted(f.name for f in exe.parent.glob('_*'))
        assert markers==json.loads((ROOT/'docs/regression-baseline.json').read_text('utf8'))['buttons'],markers
        close(p,h)
        trace=(exe.parent/'actions.txt').read_text().splitlines()
        baseline=json.loads((ROOT/'docs/regression-baseline.json').read_text('utf8'))['actions']
        prefix=baseline[:baseline.index('-123')+2]
        assert trace[:len(prefix)]==prefix
        print('Slint clicks matched',len(prefix),'events, all seven controls')
    finally:
        if p.poll() is None: p.kill()


def editors(exe):
    p,h=launch(exe)
    def key(v):
        press(h,ord(v) if isinstance(v,str) else v)
    def done(title,reply=0):
        dismiss(dialog(p,h,title),reply)
        time.sleep(.12)
    try:
        time.sleep(.4)
        click(h,70,250)
        click(h,817,120)
        for ch in '780': key(ch)
        assert read_values(h)[8]=='780',read_values(h)
        click(h,787,40)
        done('成功')
        click(h,787,40)
        dialog(p,h,'确认覆盖')
        screenshot(h,'overwrite')
        click(h,70,146)
        dialog(p,h,'确认覆盖')
        key(13)
        wait_for(lambda:text(h)==MAIN)
        click(h,787,40)
        dialog(p,h,'确认覆盖')
        key(9)
        key(13)
        done('成功')
        click(h,70,146)
        click(h,653,206)
        key(40)
        key(13)
        assert read_values(h)[0]=='217',read_values(h)
        click(h,726,40)
        key(38)
        key(13)
        assert read_values(h)[8]=='默认' and read_values(h)[0]=='172'
        click(h,726,40)
        key(40)
        key(13)
        assert read_values(h)[8]=='780'
        close(p,h)
        p,h=launch(exe)
        time.sleep(.35)
        assert read_values(h)[8]=='780'
        click(h,860,40)
        dialog(p,h,'确认删除')
        screenshot(h,'delete')
        key(27)
        wait_for(lambda:text(h)==MAIN)
        assert count(h,8)==2
        click(h,860,40)
        done('确认删除',6)
        done('成功')
        assert read_values(h)[8]=='默认' and count(h,8)==1
        print('Profile name focus/select, save, switch, restart, delete OK')
        for i,y in enumerate([206,374,250,310,369,428,430,318]):
            click(h,70,198 if 2<=i<=5 else 146)
            before=count(h,i)
            click(h,577,y)
            for k in [35,8,8,8,*str(710+i)]: key(k)
            assert read_values(h)[i]==str(710+i), (i,read_values(h))
            if i==0:
                for k in ['A',*'12345678']: key(k)
                assert read_values(h)[i]=='7101234567',read_values(h)
                for _ in range(7): key(8)
                key(9)
                key(13)
            else:
                click(h,712,y)
            done('提示')
            if i==0:
                key(13)
                done('提示')
            assert count(h,i)==before+1
            click(h,657,y)
            if i==0: screenshot(h,'dropdown')
            key(38)
            key(13)
            assert read_values(h)[i]!=str(710+i),read_values(h)
            click(h,657,y)
            key(40)
            key(13)
            assert read_values(h)[i]==str(710+i),read_values(h)
            click(h,774,y)
            done('确认删除',6)
            done('提示')
            assert count(h,i)==before and not read_values(h)[i]
        close(p,h)
        print('All 8 Slint editors, number/length limits, Tab/Enter, dropdown arrows, add/delete OK')
    finally:
        if p.poll() is None: p.kill()


if __name__=='__main__':
    from branches import branches, startup_failure, duplicate
    old,new=compare()
    for program in (old,new):
        startup_failure(program.parent)
        duplicate(old.parent,program.parent)
    assert branches(old.parent,'reference')==branches(new.parent,'candidate')
    file_cases(isolate(old.parent))
    legacy=mode_cases(isolate(old.parent))
    candidate=mode_cases(isolate(new.parent))
    (OUT/'compatibility.json').write_text(json.dumps(candidate,ensure_ascii=False,indent=2),encoding='utf8')
    assert legacy==candidate,[key for key in legacy if legacy[key]!=candidate[key]]
    print('Extra legacy samples match, including fallback, partial failures, multiple markers and abnormal exit')
    file_cases(isolate(new.parent))
    modal_hotkeys(isolate(new.parent))
    buttons(isolate(new.parent))
    editors(isolate(new.parent))
