"""Window-only smoke tests. Production mode never invokes a MOD action."""
from ctypes import byref, create_string_buffer, windll
import os
from ctypes.wintypes import POINT, RECT
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import tempfile
import time
from PIL import Image
from regression import ROOT, BUILD, EXE, U, COMBOS, launch, wait_for, window, text, send, post

OUT = ROOT/'docs/slint-client'
OUT.mkdir(exist_ok=True)
G = windll.gdi32
FILES = [EXE,'lark.config','fonts/fonts.conf','assets/lark-logo.png','assets/glyphicons-16.png']


def isolate(source=None):
    dest = Path(tempfile.mkdtemp(prefix='小风灵-',dir=BUILD))
    source = source or BUILD/'slint/windows/x64/release'
    names = (FILES if (source/'lark.config').exists() else [EXE]) + [dll.name for dll in source.glob('*.dll')]
    for name in names:
        target = dest/name
        target.parent.mkdir(exist_ok=True)
        shutil.copy(source/name,target)
    return dest/EXE


def size(h):
    r = RECT()
    assert U.GetClientRect(h,byref(r))
    return r.right,r.bottom


def screenshot(h, name):
    w, height = size(h)
    dc = U.GetDC(h)
    mem = G.CreateCompatibleDC(dc)
    bmp = G.CreateCompatibleBitmap(dc,w,height)
    old = G.SelectObject(mem,bmp)
    assert G.BitBlt(mem,0,0,w,height,dc,0,0,0xcc0020)
    G.SelectObject(mem,old)
    raw = create_string_buffer(4*w*height)
    info = struct.pack('IiiHHIIIIII',40,w,-height,1,32,0,0,0,0,0,0)
    assert G.GetDIBits(mem,bmp,0,height,raw,info,0)
    G.DeleteObject(bmp)
    G.DeleteDC(mem)
    U.ReleaseDC(h,dc)
    img = Image.frombytes('RGB',(w,height),raw.raw,'raw','BGRX')
    img.save(OUT/(name+'.png'))
    return img


def click(h,x,y):
    scale = size(h)[0]/(844 if U.GetDlgItem(h,1021) else 920)
    pt = POINT(round(x*scale),round(y*scale))
    target = h
    for _ in range(12):
        child = U.ChildWindowFromPointEx(target,pt,1)
        if not child or child==target:
            break
        assert U.IsChild(h,child)
        U.MapWindowPoints(target,child,byref(pt),1)
        target = child
    pos = pt.x | pt.y << 16
    for msg in (512,513,514):
        assert post(target,msg,int(msg==513),pos)
    time.sleep(.14)


def visible(h):
    return [i for i,c in enumerate(COMBOS) if U.IsWindowVisible(U.GetDlgItem(h,c))]


def close(p,h):
    post(h,16,0,0)
    assert p.wait(6)==0


def dialog(p,h,title):
    def find():
        d=window(p.pid,h)
        return d if d and text(d)==title else None
    return wait_for(find)


def dismiss(d, reply=0):
    post(d,273 if reply else 16,reply,0)
    wait_for(lambda: not U.IsWindow(d))


def check_pages(exe):
    for percent in (125,100,150,200):
        env = dict(os.environ)
        env.pop('SLINT_SCALE_FACTOR',None)
        if percent != 125:
            env['SLINT_SCALE_FACTOR'] = str(percent/100)
        p,h = launch(exe,env)
        try:
            time.sleep(.4)
            scale = percent / 100 if percent != 125 else U.GetDpiForWindow(h)/96
            print('scale',scale,'OS dpi',U.GetDpiForWindow(h),'client',size(h))
            assert size(h) == (round(920*scale),round(520*scale))
            for i in range(4):
                click(h,70,146+52*i)
                img = screenshot(h,f'page{i}-{round(scale*100)}')
                assert img.getpixel((round(32*scale),round((134+i*52)*scale))) == (231,227,251)
            if percent == 125:
                click(h,110,480)
                screenshot(h,'about')
                click(h,580+50,415+35)
                click(h,734,464)
                screenshot(h,'usage')
                click(h,460,416)
                post(h,274,0xf030,0)
                wait_for(lambda:U.IsZoomed(h))
                time.sleep(.25)
                assert size(h)[0]>img.width
                post(h,274,0xf120,0)
                wait_for(lambda:not U.IsZoomed(h))
            close(p,h)
        finally:
            if p.poll() is None: p.kill()


