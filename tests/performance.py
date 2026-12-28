"""Measure a clean release package. Do not dispatch any trainer actions."""
import json
import os
import statistics
import subprocess
import sys
import time
import tempfile
import zipfile
from pathlib import Path
import psutil
from gui import U,G,OUT,ROOT,wait_for,window,send,close,isolate,click,visible,size


def summary(p, process):
    mem=process.memory_info()
    cpu=process.cpu_times()
    return dict(workingSet=mem.rss, private=mem.private, cpuSec=cpu.user+cpu.system,
                handles=process.num_handles(), gdi=U.GetGuiResources(int(p._handle),0),
                user=U.GetGuiResources(int(p._handle),1))


def check_window(p,h):
    assert p.poll() is None, ('exit',p.returncode)
    assert U.IsWindow(h), ('closed',h)
    assert U.SendMessageTimeoutW(h,0,0,0,2,2000,None), ('no response',h,U.IsHungAppWindow(h))


def modules(process):
    # 映射的字体缓存文件名可能含用户 SID，只记录 DLL。
    return {Path(m.path).name for m in process.memory_maps() if m.path.lower().endswith('.dll')}


def ready(h):
    dc=U.GetDC(h)
    scale=size(h)[0]/844
    # Upper save button and separator below the last row.
    first=G.GetPixel(dc,round(694*scale),round(38*scale))
    last=G.GetPixel(dc,round(300*scale),round(76*scale)+round(349*scale))
    U.ReleaseDC(h,dc)
    return first==0xcb5468 and last==0xefe5e5


def measure(source, seconds):
    output=OUT/('performance-isolated.json' if '--isolated' in sys.argv else 'performance.json')
    env=dict(os.environ,PATH=os.environ['SystemRoot']+r'\System32')
    for k in ('FONTCONFIG_FILE','FONTCONFIG_PATH'):
        env.pop(k,None)
    samples=[]
    result={'runs':samples}
    exe=isolate(source)
    for n in range(6):
        start=time.perf_counter()
        p=subprocess.Popen([exe],cwd=ROOT,env=env)
        try:
            h=wait_for(lambda:window(p.pid))
            send(h,0,0,0)
            response=time.perf_counter()
            wait_for(lambda:ready(h))
            painted=time.perf_counter()
            process=psutil.Process(p.pid)
            time.sleep(1)
            sample=summary(p,process)
            sample.update(responseMs=round((response-start)*1000,1),paintMs=round((painted-start)*1000,1))
            print(n,sample,flush=True)
            samples.append(sample)
            if n==5:
                result['medians']={k:statistics.median(row[k] for row in samples[1:])
                                   for k in ['responseMs','paintMs','workingSet','private']}
                result['dpi']=U.GetDpiForWindow(h)
                result['client']=size(h)
                result['localModules']=[Path(x.path).name for x in process.memory_maps()
                                        if Path(x.path).parent==exe.parent]
                result['stressBefore']=summary(p,process)
                for i in range(100):
                    page=(i+1)%4
                    click(h,70,141+50*page)
                    assert visible(h)==[[0,1,6,7,8],[2,3,4,5,8],[8],[8]][page]
                wait_for(lambda:ready(h))
                idle=result['idle']=[]
                ini=exe.parent/'XiaoFenglingcf.ini'
                timestamp=ini.stat().st_mtime_ns
                previous=modules(process)
                start=time.perf_counter()
                while True:
                    elapsed=time.perf_counter()-start
                    check_window(p,h)
                    row=dict(seconds=round(elapsed,3),**summary(p,process))
                    row['iniChanged']=ini.stat().st_mtime_ns!=timestamp
                    current=modules(process)
                    if current-previous:
                        row['addedModules']=sorted(current-previous)
                    previous=current
                    idle.append(row)
                    print('idle',row,flush=True)
                    output.write_text(json.dumps(result,indent=2))
                    if elapsed>=seconds: break
                    time.sleep(min(30,seconds-elapsed))
                result['cpuPercentOneCore']=round(100*(idle[-1]['cpuSec']-idle[0]['cpuSec'])/elapsed,4)
            close(p,h)
        finally:
            if p.poll() is None:
                p.kill()
    result['cleanExit']=True
    output.write_text(json.dumps(result,indent=2))


