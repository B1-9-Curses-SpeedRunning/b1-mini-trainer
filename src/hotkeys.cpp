#include "trainer.h"
#include "win32.h"
#include <map>
#include <thread>

using namespace std::chrono_literals;

namespace {
constexpr UINT defaultMods = MOD_CONTROL | MOD_SHIFT;
struct Hotkey {
    const wchar_t* section;
    const wchar_t* title;
    UINT defaultKey;
    UINT key = 0;
    UINT mods = defaultMods;
    bool registered = false;
};
Hotkey keys[] = {
    {L"AtkBaseHotkey", L"攻击力", VK_F8}, {L"MaxHPHotkey", L"最大生命值", VK_F10},
    {L"SzGroupHotkey", L"四属性", VK_F12}, {L"InfHPHotkey", L"无限生命值", VK_F9},
    {L"GunshiHotkey", L"棍式", VK_F11}, {L"NewFeatureHotkey", L"加速", VK_F7},
    {L"XueliangHotkey", L"血量", '9'}
};
constexpr Action order[] = {Attack, Health, MaxHealth, Elements, Infinite, Focus, Speed};
std::map<UINT, std::wstring> g_keyNameMap;

void InitKeyNameMap()
{
    for (int i = 0; i < 12; ++i)
        g_keyNameMap[VK_F1 + i] = L"F" + std::to_wstring(i + 1);

    // 数字键
    for (int i = 0; i <= 9; i++)
    {
        g_keyNameMap['0' + i] = std::to_wstring(i);
        g_keyNameMap[VK_NUMPAD0 + i] = L"小键盘" + std::to_wstring(i);
    }

    // 字母键
    for (int i = 0; i < 26; i++)
    {
        g_keyNameMap['A' + i] = std::wstring(1, L'A' + i);
    }

    // 符号键
    g_keyNameMap[VK_OEM_3] = L"`";
    g_keyNameMap[VK_OEM_MINUS] = L"-";
    g_keyNameMap[VK_OEM_PLUS] = L"=";
    g_keyNameMap[VK_OEM_4] = L"[";
    g_keyNameMap[VK_OEM_6] = L"]";
    g_keyNameMap[VK_OEM_5] = L"\\";
    g_keyNameMap[VK_OEM_1] = L";";
    g_keyNameMap[VK_OEM_7] = L"'";
    g_keyNameMap[VK_OEM_COMMA] = L",";
    g_keyNameMap[VK_OEM_PERIOD] = L".";
    g_keyNameMap[VK_OEM_2] = L"/";

    // 小键盘其他键
    g_keyNameMap[VK_DECIMAL] = L"小键盘.";
    g_keyNameMap[VK_ADD] = L"小键盘+";
    g_keyNameMap[VK_SUBTRACT] = L"小键盘-";
    g_keyNameMap[VK_MULTIPLY] = L"小键盘*";
    g_keyNameMap[VK_DIVIDE] = L"小键盘/";

    // 其他常用键
    g_keyNameMap[VK_SPACE] = L"空格";
    g_keyNameMap[VK_RETURN] = L"回车";
    g_keyNameMap[VK_BACK] = L"退格";
    g_keyNameMap[VK_TAB] = L"Tab";
    g_keyNameMap[VK_ESCAPE] = L"Esc";
    g_keyNameMap[VK_CAPITAL] = L"Caps Lock";
    g_keyNameMap[VK_LSHIFT] = L"左Shift";
    g_keyNameMap[VK_RSHIFT] = L"右Shift";
    g_keyNameMap[VK_LCONTROL] = L"左Ctrl";
    g_keyNameMap[VK_RCONTROL] = L"右Ctrl";
    g_keyNameMap[VK_LMENU] = L"左Alt";
    g_keyNameMap[VK_RMENU] = L"右Alt";
    g_keyNameMap[VK_LWIN] = L"左Win";
    g_keyNameMap[VK_RWIN] = L"右Win";

    // 方向键
    g_keyNameMap[VK_UP] = L"上箭头";
    g_keyNameMap[VK_DOWN] = L"下箭头";
    g_keyNameMap[VK_LEFT] = L"左箭头";
    g_keyNameMap[VK_RIGHT] = L"右箭头";

    // 编辑键
    g_keyNameMap[VK_INSERT] = L"Insert";
    g_keyNameMap[VK_DELETE] = L"Delete";
    g_keyNameMap[VK_HOME] = L"Home";
    g_keyNameMap[VK_END] = L"End";
    g_keyNameMap[VK_PRIOR] = L"Page Up";
    g_keyNameMap[VK_NEXT] = L"Page Down";
}

std::wstring keyName(UINT vk)
{
    auto it = g_keyNameMap.find(vk);
    if (it != g_keyNameMap.end()) return it->second;
    if (vk >= 'a' && vk <= 'z') return std::wstring(1, L'A' + (vk - 'a'));

    UINT scan = MapVirtualKey(vk, MAPVK_VK_TO_VSC);
    if (vk == VK_NUMLOCK) scan |= 0x100;
    wchar_t buffer[256];
    if (GetKeyNameText(scan << 16, buffer, 256) > 0) return buffer;
    return L"键" + std::to_wstring(vk);
}

std::wstring display(UINT mods, UINT vk)
{
    std::wstring name;
    if (mods & MOD_CONTROL) name += L"Ctrl+";
    if (mods & MOD_SHIFT) name += L"Shift+";
    if (mods & MOD_ALT) name += L"Alt+";
    if (vk) name += keyName(vk);
    else if (!name.empty()) name.pop_back();
    return name;
}

UINT mods, vk;
bool changed;
HHOOK hook;

// A registered shortcut may never generate WM_KEYDOWN. Only sample while our recorder is active.
LRESULT CALLBACK keyboardHook(int code, WPARAM wp, LPARAM lp)
{
    if (code == HC_ACTION && (wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN)
        && GetForegroundWindow() == mainWindow)
        captureKey(reinterpret_cast<KBDLLHOOKSTRUCT*>(lp)->vkCode);
    return CallNextHookEx(nullptr, code, wp, lp);
}

bool registerAll()
{
    unregisterHotkeys();
    bool ok = true;
    for (auto i : order) {
        auto& k = keys[i];
        k.registered = RegisterHotKey(mainWindow, firstHotkey + i, k.mods, k.key);
        if (!k.registered) ok = false;
    }
    return ok;
}

void clearPending()
{
    MSG msg;
    while (PeekMessage(&msg, mainWindow, WM_HOTKEY, WM_HOTKEY, PM_REMOVE)) {}
}

}

