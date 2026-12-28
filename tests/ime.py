"""Interactive Windows IME test. Stop immediately if the trainer loses focus."""
import ctypes as c
from ctypes.wintypes import POINT
from pathlib import Path
import sys
import time
from PIL import ImageGrab
from gui import U, OUT, click, isolate, launch, close, post, screenshot, dialog, dismiss, size

K = c.windll.kernel32
U.GetKeyboardLayout.restype = U.GetClipboardData.restype = c.c_void_p
K.GlobalLock.restype = K.GlobalAlloc.restype = c.c_void_p


def clipboard(replace=None):
    assert U.OpenClipboard(None)
    try:
        if replace is None:
            assert U.CountClipboardFormats() <= 4 and all(U.IsClipboardFormatAvailable(f) for f in (1,7,13,16))
            h = c.c_void_p(U.GetClipboardData(13))
            data = K.GlobalLock(h)
            assert data
            try:
                return c.wstring_at(data)
            finally:
                K.GlobalUnlock(h)
        data = c.create_unicode_buffer(replace)
        h = c.c_void_p(K.GlobalAlloc(2,c.sizeof(data)))
        dest = K.GlobalLock(h)
        assert dest
        c.memmove(dest,data,c.sizeof(data))
        K.GlobalUnlock(h)
        assert U.EmptyClipboard() and U.SetClipboardData(13,h)
    finally:
        U.CloseClipboard()


def check(exe):
    original = clipboard()
    front = U.GetForegroundWindow()
    p,h = launch(exe)
    previous = None
    tid = U.GetWindowThreadProcessId(h,None)
    def guard():
        assert p.poll() is None and U.GetForegroundWindow()==h and U.GetWindowThreadProcessId(h,None)==tid
    def key(v, ctrl=False, shift=False):
        if isinstance(v,str): v = ord(v)
        pressed = []
        try:
            for code in ([17] if ctrl else []) + ([16] if shift else []) + [v]:
                guard()
                U.keybd_event(code,U.MapVirtualKeyW(code,0),int(35<=code<=40),0)
                pressed.append(code)
        finally:
            for code in reversed(pressed):
                U.keybd_event(code,U.MapVirtualKeyW(code,0),2+int(35<=code<=40),0)
        time.sleep(.1)
    def layout(lang):
        layouts = (c.c_void_p*16)()
        n = U.GetKeyboardLayoutList(16,layouts)
        hk = next(x for x in layouts[:n] if x&65535==lang)
        guard()
        post(h,0x50,0,hk)
        time.sleep(.35)
        assert U.GetKeyboardLayout(tid)&65535==lang
    try:
        time.sleep(.55)
        if U.GetForegroundWindow()!=h:
            last = (c.c_uint*2)(8,0)
            assert U.GetLastInputInfo(last) and (K.GetTickCount()-last[1])%2**32 > 5000
            assert front == U.GetForegroundWindow()
            other,me = U.GetWindowThreadProcessId(front,None),K.GetCurrentThreadId()
            assert U.AttachThreadInput(me,other,True)
            try:
                U.SetForegroundWindow(h)
            finally:
                U.AttachThreadInput(me,other,False)
            time.sleep(.3)
        guard()
        assert size(h)==(1150,650)
        click(h,70,250)
        click(h,820,121)
        layout(0x804)
        for word in ['ZHONGWEN','SHURU']:
            for ch in word: key(ch)
            time.sleep(.45)
            guard()
            pos=POINT()
            U.ClientToScreen(h,c.byref(pos))
            ImageGrab.grab((pos.x,pos.y,pos.x+1150,pos.y+650),all_screens=True).save(OUT/('candidate-'+word+'.png'))
            key(32)
        layout(0x409)
        key('A',ctrl=True)
        key('C',ctrl=True)
        previous = U.GetClipboardSequenceNumber()
        value = clipboard()
        print('IME result',value)
        screenshot(h,'ime')
        assert value=='中文输入'
        key(35)
        key('V',ctrl=True)
        key(37,shift=True)
        key(37,shift=True)
        key('8')
        key('A',ctrl=True)
        key('C',ctrl=True)
        previous = U.GetClipboardSequenceNumber()
        screenshot(h,'selection')
        assert clipboard()=='中文输入中文8', clipboard()
        click(h,786,41)
        dismiss(dialog(p,h,'成功'))
        close(p,h)
        ini=(exe.parent/'b1-mini-trainer.ini').read_text('mbcs')
        assert '中文输入中文8=' in ini
        print('IME candidates, two commits, select/copy/paste, replace selection, saved INI OK')
    finally:
        if previous and U.GetClipboardSequenceNumber()==previous:
            clipboard(original)
        if p.poll() is None: p.kill()


if __name__=='__main__':
    check(isolate(Path(sys.argv[1]).resolve() if len(sys.argv)>1 else None))
