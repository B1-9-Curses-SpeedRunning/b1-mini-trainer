#include "backend.h"
#include "config.h"
#include "view.h"
#include <windows.h>
#include <memory>

namespace {
void activateExistingWindow()
{
    // 原版只识别这个历史标题。当前标题不匹配时仍需提示后退出。
    HWND existing = FindWindow(nullptr, L"小风灵（作者：尖奕）");
    if (!existing) {
        MessageBox(nullptr, L"小风灵程序已经正在运行，无需再多运行一个！", L"提示", MB_OK | MB_ICONINFORMATION);
        return;
    }
    if (IsIconic(existing)) ShowWindow(existing, SW_RESTORE);
    SetForegroundWindow(existing);
    SetActiveWindow(existing);
    BringWindowToTop(existing);
}
}

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    auto handle = CreateMutex(nullptr, TRUE, L"XiaoFengling_WM_Program_Instance");
    bool duplicate = !handle || GetLastError() == ERROR_ALREADY_EXISTS;
    std::unique_ptr<void, decltype(&CloseHandle)> mutex(handle, CloseHandle);
    if (duplicate) {
        mutex.reset();
        activateExistingWindow();
        return 0;
    }

    try {
        wchar_t exe[MAX_PATH];
        DWORD length = GetModuleFileName(nullptr, exe, MAX_PATH);
        std::filesystem::path directory;
        if (length && length < MAX_PATH) directory = std::filesystem::path(exe).parent_path();
        ModBackend mod(directory);
        if (directory.empty() || !mod.checkFiles(true)) {
            MessageBox(nullptr, L"缺少必要的文件！\n程序将退出。", L"错误", MB_ICONERROR);
            return 1;
        }
        ConfigStore config(directory);
        return runUi(config, mod);
    } catch (...) {
        MessageBox(nullptr, L"无法初始化小风灵界面。", L"小风灵", MB_ICONERROR);
        return 1;
    }
}
