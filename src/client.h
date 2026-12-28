#pragma once
#include <string>

// 与旧版 WM_HOTKEY 的 1001..1007 顺序一致。
enum Action { Attack, MaxHealth, Elements, Infinite, Focus, Speed, Health, ActionCount };
// 前七项也是 SavedValues 的顺序，血量独立保存。
enum Field { Atk, MaxHP, Cold, Fire, Poison, Thunder, Staff, HP, Profile };

struct Feedback {
    std::wstring message;
    const wchar_t* title = L"提示";
    enum { Notice, Confirm, Changed } result = Notice;
};
