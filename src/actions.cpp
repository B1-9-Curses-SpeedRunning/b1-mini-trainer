#include "trainer.h"
#include "win32.h"
#include <algorithm>
#include <filesystem>
#include <thread>

using namespace std::chrono_literals;
using std::this_thread::sleep_for;
using std::filesystem::path;

bool enabled[ActionCount]{};

namespace {
path directory;
enum Marker { Base, Limit, Han, Huo, Du, Lei, Life, Gunshi };
constexpr const wchar_t* prefix[] = {
    L"_atkBase_", L"_maxHP_", L"_szHan_", L"_szHuo_", L"_szDu_", L"_szLei_", L"_infHP_", L"_gunshi_"
};

// 旧版每次操作都重新找第一个同前缀文件，不能缓存上一次成功的名字。
path findMarker(int index, bool create = false)
{
    auto pattern = directory / prefix[index];
    WIN32_FIND_DATA data;
    HANDLE search = FindFirstFile((pattern.native() + L"*").c_str(), &data);
    if (search == INVALID_HANDLE_VALUE) {
        if (!create) return {};
        pattern += index < Life ? L"-1" : L"0";
        HANDLE file = CreateFile(pattern.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file == INVALID_HANDLE_VALUE) return {};
        CloseHandle(file);
        return pattern;
    }
    path found;
    do {
        if (!(data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            found = directory / data.cFileName;
            break;
        }
    } while (FindNextFile(search, &data));
    FindClose(search);
    return found;
}

bool renameMarker(int index, int value)
{
    auto file = findMarker(index);
    auto target = directory / (prefix[index] + std::to_wstring(value));
    return !file.empty() && MoveFile(file.c_str(), target.c_str());
}

void sendKey(BYTE key)
{
    int waited = 0;
    while ((GetAsyncKeyState(VK_CONTROL) | GetAsyncKeyState(VK_SHIFT) | GetAsyncKeyState(VK_MENU)) & 0x8000) {
        sleep_for(10ms);
        if ((waited += 10) >= 10000) break;
    }
    sleep_for(50ms);
    if (key != VK_F5) {
        keybd_event(VK_CONTROL, 0, 0, 0);
        sleep_for(10ms);
    }
    keybd_event(key, 0, 0, 0);
    sleep_for(10ms);
    keybd_event(key, 0, KEYEVENTF_KEYUP, 0);
    if (key != VK_F5) {
        sleep_for(10ms);
        keybd_event(VK_CONTROL, 0, KEYEVENTF_KEYUP, 0);
    }
}

int normalized(int field)
{
    auto& text = numbers[field].text;
    int raw = std::wcstol(text.c_str(), nullptr, 10);
    int value = std::clamp(raw, 0, 108000);
    if (field != Staff || raw != value) text = std::to_wstring(value);
    return value;
}

const wchar_t* applyHealth()
{
    int current = std::wcstol(numbers[HP].text.c_str(), nullptr, 10);
    int limit = std::wcstol(numbers[MaxHP].text.c_str(), nullptr, 10);
    if (numbers[HP].text.empty()) return L"请先输入血量数值！";
    if (current > limit) return L"当前血量大于血上限，请重新输入！";
    if (renameMarker(Limit, current)) {
        sendKey(VK_F10);
        sleep_for(50ms);
    }
    if (renameMarker(Limit, limit)) sendKey(VK_F10);
    FlashWindow(mainWindow, TRUE);
    return nullptr;
}

void toggle(Action action)
{
    const bool on = !enabled[action];
    constexpr BYTE keys[] = {VK_F1, VK_F10, VK_F12, VK_F2};
    bool ok = true;
    if (action == Elements) {
        // 逐个尝试，部分成功不回滚，全部成功才通知 MOD。
        for (int i = Han; i <= Lei; ++i)
            if (!renameMarker(i, on ? normalized(i) : -1)) ok = false;
    } else if (action == Infinite) {
        ok = renameMarker(Life, on ? 1 : 0);
    } else {
        int index = action == Attack ? Base : Limit;
        ok = renameMarker(index, on ? normalized(index) : -1);
    }
    if (ok) {
        sendKey(keys[action]);
        enabled[action] = on;
        saveState(action);
    }
}
}

bool checkFiles()
{
    wchar_t exe[MAX_PATH];
    DWORD length = GetModuleFileName(nullptr, exe, MAX_PATH);
    if (!length || length >= MAX_PATH) return false;
    directory = path(exe).parent_path();
    if (directory.empty()) return false;
    ini = (directory / L"XiaoFenglingcf.ini").native();
    bool ok = true;
    for (int i = Base; i <= Gunshi; ++i)
        if (findMarker(i, firstRun).empty()) ok = false;
    return ok;
}

void restoreFiles()
{
    for (int i = Base; i <= Life; ++i) renameMarker(i, i == Life ? 0 : -1);
}

const wchar_t* execute(Action action, bool fromHotkey)
{
    const wchar_t* warning = nullptr;
    switch (action) {
    case Speed:
        sendKey(VK_F5);
        FlashWindow(mainWindow, TRUE);
        break;
    case Focus:
        if (renameMarker(Gunshi, normalized(Staff))) {
            sendKey(VK_F11);
            FlashWindow(mainWindow, TRUE);
        }
        // 即使棍势改名失败，热键路径仍设置血量。
        if (fromHotkey) warning = applyHealth();
        break;
    case Health:
        warning = applyHealth();
        break;
    default:
        toggle(action);
        break;
    }
    if (fromHotkey) FlashWindow(mainWindow, TRUE);
    return warning;
}
