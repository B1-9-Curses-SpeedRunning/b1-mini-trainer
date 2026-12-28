#pragma once
#include "client.h"
#include <bitset>
#include <windows.h>

class ConfigStore;

class HotkeyManager {
public:
    static constexpr int firstHotkey = 1001;
    explicit HotkeyManager(const ConfigStore& config) : config(config) {}
    HotkeyManager(const HotkeyManager&) = delete;
    HotkeyManager& operator=(const HotkeyManager&) = delete;
    ~HotkeyManager();

    void load();
    void save() const;
    void attach(HWND window);
    void detach();
    bool registerAll();
    std::wstring name(Action action) const;
    bool registered(Action action) const { return keys[action].registered; }
    bool reset(Action action);
    bool beginCapture(bool retry);
    void endCapture();
    void captureKey(unsigned key, bool released = false);
    std::wstring captureUpdate();
    Feedback confirmKey(Action action);

private:
    const ConfigStore& config;
    HWND window = nullptr;
    HHOOK hook = nullptr;
    Action restoreOnRetry = ActionCount;
    UINT mods = 0, vk = 0;
    std::bitset<256> pressed;
    bool changed = false;
    // WH_KEYBOARD_LL 回调没有上下文参数，在安装钩子的线程上分发。
    static thread_local HotkeyManager* recorder;
    static LRESULT CALLBACK keyboardHook(int code, WPARAM wp, LPARAM lp);
    void unregisterHotkeys();
    void clearPending();

    static constexpr UINT defaultMods = MOD_CONTROL | MOD_SHIFT;
    struct Hotkey {
        const wchar_t* section;
        const wchar_t* title;
        UINT defaultKey;
        UINT key = 0;
        UINT mods = defaultMods;
        bool registered = false;
    };
    Hotkey keys[ActionCount] = {
        {L"AtkBaseHotkey", L"攻击力", VK_F8}, {L"MaxHPHotkey", L"最大生命值", VK_F10},
        {L"SzGroupHotkey", L"四属性", VK_F12}, {L"InfHPHotkey", L"无限生命值", VK_F9},
        {L"GunshiHotkey", L"棍式", VK_F11}, {L"NewFeatureHotkey", L"加速", VK_F7},
        {L"XueliangHotkey", L"血量", '9'}
    };
};
