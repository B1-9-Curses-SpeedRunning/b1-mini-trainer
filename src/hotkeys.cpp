#include "hotkeys.h"
#include "config.h"
#include <thread>

using namespace std::chrono_literals;

namespace {
constexpr Action order[] = {Attack, Health, MaxHealth, Elements, Infinite, Focus, Speed};

std::wstring keyName(UINT vk)
{
    if (vk >= VK_F1 && vk <= VK_F12) return L"F" + std::to_wstring(vk - VK_F1 + 1);
    if (vk >= VK_NUMPAD0 && vk <= VK_NUMPAD9) return L"小键盘" + std::to_wstring(vk - VK_NUMPAD0);
    if ((vk >= '0' && vk <= '9') || (vk >= 'A' && vk <= 'Z')) return std::wstring(1, wchar_t(vk));
    static constexpr struct { UINT code; const wchar_t* label; } names[] = {
        {VK_OEM_3, L"`"}, {VK_OEM_MINUS, L"-"}, {VK_OEM_PLUS, L"="},
        {VK_OEM_4, L"["}, {VK_OEM_6, L"]"}, {VK_OEM_5, L"\\"},
        {VK_OEM_1, L";"}, {VK_OEM_7, L"'"}, {VK_OEM_COMMA, L","},
        {VK_OEM_PERIOD, L"."}, {VK_OEM_2, L"/"}, {VK_DECIMAL, L"小键盘."},
        {VK_ADD, L"小键盘+"}, {VK_SUBTRACT, L"小键盘-"}, {VK_MULTIPLY, L"小键盘*"},
        {VK_DIVIDE, L"小键盘/"}, {VK_SPACE, L"空格"}, {VK_RETURN, L"回车"},
        {VK_BACK, L"退格"}, {VK_TAB, L"Tab"}, {VK_ESCAPE, L"Esc"},
        {VK_CAPITAL, L"Caps Lock"}, {VK_LSHIFT, L"左Shift"}, {VK_RSHIFT, L"右Shift"},
        {VK_LCONTROL, L"左Ctrl"}, {VK_RCONTROL, L"右Ctrl"}, {VK_LMENU, L"左Alt"},
        {VK_RMENU, L"右Alt"}, {VK_LWIN, L"左Win"}, {VK_RWIN, L"右Win"},
        {VK_UP, L"上箭头"}, {VK_DOWN, L"下箭头"}, {VK_LEFT, L"左箭头"},
        {VK_RIGHT, L"右箭头"}, {VK_INSERT, L"Insert"}, {VK_DELETE, L"Delete"},
        {VK_HOME, L"Home"}, {VK_END, L"End"}, {VK_PRIOR, L"Page Up"},
        {VK_NEXT, L"Page Down"},
    };
    for (auto entry : names) if (entry.code == vk) return entry.label;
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
}

thread_local HotkeyManager* HotkeyManager::recorder = nullptr;

HotkeyManager::~HotkeyManager()
{
    detach();
}

void HotkeyManager::detach()
{
    endCapture();
    unregisterHotkeys();
    window = nullptr;
}

// A registered shortcut may never generate WM_KEYDOWN. Only sample while our recorder is active.
LRESULT CALLBACK HotkeyManager::keyboardHook(int code, WPARAM wp, LPARAM lp)
{
    if (code == HC_ACTION && (wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN)
        && recorder && GetForegroundWindow() == recorder->window)
        recorder->captureKey(reinterpret_cast<KBDLLHOOKSTRUCT*>(lp)->vkCode);
    return CallNextHookEx(nullptr, code, wp, lp);
}

bool HotkeyManager::registerAll()
{
    unregisterHotkeys();
    bool ok = true;
    for (auto i : order) {
        auto& k = keys[i];
        k.registered = RegisterHotKey(window, firstHotkey + i, k.mods, k.key);
        if (!k.registered) ok = false;
    }
    return ok;
}

void HotkeyManager::clearPending()
{
    MSG msg;
    while (PeekMessage(&msg, window, WM_HOTKEY, WM_HOTKEY, PM_REMOVE)) {}
}

bool HotkeyManager::beginCapture(bool retry)
{
    if (!retry) unregisterHotkeys();
    // 原版在系统冲突提示关闭后才恢复这一项，继续录入时仍屏蔽业务。
    if (restoreOnRetry != ActionCount) {
        auto& k = keys[restoreOnRetry];
        k.registered = RegisterHotKey(window, firstHotkey + restoreOnRetry, k.mods, k.key);
        restoreOnRetry = ActionCount;
    }
    clearPending();
    mods = vk = 0;
    pressed.reset();
    changed = false;
    hook = SetWindowsHookEx(WH_KEYBOARD_LL, keyboardHook, GetModuleHandle(nullptr), 0);
    if (hook) recorder = this;
    else registerAll();
    return hook != nullptr;
}

void HotkeyManager::endCapture()
{
    if (!hook) return;
    recorder = nullptr;
    UnhookWindowsHookEx(hook);
    hook = nullptr;
    clearPending();
}

void HotkeyManager::captureKey(unsigned key, bool released)
{
    if (!key || key > 0xff || key == VK_RETURN || key == VK_ESCAPE || key == VK_PROCESSKEY) return;
    // 系统热键可能只送达松键。只补记未收到按下的键，避免交错松键覆盖末键。
    bool wasPressed = pressed[key];
    pressed[key] = !released;
    if (released && (wasPressed || key == VK_CONTROL || key == VK_SHIFT || key == VK_MENU)) return;
    changed = true;
    if (key == VK_CONTROL || key == VK_LCONTROL || key == VK_RCONTROL) mods |= MOD_CONTROL;
    else if (key == VK_SHIFT || key == VK_LSHIFT || key == VK_RSHIFT) mods |= MOD_SHIFT;
    else if (key == VK_MENU || key == VK_LMENU || key == VK_RMENU) mods |= MOD_ALT;
    else vk = key;
}

std::wstring HotkeyManager::captureUpdate()
{
    if (!changed) return {};
    changed = false;
    return display(mods, vk);
}

Feedback HotkeyManager::confirmKey(Action action)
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
        unregisterHotkeys();
        clearPending();
        DWORD error = 0;
        for (int i = 0; i < 3; ++i) {
            std::this_thread::sleep_for(50ms);
            if (RegisterHotKey(window, id, mods, vk)) {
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
            restoreOnRetry = action;
            return {message, L"快捷键冲突"};
        }
    }
    save();
    return {std::wstring(k.title) + L"快捷键已成功设置为: " + name, L"设置成功", Feedback::Changed};
}

