#pragma once
#include "config.h"
#include <functional>

class ModBackend;
class HotkeyManager;

class TrainerController {
public:
    TrainerController(const ConfigStore& config, const ModBackend& mod, HotkeyManager& hotkeys)
        : config(config), mod(mod), hotkeys(hotkeys) {}

    bool initialize();
    void shutdown();
    const std::wstring& text(Field field) const { return field == Profile ? profile : numbers[field].text; }
    bool isEnabled(Action action) const { return enabled[action]; }
    std::vector<std::wstring> choices(Field field) const;
    void changeInput(Field field, const std::wstring& value, bool selected);
    Feedback edit(Field field, bool remove, bool confirmed);
    const wchar_t* execute(Action action, bool fromHotkey, const std::function<void()>& flash);

private:
    const ConfigStore& config;
    const ModBackend& mod;
    HotkeyManager& hotkeys;
    bool initialized = false;
    bool enabled[ActionCount]{};
    std::wstring profile;
    Numbers numbers{{
        {L"AtkBase",  L"172", L"LastNumber",    {1,172,217,108000}},
        {L"MaxHP",    L"360", L"LastNumber",    {300,360,2000,108000}},
        {L"SzHan",    L"129", L"LastNumberHan", {0,114,117,129}},
        {L"SzHuo",    L"129", L"LastNumberHuo", {0,79,117,129}},
        {L"SzDu",     L"129", L"LastNumberDu",  {0,49,96,129}},
        {L"SzLei",    L"129", L"LastNumberLei", {27,36,81,129}},
        {L"Gunshi",   L"100", L"LastNumber",    {100,210,330,480,880}},
        {L"Xueliang", L"169", nullptr,         {169,300,360,666}}
    }};

    void selectProfile(const std::wstring& name);
    Feedback editProfile(bool remove, bool confirmed);
    int normalized(int field);
    const wchar_t* applyHealth(const std::function<void()>& flash);
};
