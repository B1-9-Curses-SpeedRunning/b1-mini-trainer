#include "trainer.h"
#include <map>

bool recording = false;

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
    // 功能键
    g_keyNameMap[VK_F1] = L"F1";
    g_keyNameMap[VK_F2] = L"F2";
    g_keyNameMap[VK_F3] = L"F3";
    g_keyNameMap[VK_F4] = L"F4";
    g_keyNameMap[VK_F5] = L"F5";
    g_keyNameMap[VK_F6] = L"F6";
    g_keyNameMap[VK_F7] = L"F7";
    g_keyNameMap[VK_F8] = L"F8";
    g_keyNameMap[VK_F9] = L"F9";
    g_keyNameMap[VK_F10] = L"F10";
    g_keyNameMap[VK_F11] = L"F11";
    g_keyNameMap[VK_F12] = L"F12";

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

// 获取按键名称
const wchar_t* GetKeyName(UINT vkCode)
{
    auto it = g_keyNameMap.find(vkCode);
    if (it != g_keyNameMap.end())
    {
        return it->second.c_str();
    }

    static wchar_t buffer[256] = { 0 };
    if (vkCode >= 'a' && vkCode <= 'z')
    {
        buffer[0] = L'A' + (vkCode - 'a');
        buffer[1] = L'\0';
        return buffer;
    }

    UINT scanCode = MapVirtualKey(vkCode, MAPVK_VK_TO_VSC);
    switch (vkCode)
    {
    case VK_INSERT:
    case VK_DELETE:
    case VK_HOME:
    case VK_END:
    case VK_PRIOR:
    case VK_NEXT:
    case VK_LEFT:
    case VK_UP:
    case VK_RIGHT:
    case VK_DOWN:
    case VK_NUMLOCK:
    case VK_DIVIDE:
    case VK_RETURN:
        scanCode |= 0x100;
        break;
    }

    int result = GetKeyNameText(scanCode << 16, buffer, 256);
    if (result > 0)
    {
        return buffer;
    }

    wsprintf(buffer, L"键%d", vkCode);
    return buffer;
}