bool beginCapture()
{
    unregisterHotkeys();
    clearPending();
    mods = vk = 0;
    changed = false;
    hook = SetWindowsHookEx(WH_KEYBOARD_LL, keyboardHook, GetModuleHandle(nullptr), 0);
    return hook != nullptr;
}

void endCapture()
{
    if (hook) UnhookWindowsHookEx(hook);
    hook = nullptr;
}

void captureKey(unsigned key, bool released)
{
    if (!key || key > 0xff || key == VK_RETURN || key == VK_ESCAPE || key == VK_PROCESSKEY) return;
    // 其他程序注册的热键可能只向前台窗口交付松键。不得覆盖已经录入的末键。
    if (released && (vk || key == VK_CONTROL || key == VK_SHIFT || key == VK_MENU)) return;
    changed = true;
    if (key == VK_CONTROL || key == VK_LCONTROL || key == VK_RCONTROL) mods |= MOD_CONTROL;
    else if (key == VK_SHIFT || key == VK_LSHIFT || key == VK_RSHIFT) mods |= MOD_SHIFT;
    else if (key == VK_MENU || key == VK_LMENU || key == VK_RMENU) mods |= MOD_ALT;
    else vk = key;
}

std::wstring captureUpdate()
{
    if (!changed) return {};
    changed = false;
    return display(mods, vk);
}

