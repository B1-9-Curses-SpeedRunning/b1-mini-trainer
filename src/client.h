#pragma once
#include <windows.h>
#include "resource.h"

// 与旧版 WM_HOTKEY 的 1001..1007 顺序一致。
enum Action { Attack, MaxHealth, Elements, Infinite, Focus, Speed, Health, ActionCount };
// 前七项也是 SavedValues 的顺序，血量独立保存。
enum Field { Atk, MaxHP, Cold, Fire, Poison, Thunder, Staff, HP, Profile };
constexpr int firstHotkey = 1001;
constexpr int commands[] = {IDC_ATK_BASE_KG, IDC_MAXHP_KG, IDC_SZGROUP_KG, IDC_INFHP_KG,
                            IDC_GUNSHI_BTN, IDC_NEW_FEATURE_BTN, IDC_XUELIANG_BTN};
constexpr int settings[] = {IDC_ATK_BASE_KJJ, IDC_MAXHP_KJJ, IDC_SZGROUP_KJJ, IDC_INFHP_KJJ,
                            IDC_GUNSHI_KJJ, IDC_NEW_FEATURE_KJJ, IDC_XUELIANG_KJJ};
constexpr int resets[] = {IDC_BTN_RESET_ATKBASE, IDC_BTN_RESET_MAXHP, IDC_BTN_RESET_SZGROUP,
                          IDC_BTN_RESET_INFHP, IDC_BTN_RESET_GUNSHI, IDC_BTN_RESET_NEWFEATURE,
                          IDC_BTN_RESET_XUELIANG};
constexpr int adds[] = {IDC_ATK_BASE_SAVE, IDC_MAXHP_SAVE, IDC_SZHAN_SAVE, IDC_SZHUO_SAVE,
                        IDC_SZDU_SAVE, IDC_SZLEI_SAVE, IDC_GUNSHI_SAVE, IDC_XUELIANG_ADD};
constexpr int removes[] = {IDC_ATK_BASE_DELETE, IDC_MAXHP_DELETE, IDC_SZHAN_DELETE, IDC_SZHUO_DELETE,
                           IDC_SZDU_DELETE, IDC_SZLEI_DELETE, IDC_GUNSHI_DELETE, IDC_XUELIANG_DELETE};
constexpr int editors[] = {IDC_ATK_BASE_SZ, IDC_MAXHP_SZ, IDC_SZHAN_SZ, IDC_SZHUO_SZ, IDC_SZDU_SZ,
                           IDC_SZLEI_SZ, IDC_GUNSHI_SZ, IDC_XUELIANG_SZ, IDC_COMBO_SAVE_NAME};

int runUi();
bool initialize(HWND main);
void shutdownClient();
bool handleCommand(int id, int notification);
void handleHotkey(Action action);
void activateHotkeys();
bool hotkeyName(Action action, wchar_t (&buffer)[256]);
bool isOn(Action action);
