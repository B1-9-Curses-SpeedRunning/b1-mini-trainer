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
from regression import ROOT, BUILD, EXE, U, launch, wait_for, window, text, send, post

OUT = Path(os.environ.get('B1_TEST_OUTPUT', BUILD/'tests'))
OUT.mkdir(parents=True,exist_ok=True)
G = windll.gdi32


def isolate(source=None):
    dest = Path(tempfile.mkdtemp(prefix='小风灵-',dir=BUILD))
    source = source or BUILD/'slint/windows/x64/release'
    shutil.copy(source/EXE,dest)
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
    scale = size(h)[0]/920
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


def close(p,h):
    post(h,16,0,0)
    assert p.wait(6)==0


MAIN = '小风灵v0.4.0'


def key(h,vk,system=False):
    code=1|(U.MapVirtualKeyW(vk,0)<<16)|(int(35<=vk<=40)<<24)
    assert post(h,260 if system else 256,vk,code)
    assert post(h,261 if system else 257,vk,code|0xc0000000)
    time.sleep(.055)


def dialog(p,h,title):
    wait_for(lambda: p.poll() is None and text(h)==title+' · '+MAIN)
    return h


def dismiss(h, reply=0):
    title=text(h)
    if reply:
        assert reply==6 and title.startswith('确认')
        click(h,624,325)
    else:
        key(h,13)
    wait_for(lambda:text(h)!=title)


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
            assert send(h,127,0,0) and send(h,127,1,0)
            for i in range(4):
                click(h,70,146+52*i)
                img = screenshot(h,f'page{i}-{round(scale*100)}')
                logo = img.crop(tuple(round(v*scale) for v in (26,29,50,53)))
                assert logo.getcolors(1) is None, 'Sidebar logo is blank'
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
        time.sleep(.15)
        screenshot(d,'key')
        key(d,13)
        done('提示')
        dialog(p,h,'设置快捷键')
        key(d,116)
        key(d,13)
        done('快捷键冲突')
        dialog(p,h,'设置快捷键')
        for k in (17,16,118,13): key(d,k)
        done('快捷键冲突')
        dialog(p,h,'设置快捷键')
        # A second process owns Ctrl+Shift+F15. Exercise the OS error and rollback.
        assert U.RegisterHotKey(None,1,6,126)
        def retry():
            dialog(p,h,'快捷键冲突')
            assert U.RegisterHotKey(None,2,6,119)
            assert U.UnregisterHotKey(None,2)
            done('快捷键冲突')
            dialog(p,h,'设置快捷键')
            assert not U.RegisterHotKey(None,2,6,119)
        try:
            for k in (17,16,126,13): key(d,k)
            retry()
            for k in (17,16): key(d,k)
            assert post(h,257,119,0xc0000001)
            assert post(h,257,126,0xc0000001)
            key(h,13)
            dialog(p,h,'快捷键冲突')
            screenshot(h,'conflict')
            retry()
        finally:
            U.UnregisterHotKey(None,1)
        key(d,27)
        wait_for(lambda:text(h)==MAIN)
        send(h,0,0,0)
        if U.RegisterHotKey(None,1,6,119):
            U.UnregisterHotKey(None,1)
            raise AssertionError('Ctrl+Shift+F8 was not restored')
        print('External RegisterHotKey conflict rejected, original registration restored')
        # Exercise VK codes that cannot be reconstructed from Slint KeyEvent.text.
        ini=exe.parent/'b1-mini-trainer.ini'
        def stored(name):
            return windll.kernel32.GetPrivateProfileIntW('AtkBaseHotkey',name,-1,str(ini))
        for vk in (97,49,9,37,187):
            button(0)
            dialog(p,h,'设置快捷键')
            alt=vk!=9
            key(h,18 if alt else 16,alt)
            if vk==49: assert post(h,256,50,1)
            key(h,vk,alt)
            if vk==49: assert post(h,257,50,0xc0000001)
            key(h,13)
            done('设置成功')
            assert (stored('Modifiers'),stored('Key'))==(1 if alt else 4,vk)
        button(0,True)
        button(0)
        dialog(p,h,'设置快捷键')
        post(h,16,0,0)
        wait_for(lambda:text(h)==MAIN)
        assert stored('Key')==119
        print('Alt, numpad, top row, Tab, arrow, OEM key and close during capture OK')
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
            post(duplicate,16,0,0)
            wait_for(lambda:not U.IsWindow(duplicate))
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
        ini=exe.parent/'b1-mini-trainer.ini'
        sections=['AtkBase','MaxHP','SzGroup','InfHP','Gunshi','NewFeature','Xueliang']
        read=lambda section: windll.kernel32.GetPrivateProfileIntW(section+'Hotkey','Key',0,str(ini))
        assert [read(s) for s in sections]==list(range(65,72))
        for i in range(7):
            button(i,True)
        assert [read(s) for s in sections]==[119,121,123,120,122,118,57]
        print('Seven hotkeys restarted and reset OK')
        button(0)
        dialog(p,h,'设置快捷键')
        assert U.RegisterHotKey(None,1,6,119)
        try:
            key(h,27)
            wait_for(lambda:text(h)==MAIN)
            send(h,0,0,0)
        finally:
            U.UnregisterHotKey(None,1)
        send(h,6,1,0)
        if U.RegisterHotKey(None,1,6,119):
            U.UnregisterHotKey(None,1)
            raise AssertionError('WM_ACTIVATE did not recover Ctrl+Shift+F8')
        close(p,h)
        for vk in (119,121,123,120,122,118,57):
            assert U.RegisterHotKey(None,1,6,vk)
            assert U.UnregisterHotKey(None,1)
        print('Activation recovered unavailable key, all seven released on exit OK')
    finally:
        if p.poll() is None: p.kill()


def read_only(exe):
    ini=exe.parent/'b1-mini-trainer.ini'
    ini.write_text('[State]\nFirstRun=1\n',encoding='utf-16')
    original=ini.read_bytes()
    ini.chmod(0o444)
    p,h=launch(exe)
    try:
        time.sleep(.4)
        click(h,787,40)
        dismiss(dialog(p,h,'提示'))
        click(h,70,250)
        click(h,817,120)
        key(h,ord('8'))
        click(h,787,40)
        screenshot(dialog(p,h,'错误'),'error')
        dismiss(h)
        close(p,h)
        assert ini.read_bytes()==original
        print('Read-only INI: error and no write OK')
    finally:
        ini.chmod(0o666)
        if p.poll() is None: p.kill()


if __name__=='__main__':
    source=Path(sys.argv[1]).resolve() if len(sys.argv)>1 else None
    check_pages(isolate(source))
    interactions(isolate(source))
    read_only(isolate(source))
