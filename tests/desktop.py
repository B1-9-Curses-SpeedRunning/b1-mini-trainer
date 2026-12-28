"""Run tests on a separate Win32 desktop without switching the user's display."""
import ctypes as c
from ctypes import wintypes as w
import os
from pathlib import Path
import subprocess
import sys


class StartupInfo(c.Structure):
    _fields_ = [('cb', w.DWORD), ('reserved', w.LPWSTR), ('desktop', w.LPWSTR),
                ('title', w.LPWSTR), ('position_size_flags', w.DWORD*8),
                ('show', w.WORD), ('size', w.WORD), ('reserved_and_stdio', w.HANDLE*4)]


class ProcessInfo(c.Structure):
    _fields_ = [('process', w.HANDLE), ('thread', w.HANDLE), ('pid', w.DWORD), ('tid', w.DWORD)]


if __name__ == '__main__':
    user = c.WinDLL('user32', use_last_error=True)
    kernel = c.WinDLL('kernel32', use_last_error=True)
    user.CreateDesktopW.restype = w.HANDLE
    desk = 'B1Performance' + str(os.getpid())
    handle = user.CreateDesktopW(desk, None, None, 0, 0x01ff, None)
    if not handle:
        raise c.WinError(c.get_last_error())
    info = StartupInfo(c.sizeof(StartupInfo), None, desk)
    child = ProcessInfo()
    try:
        args = [sys.executable, Path(__file__).with_name('performance.py'), *sys.argv[1:], '--isolated']
        if sys.argv[1:2] == ['--run']:
            args = [sys.executable, '-X', 'utf8', '-u', *sys.argv[2:]]
        command = c.create_unicode_buffer(subprocess.list2cmdline(args))
        if not kernel.CreateProcessW(sys.executable, command, None, None, False, 0, None, None,
                                     c.byref(info), c.byref(child)):
            raise c.WinError(c.get_last_error())
        result = w.DWORD()
        if kernel.WaitForSingleObject(w.HANDLE(child.process), -1) != 0 or not kernel.GetExitCodeProcess(
                w.HANDLE(child.process), c.byref(result)):
            raise c.WinError(c.get_last_error())
        sys.exit(result.value)
    finally:
        for item in (child.thread, child.process):
            if item:
                kernel.CloseHandle(w.HANDLE(item))
        user.CloseDesktop(w.HANDLE(handle))
