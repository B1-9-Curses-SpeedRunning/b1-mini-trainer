#include "trainer.h"

HWND mainWindow;

namespace {
bool filling;

HWND combo(int field) { return GetDlgItem(mainWindow, editors[field]); }

std::wstring text(int field)
{
    wchar_t value[256];
    GetWindowText(combo(field), value, 256);
    return value;
}

void readInputs()
{
    for (int i = Atk; i <= HP; ++i) numbers[i].text = text(i);
    profile = text(Profile);
}

void fillNumbers()
{
    filling = true;
    for (int i = Atk; i <= HP; ++i)
        if (text(i) != numbers[i].text) SetWindowText(combo(i), numbers[i].text.c_str());
    filling = false;
}

void fillChoices(int field)
{
    filling = true;
    HWND box = combo(field);
    SendMessage(box, CB_RESETCONTENT, 0, 0);
    auto add = [box](const std::wstring& name) {
        SendMessage(box, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(name.c_str()));
    };
    if (field == Profile) {
        for (const auto& name : profileNames()) add(name);
        auto index = SendMessage(box, CB_FINDSTRINGEXACT, -1, reinterpret_cast<LPARAM>(profile.c_str()));
        if (index != CB_ERR) SendMessage(box, CB_SETCURSEL, index, 0);
        else SetWindowText(box, profile.c_str());
    } else {
        auto& n = numbers[field];
        for (auto value : n.presets) add(std::to_wstring(value));
        for (const auto& value : n.custom) add(value);
        SetWindowText(box, n.text.c_str());
    }
    filling = false;
}

void selectItem(int field)
{
    HWND box = combo(field);
    auto index = SendMessage(box, CB_GETCURSEL, 0, 0);
    if (index == CB_ERR) return;
    auto length = SendMessage(box, CB_GETLBTEXTLEN, index, 0);
    if (length == CB_ERR || length >= 256) return;
    wchar_t selected[256];
    SendMessage(box, CB_GETLBTEXT, index, reinterpret_cast<LPARAM>(selected));
    readInputs();
    if (field == Profile) {
        selectProfile(selected);
        fillNumbers();
    } else if (field == Staff) {
        numbers[Staff].text = selected;
        saveText(Staff);
    }
}

void perform(Action action, bool hotkey)
{
    readInputs();
    execute(action, hotkey);
    fillNumbers();
}
}

bool initialize(HWND main)
{
    mainWindow = main;
    loadNumbers();
    initHotkeys();
    if (!checkFiles()) {
        MessageBox(main, L"无法找到或创建必要的文件！\n程序将退出。", L"错误", MB_ICONERROR);
        return false;
    }
    loadProfile();
    for (int i = Atk; i <= Profile; ++i) fillChoices(i);
    registerInitialHotkeys();
    return true;
}

void shutdownClient()
{
    readInputs();
    saveAll();
    restoreFiles();
    unregisterHotkeys();
}

void handleHotkey(Action action)
{
    if (!recording) perform(action, true);
}

bool handleCommand(int id, int notification)
{
    if (filling || recording) return false;
    if (notification == CBN_SELCHANGE && (id == editors[Profile] || id == editors[Staff])) {
        selectItem(id == editors[Profile] ? Profile : Staff);
        return true;
    }
    if (notification == CBN_EDITCHANGE && id == editors[Profile] && text(Profile) == L"默认") {
        readInputs();
        selectProfile(L"默认");
        SendMessage(combo(Profile), CB_SETCURSEL, 0, 0);
        fillNumbers();
        return true;
    }
    if (notification != BN_CLICKED) return false;
    for (int i = 0; i < ActionCount; ++i) {
        if (id == commands[i]) {
            perform(static_cast<Action>(i), false);
            return true;
        }
        if (id == settings[i] || id == resets[i]) {
            editHotkey(static_cast<Action>(i), id == resets[i]);
            return true;
        }
    }
    for (int i = Atk; i <= HP; ++i) {
        if (id != adds[i] && id != removes[i]) continue;
        readInputs();
        if (editCustom(static_cast<Field>(i), id == removes[i])) fillChoices(i);
        return true;
    }
    if (id == IDC_BTN_SAVE_VALUES || id == IDC_BTN_DELETE_VALUES) {
        readInputs();
        if (editProfile(id == IDC_BTN_DELETE_VALUES)) {
            fillChoices(Profile);
            fillNumbers();
        }
        return true;
    }
    if (id == ID_HELP_USAGE || id == ID_HELP_ABOUT) {
        showHelp(id == ID_HELP_ABOUT);
        return true;
    }
    return false;
}
