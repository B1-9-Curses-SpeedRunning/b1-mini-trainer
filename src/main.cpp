#include <windows.h>
#include "trainer.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HANDLE hMutex = CreateMutex(NULL, TRUE, L"XiaoFengling_WM_Program_Instance");
    if (hMutex == NULL || GetLastError() == ERROR_ALREADY_EXISTS)
    {
        // 互斥体已存在，说明程序已经在运行
        if (hMutex)
        {
            CloseHandle(hMutex);
        }

        // 查找已运行的窗口
        HWND hExistingWnd = FindWindow(NULL, L"小风灵（作者：尖奕）");
        if (hExistingWnd)
        {
            // 恢复窗口（如果最小化）
            if (IsIconic(hExistingWnd))
            {
                ShowWindow(hExistingWnd, SW_RESTORE);
            }

            // 激活窗口
            SetForegroundWindow(hExistingWnd);
            SetActiveWindow(hExistingWnd);
            BringWindowToTop(hExistingWnd);
        }
        else
        {
            // 如果找不到窗口，显示提示信息
            MessageBox(NULL,
                L"小风灵程序已经正在运行，无需再多运行一个！",
                L"提示",
                MB_OK | MB_ICONINFORMATION);
        }

        return 0; // 退出当前实例
    }

    int result = 1;
    if (!checkFiles())
        MessageBox(nullptr, L"缺少必要的文件！\n程序将退出。", L"错误", MB_ICONERROR);
    else {
        try {
            result = runUi();
        } catch (...) {
            MessageBox(nullptr, L"无法初始化小风灵界面。", L"小风灵", MB_ICONERROR);
        }
    }
    CloseHandle(hMutex);
    return result;
}