def interactions(exe):
    p,h = launch(exe)
    def key(d,vk):
        post(d,1124,256,vk)
        post(d,1124,257,vk)
    def done(t):
        dismiss(dialog(p,h,t))
        time.sleep(.08)
    positions=[(0,206),(0,374),(1,134),(0,262),(0,430),(0,150),(0,318)]
    def button(i,reset=False):
        page,y=positions[i]
        click(h,70,146+52*page)
        click(h,(544 if page else 480) if reset else (395 if page else 340),y)
    try:
        time.sleep(.35)
        button(0)
        d=dialog(p,h,'设置快捷键')
        screenshot(d,'key')
        key(d,116)
        key(d,13)
        done('快捷键冲突')
        assert U.IsWindow(d)
        for k in (17,16,118,13): key(d,k)
        done('快捷键冲突')
        assert U.IsWindow(d)
        # A second process owns Ctrl+Shift+F15. Exercise the OS error and rollback.
        assert U.RegisterHotKey(None,1,6,126)
        try:
            for k in (17,16,126,13): key(d,k)
            done('快捷键冲突')
            assert U.IsWindow(d)
        finally:
            U.UnregisterHotKey(None,1)
        key(d,27)
        wait_for(lambda:not U.IsWindow(d))
        send(h,0,0,0)
        if U.RegisterHotKey(None,1,6,119):
            U.UnregisterHotKey(None,1)
            raise AssertionError('Ctrl+Shift+F8 was not restored')
        print('External RegisterHotKey conflict rejected, original registration restored')
        for i in range(7):
            button(i)
            d=dialog(p,h,'设置快捷键')
            for k in [17,16,65+i,13]: key(d,k)
            done('设置成功')
        print('7 hotkeys recorded, reserved and duplicate rejected, Esc OK')
        post(h,274,0xf020,0)
        wait_for(lambda:U.IsIconic(h))
        second = subprocess.Popen([exe],cwd=exe.parent)
        try:
            duplicate=wait_for(lambda:window(second.pid))
            assert text(duplicate)=='提示'
            dismiss(duplicate)
            assert second.wait(3)==0
        finally:
            if second.poll() is None: second.kill()
        post(h,274,0xf120,0)
        wait_for(lambda:not U.IsIconic(h))
        r=RECT()
        U.GetWindowRect(h,byref(r))
        U.SetWindowPos(h,None,r.left+25,r.top+25,0,0,5)
        moved=RECT()
        U.GetWindowRect(h,byref(moved))
        assert moved.left==r.left+25
        assert send(h,132,0,(moved.left+154)|((moved.top+16)<<16))==2
        post(h,260,115,0x203e0001)
        assert p.wait(4)==0
        print('Minimize, duplicate launch, restore, caption hit-test, move, Alt+F4 OK')

        p,h=launch(exe)
        time.sleep(.35)
        ini=exe.parent/'XiaoFenglingcf.ini'
        sections=['AtkBase','MaxHP','SzGroup','InfHP','Gunshi','NewFeature','Xueliang']
        read=lambda section: windll.kernel32.GetPrivateProfileIntW(section+'Hotkey','Key',0,str(ini))
        assert [read(s) for s in sections]==list(range(65,72))
        for i in range(7):
            button(i,True)
        assert [read(s) for s in sections]==[119,121,123,120,122,118,57]
        close(p,h)
        print('Seven hotkeys restarted and reset OK')
    finally:
        if p.poll() is None: p.kill()


if __name__=='__main__':
    source=Path(sys.argv[1]).resolve() if len(sys.argv)>1 else None
    check_pages(isolate(source))
    interactions(isolate(source))
