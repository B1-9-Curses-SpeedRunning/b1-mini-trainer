#include "backend.h"
#include <windows.h>
#include <thread>

using namespace std::chrono_literals;
using std::this_thread::sleep_for;
using std::filesystem::path;

namespace {
enum Marker { Base, Limit, Han, Huo, Du, Lei, Life, Gunshi };
constexpr const wchar_t* prefix[] = {
    L"_atkBase_", L"_maxHP_", L"_szHan_", L"_szHuo_", L"_szDu_", L"_szLei_", L"_infHP_", L"_gunshi_"
};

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
}

// 旧版每次操作都重新找第一个同前缀文件，不能缓存上一次成功的名字。
path ModBackend::findMarker(int index, bool create) const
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
    bool found = false;
    do {
        if (!(data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            found = true;
            break;
        }
    } while (FindNextFile(search, &data));
    FindClose(search);
    return found ? directory / data.cFileName : path{};
}

bool ModBackend::renameMarker(int index, int value) const
{
    auto file = findMarker(index);
    auto target = directory / (prefix[index] + std::to_wstring(value));
    return !file.empty() && MoveFile(file.c_str(), target.c_str());
}

bool ModBackend::checkFiles(bool create) const
{
    bool ok = true;
    for (int i = Base; i <= Gunshi; ++i)
        if (findMarker(i, create).empty()) ok = false;
    return ok;
}

void ModBackend::restoreFiles() const
{
    for (int i = Base; i <= Life; ++i) renameMarker(i, i == Life ? 0 : -1);
}

bool ModBackend::toggle(Action action, bool on, const std::array<int, 4>& values) const
{
    constexpr BYTE keys[] = {VK_F1, VK_F10, VK_F12, VK_F2};
    if (action < Attack || action > Infinite) return false;
    bool ok = true;
    if (action == Elements) {
        // 逐个尝试，部分成功不回滚，全部成功才通知 MOD。
        for (int i = Han; i <= Lei; ++i)
            if (!renameMarker(i, on ? values[i - Han] : -1)) ok = false;
    } else if (action == Infinite) {
        ok = renameMarker(Life, on ? 1 : 0);
    } else {
        int index = action == Attack ? Base : Limit;
        ok = renameMarker(index, on ? values[0] : -1);
    }
    if (ok) sendKey(keys[action]);
    return ok;
}

bool ModBackend::setStaff(int value) const
{
    if (!renameMarker(Gunshi, value)) return false;
    sendKey(VK_F11);
    return true;
}

void ModBackend::setHealth(int current, int limit) const
{
    if (renameMarker(Limit, current)) {
        sendKey(VK_F10);
        sleep_for(50ms);
    }
    if (renameMarker(Limit, limit)) sendKey(VK_F10);
}

void ModBackend::speed() const
{
    sendKey(VK_F5);
}