std::wstring HotkeyManager::name(Action action) const
{
    auto& k = keys[action];
    return display(k.mods, k.key);
}

void HotkeyManager::unregisterHotkeys()
{
    for (auto i : order) {
        if (!keys[i].registered) continue;
        // 与原版 UnregisterAllHotkeys 一样，按 ID 连续注销三次。
        for (int retry = 0; retry < 3; ++retry) UnregisterHotKey(window, firstHotkey + i);
        keys[i].registered = false;
    }
}

void HotkeyManager::save() const
{
    for (auto i : order) {
        auto& k = keys[i];
        config.writeInt(k.section, L"Key", k.key);
        config.writeInt(k.section, L"Modifiers", k.mods);
    }
}

void HotkeyManager::load()
{
    for (auto& k : keys) {
        UINT vk = config.readInt(k.section, L"Key", k.defaultKey);
        k.key = vk && vk <= 0xff ? vk : k.defaultKey;
        k.mods = config.readInt(k.section, L"Modifiers", defaultMods);
    }
}

void HotkeyManager::attach(HWND handle)
{
    window = handle;
    if (registerAll()) return;
    for (auto i : order) {
        keys[i].key = keys[i].defaultKey;
        // 兼容旧版启动重试，血量只复位末键，修饰键沿用 INI。
        if (i != Health) keys[i].mods = defaultMods;
    }
    registerAll();
    save();
}

bool HotkeyManager::reset(Action action)
{
    auto& k = keys[action];
    UINT id = firstHotkey + action;
    if (k.registered) UnregisterHotKey(window, id);
    k.key = k.defaultKey;
    k.mods = defaultMods;
    k.registered = RegisterHotKey(window, id, k.mods, k.key);
    if (k.registered) save();
    return k.registered;
}
