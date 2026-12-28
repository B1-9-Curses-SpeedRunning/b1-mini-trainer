"""Window-only smoke tests. Production mode never invokes a MOD action."""
from ctypes import (byref, create_string_buffer, create_unicode_buffer,
                    addressof, windll)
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

OUT = ROOT/'docs/client'
G = windll.gdi32
FILES = [EXE,'lark.config','fonts/fonts.conf','assets/lark-logo.png','assets/glyphicons-16.png']


def isolate(source=None):
    dest = Path(tempfile.mkdtemp(prefix='小风灵-',dir=BUILD))
    names = FILES + ([dll.name for dll in source.glob('*.dll')] if source else [])
    for name in names:
        target = dest/name
        target.parent.mkdir(exist_ok=True)
        shutil.copy((source or BUILD/'windows/x64/release')/name,target)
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
    scale = size(h)[0]/844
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


def check_pages(exe):
    p,h=launch(exe)
    try:
        time.sleep(.35)
        print('native', U.GetDpiForWindow(h), size(h),'display', U.GetSystemMetrics(0),U.GetSystemMetrics(1))
        for dpi in [96,120,144,192]:
            r = RECT()
            U.GetWindowRect(h,byref(r))
            send(h,0x2e0,dpi | dpi<<16,addressof(r))
            time.sleep(.25)
            assert size(h) == ((844*dpi+48)//96,(478*dpi+48)//96), size(h)
            print('layout',dpi,size(h))
            for i in range(4):
                click(h,70,141+50*i)
                img = screenshot(h,'page%d-%d'%(i,dpi))
                assert img.getpixel((30*dpi//96,(130+50*i)*dpi//96)) == (231,227,251)
                assert visible(h)==[[0,1,6,7,8],[2,3,4,5,8],[8],[8]][i]
        prefixes=['17','36','12','11','9','8','21','16','默']
        for i,value in zip(COMBOS,prefixes):
            send(U.GetDlgItem(h,i),12,0,addressof(create_unicode_buffer(value)))
        for dpi in [144,96,192,120]:
            U.GetWindowRect(h,byref(r))
            send(h,0x2e0,dpi | dpi<<16,addressof(r))
            assert [text(U.GetDlgItem(h,i)) for i in COMBOS]==prefixes
        print('No preset completion on DPI changes')
        close(p,h)
    finally:
        if p.poll() is None: p.kill()


def dialog(p,h,title):
    def find():
        d=window(p.pid,h)
        return d if d and text(d)==title else None
    return wait_for(find)


def dismiss(d, reply=0):
    post(d,273 if reply else 16,reply,0)
    wait_for(lambda: not U.IsWindow(d))


def interactions(exe):
    p,h = launch(exe)
    def key(d,vk):
        post(d,1124,256,vk)
        post(d,1124,257,vk)
    def done(t):
        dismiss(dialog(p,h,t))
        time.sleep(.08)
    def box(i):
        return U.GetDlgItem(h,COMBOS[i])
    try:
        time.sleep(.25)
        assert text(box(8))=='默认'
        click(h,75,241)
        click(h,743,114)
        edit=U.FindWindowExW(box(8),0,'Edit',None)
        assert send(edit,176,0,0)==2<<16
        for ch in '体验甲':
            send(edit,0x286,ord(ch),0)
        assert text(box(8))=='体验甲',text(box(8))
        send(edit,177,2,3)
        send(edit,258,ord('乙'),0)
        assert text(box(8))=='体验乙'
        screenshot(h,'name')
        click(h,718,36)
        done('成功')
        click(h,70,140)
        cb=box(0)
        numeric=U.FindWindowExW(cb,0,'Edit',None)
        send(numeric,177,0,-1)
        for ch in 'a12345678901':
            send(numeric,258,ord(ch),0)
        assert text(cb)=='1234567890',text(cb)
        send(numeric,177,0,-1)
        for ch in '771':
            send(numeric,258,ord(ch),0)
        click(h,644,190)
        done('提示')
        assert send(cb,326,0,0)==5
        click(h,600,191)
        assert send(cb,343,0,0)
        for vk in (38,13):
            post(numeric,256,vk,1)
            post(numeric,257,vk,0xc0000001)
            time.sleep(.12)
        wait_for(lambda:not send(cb,343,0,0))
        print('dropdown',text(cb))
        assert text(cb)=='108000'
        post(numeric,256,9,0)
        time.sleep(.1)
        post(h,256,13,0)
        done('提示')
        print('WM_IME_CHAR, selection, character, digit/length limit, dropdown, Tab/Enter OK')

        click(h,340,190)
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
        for i,cmd in enumerate([1001,1002,1007,1016,1018,1014,1024]):
            post(h,273,cmd,0)
            d=dialog(p,h,'设置快捷键')
            for k in [17,16,65+i,13]: key(d,k)
            done('设置成功')
        print('7 hotkeys recorded, reserved and duplicate rejected, Esc OK')
        click(h,70,290)
        click(h,660,408)
        dlg=dialog(p,h,'使用说明')
        screenshot(dlg,'usage')
        dismiss(dlg)
        click(h,758,408)
        dlg=dialog(p,h,'关于小风灵')
        screenshot(dlg,'about')
        dismiss(dlg)
        print('Help and About OK')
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
        assert text(box(8))=='体验乙'
        assert send(box(0),326,0,0)==5
        ini=exe.parent/'XiaoFenglingcf.ini'
        sections=['AtkBase','MaxHP','SzGroup','InfHP','Gunshi','NewFeature','Xueliang']
        read=lambda section: windll.kernel32.GetPrivateProfileIntW(section+'Hotkey','Key',0,str(ini))
        assert [read(s) for s in sections]==list(range(65,72))
        for cmd in [1032,1034,1037,1033,1036,1030,1040]:
            post(h,273,cmd,0)
            time.sleep(.08)
        assert [read(s) for s in sections]==[119,121,123,120,122,118,57]
        close(p,h)
        print('Named profile, favorites, hotkeys restarted and reset OK')
    finally:
        if p.poll() is None: p.kill()


if __name__=='__main__':
    OUT.mkdir(exist_ok=True)
    source=Path(sys.argv[1]).resolve() if len(sys.argv)>1 else None
    check_pages(isolate(source))
    interactions(isolate(source))