// 获取快捷键显示名称
void GetHotkeyDisplayName(UINT modifiers, UINT vkHotkey, wchar_t* buffer, int bufferSize)
{
    if (!buffer || bufferSize <= 0) return;
    buffer[0] = L'\0';

    if (modifiers & MOD_CONTROL)
        wcscat_s(buffer, bufferSize, L"Ctrl+");
    if (modifiers & MOD_SHIFT)
        wcscat_s(buffer, bufferSize, L"Shift+");
    if (modifiers & MOD_ALT)
        wcscat_s(buffer, bufferSize, L"Alt+");

    const wchar_t* keyName = GetKeyName(vkHotkey);
    if (keyName)
    {
        wcscat_s(buffer, bufferSize, keyName);
    }
    else
    {
        wchar_t temp[32];
        wsprintf(temp, L"键%d", vkHotkey);
        wcscat_s(buffer, bufferSize, temp);
    }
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

constexpr UINT inputMessage = WM_USER + 100;
constexpr auto prompt = L"请按下新的快捷键组合...\n按回车确认，按 Esc 取消";
HWND captureWindow;
HHOOK hook;

LRESULT CALLBACK keyboardHook(int code, WPARAM wp, LPARAM lp)
{
    if (code == HC_ACTION && captureWindow)
        PostMessage(captureWindow, inputMessage, wp, reinterpret_cast<KBDLLHOOKSTRUCT*>(lp)->vkCode);
    return CallNextHookEx(nullptr, code, wp, lp);
}

void stopCapture()
{
    KillTimer(captureWindow, 1);
    if (hook) UnhookWindowsHookEx(hook);
    hook = nullptr;
}

void startCapture(HWND dlg)
{
    captureWindow = dlg;
    SetDlgItemText(dlg, IDC_KEY_DISPLAY, prompt);
    hook = SetWindowsHookEx(WH_KEYBOARD_LL, keyboardHook, GetModuleHandle(nullptr), 0);
    if (!hook) {
        MessageBox(dlg, L"无法开始快捷键录入。", L"错误", MB_ICONERROR);
        EndDialog(dlg, 0);
        return;
    }
    SetForegroundWindow(dlg);
    SetFocus(dlg);
    SetTimer(dlg, 1, 100, nullptr);
}

bool confirmKey(HWND dlg, Action action, UINT mods, UINT vk)
{
    wchar_t name[256];
    GetHotkeyDisplayName(mods, vk, name, 256);
    const wchar_t* conflict = nullptr;
    if ((!mods && vk == VK_F5) || (mods == MOD_CONTROL &&
        (vk == VK_F1 || vk == VK_F2 || vk == VK_F10 || vk == VK_F11 || vk == VK_F12)))
        conflict = L"数显 MOD 的默认";
    for (auto i : order)
        if (!conflict && i != action && keys[i].mods == mods && keys[i].key == vk)
            conflict = keys[i].title;
    if (conflict) {
        auto message = std::wstring(L"快捷键 ") + name + L" 与" + conflict + L"快捷键冲突！\n\n请重新选择其他快捷键组合。";
        MessageBox(dlg, message.c_str(), L"快捷键冲突", MB_OK | MB_ICONWARNING | MB_TOPMOST);
        return false;
    }

    stopCapture();
    auto& k = keys[action];
    if (k.key == vk && k.mods == mods) return true;
    UINT id = firstHotkey + action;
    if (k.registered) {
        for (int i = 0; i < 3; ++i) UnregisterHotKey(mainWindow, id);
        k.registered = false;
    }
    clearPending();
    Sleep(50);
    DWORD error = 0;
    for (int i = 0; i < 3; ++i) {
        if (RegisterHotKey(mainWindow, id, mods, vk)) {
            k.key = vk;
            k.mods = mods;
            k.registered = true;
            registerAll();
            saveHotkeys();
            return true;
        }
        error = GetLastError();
        Sleep(50);
    }
    auto message = error == ERROR_HOTKEY_ALREADY_REGISTERED ?
        std::wstring(L"快捷键 ") + name + L" 已被其他程序占用！\n\n请选择其他按键组合。" :
        L"注册全局快捷键失败！错误代码 " + std::to_wstring(error) + L"\n\n请尝试其他按键组合。";
    MessageBox(dlg, message.c_str(), L"快捷键冲突", MB_ICONWARNING | MB_TOPMOST);
    UnregisterHotKey(mainWindow, id);
    k.registered = RegisterHotKey(mainWindow, id, k.mods, k.key);
    startCapture(dlg);
    return false;
}

INT_PTR CALLBACK HotkeyInputDlgProc(HWND dlg, UINT message, WPARAM wp, LPARAM lp)
{
    static Action action;
    static UINT mods, key;
    switch (message) {
    case WM_CTLCOLORDLG:
    case WM_CTLCOLORSTATIC:
        SetTextColor(reinterpret_cast<HDC>(wp), RGB(80,57,181));
        SetBkColor(reinterpret_cast<HDC>(wp), RGB(255,255,255));
        return reinterpret_cast<INT_PTR>(GetStockObject(WHITE_BRUSH));
    case WM_INITDIALOG:
        action = static_cast<Action>(lp);
        key = mods = 0;
        unregisterHotkeys();
        clearPending();
        startCapture(dlg);
        return TRUE;
    case inputMessage: {
        if (wp != WM_KEYDOWN) return TRUE;
        UINT vk = static_cast<UINT>(lp);
        if (vk == VK_ESCAPE) {
            EndDialog(dlg, 0);
        } else if (vk == VK_RETURN) {
            if (!key) {
                MessageBox(dlg, L"请先按下有效的快捷键组合！", L"提示", MB_ICONINFORMATION);
            } else if (confirmKey(dlg, action, mods, key)) {
                EndDialog(dlg, 1);
            } else {
                key = mods = 0;
                SetDlgItemText(dlg, IDC_KEY_DISPLAY, prompt);
            }
        } else {
            if (vk == VK_CONTROL || vk == VK_LCONTROL || vk == VK_RCONTROL) mods |= MOD_CONTROL;
            else if (vk == VK_SHIFT || vk == VK_LSHIFT || vk == VK_RSHIFT) mods |= MOD_SHIFT;
            else if (vk == VK_MENU || vk == VK_LMENU || vk == VK_RMENU) mods |= MOD_ALT;
            else key = vk;
            std::wstring display = L"当前快捷键  ";
            if (mods & MOD_CONTROL) display += L"Ctrl+";
            if (mods & MOD_SHIFT) display += L"Shift+";
            if (mods & MOD_ALT) display += L"Alt+";
            if (key) display += GetKeyName(key);
            else display.pop_back();
            SetDlgItemText(dlg, IDC_KEY_DISPLAY, (display + L"\n按回车确认，按 Esc 取消").c_str());
        }
        return TRUE;
    }
    case WM_TIMER:
        if (IsWindowEnabled(dlg) && GetForegroundWindow() != dlg) {
            SetForegroundWindow(dlg);
            SetFocus(dlg);
        }
        return TRUE;
    case WM_CLOSE:
        EndDialog(dlg, 0);
        return TRUE;
    case WM_DESTROY:
        stopCapture();
        captureWindow = nullptr;
        return TRUE;
    }
    return FALSE;
}
}

bool hotkeyName(Action action, wchar_t (&buffer)[256])
{
    auto& k = keys[action];
    GetHotkeyDisplayName(k.mods, k.key, buffer, 256);
    return k.registered;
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
    if (!recording) registerAll();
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

void editHotkey(Action action, bool reset)
{
    auto& k = keys[action];
    if (reset) {
        UINT id = firstHotkey + action;
        if (k.registered) UnregisterHotKey(mainWindow, id);
        k.key = k.defaultKey;
        k.mods = defaultMods;
        k.registered = RegisterHotKey(mainWindow, id, k.mods, k.key);
        if (k.registered) saveHotkeys();
        else MessageBox(mainWindow, L"恢复默认快捷键失败，可能被其他程序占用。", L"错误", MB_ICONERROR);
        return;
    }
    recording = true;
    auto result = DialogBoxParam(GetModuleHandle(nullptr), MAKEINTRESOURCE(IDD_HOTKEY_INPUT_DIALOG),
                                 mainWindow, HotkeyInputDlgProc, action);
    recording = false;
    registerAll();
    SetFocus(mainWindow);
    if (result > 0) {
        saveHotkeys();
        wchar_t name[256];
        hotkeyName(action, name);
        auto message = std::wstring(k.title) + L"快捷键已成功设置为: " + name;
        MessageBox(mainWindow, message.c_str(), L"设置成功", MB_ICONINFORMATION);
    }
}
