#pragma once
#include "client.h"
#include <string>
#include <vector>

struct Number {
    const wchar_t* section;
    const wchar_t* initial;
    const wchar_t* lastKey;
    std::vector<int> presets;
    std::wstring text;
    std::vector<std::wstring> custom;
};

extern Number numbers[Profile];
extern std::wstring profile;
extern std::wstring ini;
extern HWND mainWindow;
extern bool recording;
extern bool firstRun;
extern bool enabled[ActionCount];

bool checkFiles();
void restoreFiles();
void execute(Action action, bool fromHotkey);
void loadNumbers();
void loadProfile();
void selectProfile(const std::wstring& name);
std::vector<std::wstring> profileNames();
bool editProfile(bool remove);
bool editCustom(Field field, bool remove);
void saveState(Action action);
void saveText(Field field);
void saveAll();

void initHotkeys();
void registerInitialHotkeys();
void unregisterHotkeys();
void saveHotkeys();
void editHotkey(Action action, bool reset);
extern const wchar_t* usageText;
extern const wchar_t* aboutText;
std::wstring artwork();
std::vector<std::wstring> choices(Field field);
void changeInput(Field field, const std::wstring& value, bool selected);
