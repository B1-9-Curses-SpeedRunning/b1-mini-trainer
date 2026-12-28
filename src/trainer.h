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
extern bool firstRun;
extern bool enabled[ActionCount];

struct Feedback {
    std::wstring message;
    const wchar_t* title = L"提示";
    enum { Notice, Confirm, Changed } result = Notice;
};

bool checkFiles();
void restoreFiles();
const wchar_t* execute(Action action, bool fromHotkey);
void loadNumbers();
void loadProfile();
void selectProfile(const std::wstring& name);
std::vector<std::wstring> profileNames();
Feedback editProfile(bool remove, bool confirmed);
Feedback editCustom(Field field, bool remove, bool confirmed);
void saveState(Action action);
void saveText(Field field);
void saveAll();

void initHotkeys();
void registerInitialHotkeys();
void unregisterHotkeys();
void saveHotkeys();
void activateHotkeys();
std::wstring hotkeyName(Action action);
bool hotkeyRegistered(Action action);
bool resetHotkey(Action action);
bool beginCapture();
void endCapture();
void captureKey(unsigned key, bool released = false);
std::wstring captureUpdate();
Feedback confirmKey(Action action);
extern const wchar_t* usageText;
extern const wchar_t* aboutText;
std::wstring artwork();
std::vector<std::wstring> choices(Field field);
void changeInput(Field field, const std::wstring& value, bool selected);