Feedback confirmKey(Action action)
{
    if (!vk) return {L"请先按下有效的快捷键组合！"};
    auto name = display(mods, vk);
    const wchar_t* conflict = nullptr;
    if ((!mods && vk == VK_F5) || (mods == MOD_CONTROL &&
        (vk == VK_F1 || vk == VK_F2 || vk == VK_F10 || vk == VK_F11 || vk == VK_F12)))
        conflict = L"数显 MOD 的默认";
    for (auto i : order)
        if (!conflict && i != action && keys[i].mods == mods && keys[i].key == vk)
            conflict = keys[i].title;
    if (conflict)
        return {L"快捷键 " + name + L" 与" + conflict + L"快捷键冲突！\n\n请重新选择其他快捷键组合。", L"快捷键冲突"};

    auto& k = keys[action];
    if (k.key != vk || k.mods != mods) {
        UINT id = firstHotkey + action;
        clearPending();
        DWORD error = 0;
        for (int i = 0; i < 3; ++i) {
            std::this_thread::sleep_for(50ms);
            if (RegisterHotKey(mainWindow, id, mods, vk)) {
                k.key = vk;
                k.mods = mods;
                k.registered = true;
                break;
            }
            error = GetLastError();
        }
        if (!k.registered) {
            std::this_thread::sleep_for(50ms);
            auto message = error == ERROR_HOTKEY_ALREADY_REGISTERED ?
                L"快捷键 " + name + L" 已被其他程序占用！\n\n请选择其他按键组合。" :
                L"注册全局快捷键失败！错误代码 " + std::to_wstring(error) + L"\n\n请尝试其他按键组合。";
            k.registered = RegisterHotKey(mainWindow, id, k.mods, k.key);
            return {message, L"快捷键冲突"};
        }
    }
    saveHotkeys();
    return {std::wstring(k.title) + L"快捷键已成功设置为: " + name, L"设置成功", Feedback::Changed};
}

std::wstring hotkeyName(Action action)
{
    auto& k = keys[action];
    return display(k.mods, k.key);
}

bool hotkeyRegistered(Action action)
{
    return keys[action].registered;
}

void unregisterHotkeys()
{
    for (auto i : order) {
        if (!keys[i].registered) continue;
        for (int retry = 0; retry < 3; ++retry) UnregisterHotKey(mainWindow, firstHotkey + i);
        keys[i].registered = false;
    }
}

void saveHotkeys()
{
    for (auto i : order) {
        auto& k = keys[i];
        WritePrivateProfileString(k.section, L"Key", std::to_wstring(int(k.key)).c_str(), ini.c_str());
        WritePrivateProfileString(k.section, L"Modifiers", std::to_wstring(int(k.mods)).c_str(), ini.c_str());
    }
}

void initHotkeys()
{
    InitKeyNameMap();
    for (auto& k : keys) {
        UINT vk = GetPrivateProfileInt(k.section, L"Key", k.defaultKey, ini.c_str());
        k.key = vk && vk <= 0xff ? vk : k.defaultKey;
        k.mods = GetPrivateProfileInt(k.section, L"Modifiers", defaultMods, ini.c_str());
    }
}

void activateHotkeys()
{
    registerAll();
}

void registerInitialHotkeys()
{
    if (registerAll()) return;
    for (auto i : order) {
        keys[i].key = keys[i].defaultKey;
        // 兼容旧版启动重试，血量只复位末键，修饰键沿用 INI。
        if (i != Health) keys[i].mods = defaultMods;
    }
    registerAll();
    saveHotkeys();
}

bool resetHotkey(Action action)
{
    auto& k = keys[action];
    UINT id = firstHotkey + action;
    if (k.registered) UnregisterHotKey(mainWindow, id);
    k.key = k.defaultKey;
    k.mods = defaultMods;
    k.registered = RegisterHotKey(mainWindow, id, k.mods, k.key);
    if (k.registered) saveHotkeys();
    return k.registered;
}
