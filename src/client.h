#pragma once
#include <windows.h>
#include "resource.h"

// 与旧版 WM_HOTKEY 的 1001..1007 顺序一致。
enum Action { Attack, MaxHealth, Elements, Infinite, Focus, Speed, Health, ActionCount };
// 前七项也是 SavedValues 的顺序，血量独立保存。
enum Field { Atk, MaxHP, Cold, Fire, Poison, Thunder, Staff, HP, Profile };
constexpr int firstHotkey = 1001;
int runUi();
bool initialize(HWND main);
void shutdownClient();
void activateHotkeys();
bool hotkeyName(Action action, wchar_t (&buffer)[256]);
bool isOn(Action action);
