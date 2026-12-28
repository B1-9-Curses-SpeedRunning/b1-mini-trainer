"""Compare additional damaged/legacy cases and click the actual Lark controls in an instrumented build."""
import json
import time
from gui import click, close, dialog, isolate, screenshot, OUT
from regression import U, send, post, text, launch, wait_for, COMBOS, ROOT, compile_test


def mode_cases(exe):
    root=exe.parent
    ini=root/'XiaoFenglingcf.ini'
    ini.write_text('[State]\nFirstRun=0\nComboCurrentText=旧档\n'
                   '[MaxHPState]\nLastNumber=0\nSwitchOn=1\n'
                   '[AtkBaseCombo]\nCurrentText=78\n[AtkBaseState]\nLastNumber=95\n'
                   '[XueliangCombo]\nCurrentText=84\n[GunshiState]\nLastNumber=480\n'
                   '[SavedValues]\n旧档=91,,245,12,34,56,78\n'
                   '[SzHuoCustom]\nValues=-1,0,54,54,101\n'
                   '[NewFeatureHotkey]\nKey=120\nModifiers=6\n'
                   '[XueliangHotkey]\nKey=90\nModifiers=2\n',encoding='utf-16')
    def values():
        return [text(U.GetDlgItem(h,i)) for i in COMBOS]
    def markers():
        return sorted(x.name for x in root.glob('_*'))
    p,h=launch(exe)
    try:
        results={'legacy':values(), 'count':send(U.GetDlgItem(h,1010),326,0,0)}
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


def buttons(exe):
    p,h=launch(exe)
    try:
        time.sleep(.25)
        post(h,273,1001,0)
        recorder=dialog(p,h,'设置快捷键')
        for i in range(1001,1008):
            send(h,786,i,0)
        post(recorder,16,0,0)
        wait_for(lambda:not U.IsWindow(recorder))
        send(h,0,0,0)
        assert not (exe.parent/'actions.txt').exists()
        print('No MOD actions during initialization or seven WM_HOTKEY messages during recording')
        for i in range(6):
            click(h,784,139+i*52)
            send(h,0,0,0)
        screenshot(h,'active')
        click(h,72,190)
        click(h,774,128)
        send(h,0,0,0)
        screenshot(h,'elements')
        markers=sorted(f.name for f in exe.parent.glob('_*'))
        assert markers==json.loads((ROOT/'docs/regression-baseline.json').read_text('utf8'))['buttons'],markers
        close(p,h)
        trace=(exe.parent/'actions.txt').read_text().splitlines()
        baseline=json.loads((ROOT/'docs/regression-baseline.json').read_text('utf8'))['actions']
        prefix=baseline[:baseline.index('-123')+2]
        assert trace[:len(prefix)]==prefix
        print('Lark clicks matched',len(prefix),'events, all seven controls')
    finally:
        if p.poll() is None: p.kill()


if __name__=='__main__':
    old=compile_test(True)
    new=compile_test(False)
    legacy=mode_cases(old)
    candidate=mode_cases(new)
    (OUT/'compatibility.json').write_text(json.dumps(candidate,ensure_ascii=False,indent=2),encoding='utf8')
    assert legacy==candidate,[key for key in legacy if legacy[key]!=candidate[key]]
    print('Extra legacy samples match, including fallback, partial failures, multiple markers and abnormal exit')
    buttons(isolate(new.parent))