def minimized(source, seconds):
    exe=isolate(source)
    p=subprocess.Popen([exe],cwd=ROOT)
    try:
        h=wait_for(lambda:window(p.pid))
        wait_for(lambda:ready(h))
        U.PostMessageW(h,274,0xf020,0)
        wait_for(lambda:U.IsIconic(h))
        process=psutil.Process(p.pid)
        start=time.perf_counter()
        before=modules(process)
        samples=[]
        while True:
            elapsed=time.perf_counter()-start
            check_window(p,h)
            assert U.IsIconic(h), ('no longer minimized',h)
            sample=dict(seconds=round(elapsed,3),**summary(p,process))
            samples.append(sample)
            print(sample,flush=True)
            (OUT/'minimized.json').write_text(json.dumps(dict(samples=samples),indent=2))
            if elapsed>=seconds: break
            time.sleep(min(30,seconds-elapsed))
        after=modules(process)
        close(p,h)
        result=dict(samples=samples,addedModules=sorted(after-before),cleanExit=True,
                    cpuPercentOneCore=round(100*(samples[-1]['cpuSec']-samples[0]['cpuSec'])/elapsed,4))
        (OUT/'minimized.json').write_text(json.dumps(result,indent=2))
    finally:
        if p.poll() is None: p.kill()


def compare(name):
    archives={'lark':'b1-mini-trainer-x64', 'original':'gui-comparison/slint-poc',
              'minimal':'slint-minimal/static', 'client':'slint-client/b1-mini-trainer-x64'}
    archive=ROOT/'delivery'/(archives[name]+'.zip')
    dest=Path(tempfile.mkdtemp(prefix='小风灵-',dir=ROOT/'build'))
    with zipfile.ZipFile(archive) as z:
        z.extractall(dest)
    exe=next(dest.glob('*.exe'))
    result=dict(exe=exe.stat().st_size,package=sum(f.stat().st_size for f in dest.rglob('*') if f.is_file()),
                zip=archive.stat().st_size,dll=len(list(dest.rglob('*.dll'))),runs=[])
    env=dict(os.environ,PATH=os.environ['SystemRoot']+r'\System32')
    for var in ('FONTCONFIG_PATH','FONTCONFIG_FILE','SLINT_SCALE_FACTOR'):
        env.pop(var,None)
    for n in range(6):
        start=time.perf_counter()
        p=subprocess.Popen([exe],cwd=ROOT/'build',env=env)
        try:
            h=wait_for(lambda:window(p.pid))
            check_window(p,h)
            ms=(time.perf_counter()-start)*1000
            assert size(h)[0]>=440, 'Expected a main window. Close any other trainer instances.'
            if name=='lark':
                assert U.GetDlgItem(h,1021)
            proc=psutil.Process(p.pid)
            time.sleep(1)
            result['runs'].append(dict(responseMs=round(ms,2),**summary(p,proc)))
            if n==5:
                result['dpi']=U.GetDpiForWindow(h)
                result['size']=size(h)
                result['localModules']=sorted(Path(x.path).name for x in proc.memory_maps() if Path(x.path).parent==dest)
                time.sleep(14)
                samples=[]
                for _ in range(5):
                    samples.append(proc.memory_info().rss)
                    time.sleep(.5)
                result['stable']=statistics.median(samples)
                for state in ('idle','minimized'):
                    if state=='minimized':
                        U.ShowWindow(h,6)
                        wait_for(lambda:U.IsIconic(h))
                        time.sleep(1)
                    before=summary(p,proc)
                    t=time.perf_counter()
                    for _ in range(4):
                        time.sleep(5)
                        check_window(p,h)
                        assert bool(U.IsIconic(h))==(state=='minimized')
                    after=summary(p,proc)
                    dt=time.perf_counter()-t
                    result[state]=dict(before=before,after=after,seconds=dt,
                        cpuPercentOneCore=round(100*(after['cpuSec']-before['cpuSec'])/dt,4))
                U.ShowWindow(h,9)
                wait_for(lambda:not U.IsIconic(h))
            close(p,h)
        finally:
            if p.poll() is None: p.kill()
    for field in ['responseMs','workingSet']:
        result[field]=statistics.median(r[field] for r in result['runs'][1:])
    result['cleanExit']=True
    (OUT/(name+'.json')).write_text(json.dumps(result,indent=2))
    print(name,result['responseMs'],result['stable'],flush=True)


if __name__=='__main__':
    if '--isolated' in sys.argv:
        sys.stderr=sys.stdout=(ROOT/'build/performance-slint.log').open('w',encoding='utf8')
    if '--compare' in sys.argv:
        for name in sys.argv[2:]:
            if not name.startswith('--'): compare(name)
        sys.exit(0)
    test = minimized if '--minimized' in sys.argv else measure
    test(Path(sys.argv[1]).resolve(), int(sys.argv[2]) if len(sys.argv)>2 else 300)
