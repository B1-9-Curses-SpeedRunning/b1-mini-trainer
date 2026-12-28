#include <windows.h>
#include <windowsx.h>
#include <shlwapi.h>
#include <string>
#include <sstream>
#include <map>
#include <vector>
#include "resource.h"

#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "user32.lib")

// 快捷键ID定义
#define HOTKEY_ID_ATKBASE 1001
#define HOTKEY_ID_MAXHP   1002
#define HOTKEY_ID_SZGROUP 1003
#define HOTKEY_ID_INFHP   1004
#define HOTKEY_ID_GUNSHI  1005
#define HOTKEY_ID_NEW_FEATURE 1006  // 新功能快捷键ID

// 全局变量
// 字符画相关
const wchar_t* g_szAsciiArt[] = {
    L"OOOOOOOOOOOOOOOOOOOOOOOOOOOO@OO@@OOO@O/OOO@OOO/\\@O`[OOOOO@O@@OOOOOOOOOOOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOOOOO^O@@@O@OO@@O=\\OO/^\\ OOO\\O@OO@OOOOOOOOOOOOOOOOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOOOOOO\\,\\OOOOO@@@OOO^=.,/OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO\\O@O/OOOOO/OOoOOOOOoOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOOOOOoOOOO@OOO`\\OOO^\\O*=.=OO\\.\\OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO@OOO`=oO.,^*. =OOO`=OOOOO/O=OOOOOOOOOOOOOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOOOOoOOOOOOOOO\\=`...=O*. =o[O/^=OOOO/^*=OOOOOOOOOOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOOoOOOoOOOOO^OO^ . .*o^. ,...,`.\\OOO^...oOO/=\\OOOO,OOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOoOOOOooO\\\\oOOOOO^[`,o   .,O^ .` .,,. \\Oo^...=,.=^=OO`=OOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOoOooooooO^./OO\\O^*`OO^. .., ...  ,\\o.. . ,.....*..^.`=OOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOO=OOoooooOOOO^^.[OOO`*/O^.  ...  ...  .Oo    ............/OOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOO`OOoooOOOOOOOOo^.*/^``O/.        ,... ., .    .*.........OOoOOOOOOOOOOO",
    L"OOOOOOOOOOOOOooOOOooOOOOOOOOOo..,.`=O..       ...*.   =   . .*....... .=/oOOOOOOOOOOO",
    L"OOOOOOOOOOOOOooOOOOOOOOOOO\\oOo`...*O....        ...^  .   . ...=.... ...=OOO[OOOOOOOO",
    L"OOOOOOOOOOOoOooo^OOOOOOOOO,ooo*...`o.... .      *.    ..  .....=.... ...,O/.*OOOOOOOO",
    L"OOOOOOOOOOOOooooOOOOOOOOOO*ooo^=...` ..   .`    =.    =.   ..  .*..... .,`..OOOOOOOOO",
    L"OOOOOOOOOOOO=OOOOOOOOOOOOO``oo*,...   .   .*          . .  ,.  ,*..........=OOOOOOOOO",
    L"OOOOOOOOOOoOooOOOOOOOOOOOo^.Oo**... ...     =         `    ..  ...........,OOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOoOOO,[\\^.... ...      ..        ..   ` .. .........,OOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOoOOOO\\/=..., .*.       o.        .  .`... .........OOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOoOOOOoo/` ..  ^.       ..        . ....*. ....... =O/\\oOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOo\\.....  ,.            .      ...^.......... . ]=oOOOOOO",
    L"OOOOOOOOOOOoo/OOOOOOOOOOOOooOOO*..... ..    .               ..... ...... ..,,OO\\OOOOO",
    L"OOOOOOOOO/OOoO`\\\\],[OOOOOOO/\\\\/*.   ....    ..              ...,......... ...,OOOOOOO",
    L"OOOOOOOOOOOOOOo`..,o..],\\o\\`*.*.                             ...............=OOOOOOOO",
    L"OOOOOOOOOOOOOOO\\o^`*,,.`.,`......                               ,.........,oOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOO\\.,`..`.                                      ...,*/[=OoOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOO/O`..... .                                .. .......=OOOOOOOOOO",
    L"OOOOOOOOOOO/[OOOOO/OOOOOOOOO]]....                     ... ..\\..       ../OOOOOOOOOOO",
    L"OOOOOOOOOOOOO*`...\\OOO@@@@@OOOOOOOOOo`  ..      ,/OOO`    .[..`.... .....OOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOO\\\\Ooo\\OOOOOOOOOooO@@@@@OO`  .\\\\OOOOO\\]]]/`.             /OOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOO[`..../^[\\OO[`[`oOOOOOO^.   ..*.=OOO/*.            .. ,,OOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOO`...*\\^....      .oOo,^.      ...                .,^=OOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOO/`.,*..        ..**,`.                           \\oOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOO`,*`...        ....,`*                           .=OOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOO`.  .`.    ...*oO=^.                          .]OOOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOO`,..``]*.. ....OO**                   .        =OOOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOo]]/\\.  ... .....O@@O\\   ...               ...  .]OOOOOOOOOOOOOOOO",
    L"OO^     [OOOOOOOOOOO^./\\/    ........,OO@^..                    .*. ,OOOOOOOOO/[OOOOO",
    L"O^   = OO`\\OOOOOOOOOo]/`  ,...,.........,[.               ...      .,OOOOOOO/    ,/OO",
    L"O\\O//\\/OOOo/OOOOOOOO`....*[..`.,*..**...                     .. ..`.\\OOOOOO`,o    OO@",
    L"OOOOooOOOOOOOOOOOOOOO^.....=`.O/,O\\O`,*.  .        .. ..      ..  ,OOOOOOO ,,     =OO",
    L"OOOOOOOOO\\ \\@OOOOOOOOOo`../...,,,OO@@OO]]]O]]]/[[[``\\. ,`.  .*.  .OOOOOO/       . =OO",
    L"O@@OOOOOO@@@O@@OOO\\\\,OO`o=..=^`,OOOOOOOOO]]]]]]... .. ../^.  ,=`  ,OOOO^ . /O\\  , =OO",
    L"O@@oOOOO@@@/ ,``[[`.` =OO`.*/Oo``.,oOo[,```**.. ....,`,*..  .,.OOO[\\,..`  O@@@^   =OO",
    L"@O@OOOO@@O/\\O]/O`]OO\\OOO\\OOoOO//../``^..      .  ....*.. .. ,]*OOO\\OOo^.= /OOO@   =OO",
    L"@O@OOOO@@@O\\OO]]./@@@@@OOOOOOo/O`/**`*..       . . . .,^\\ ..=OOOOO\\OOo`.o^=OOOO   OO@",
    L"@OOOOOO@@@@@O@O/OO@@@@@@OOOOO^O/O\\*`\\/ .     ,.. ..   =OO^../OoOO\\OOO\\.]o/OOOOO  =OO@",
    L"@OOOOOO@@@@@@@@O]O@@@@@@@OOOOOOOOO``/O^ ...   .. . .` ,\\O`..=[OOOO/O^..=O\\OOOOO  OOO@",
    L"@@OOOOO@@@@@@@@@@O@@@@@@@@O@O@@OOOoooO^.,.. .......=O]`.\\.  `,OOOo\\O/.=o\\OOOOOO =o\\@@",
    L"@@O=OOO@@@@@@@@@@@@@@@@@@@@OO@@@@OOOOOOoo\\..`=/*\\^=`,OOOO. .,\\[\\oOOO[\\`OOOOOOO/,O/=@@",
    L"@@@^=OO@@@@@@@@@@@@@@@@@@@@@@O@@@@@@OOOOOO*=O\\\\\\OO^  .[\\^/.\\oOOOOOO]o\\o@OOOOOO^/O^@@@",
    L"@@@^,OOOOO@@@@@@@@@O@O@@@@@@@@@O@@@@@@@OOoOOOOOOO*.    .,`,OoOOO/^`./^OOOOOOOOOOO^=O@",
    L"@@@@ \\OOOO@@OO@@@@@@@OOO@@@@@@@@@O@@@@@@@@@OOOO^.     `./ooOOOo^.///O@/\\OOOOOOOO^@OOO",
    L"@@@@^.OOOOOOOOO@@@@@@OO@OO@@@@@@@@O@@@@@@@OOOOO.    .,ooOooo/.,/^OO@/oO/OO/OOOO^=O@OO",
    L"O@@@@ \\OO@OO\\OO@@@@@@@@@@O@@@@O@@@@@@@@@OOO/oOo.  /,/.=oo`.]o/=OOO/\\\\.//[/\\OOOO OOOOO",
    L"o@@@O^ OOOOO//\\O@@OOOOO@@@@@@@@OOOO@@OOOO/^=`.`*\\`OO//`,/O\\OOO@O^=O`\\O/`]/O\\=OO=O@OOO"
};

const int g_nAsciiArtLines = 57;    // 字符画行数
const int g_nAsciiArtColumns = 85;  // 字符画列数
HFONT g_hAsciiArtFont = NULL;       // 用于显示字符画的字体
HWND g_hAsciiArtDisplay = NULL;     // 显示字符画的静态文本框句柄

//网站TEXT相关
HWND g_hEditWebText = NULL;  // WebTEXT_EDIT控件句柄

// 光标相关
HCURSOR g_hHandCursor = NULL;     // 手形光标
HCURSOR g_hArrowCursor = NULL;    // 箭头光标

// 保存数值功能相关变量
HWND g_hComboSaveName = NULL;          // 组合框
HWND g_hBtnSaveValues = NULL;          // 保存按钮
HWND g_hBtnDeleteValues = NULL;        // 删除按钮
wchar_t g_szComboCurrentText[256] = { 0 };  // 组合框当前显示的文本

// 主窗口句柄
HWND g_hWndMain = NULL;

// 恢复默认按钮句柄
HWND g_hBtnResetAtkBase = NULL;
HWND g_hBtnResetMaxHP = NULL;
HWND g_hBtnResetSzGroup = NULL;
HWND g_hBtnResetInfHP = NULL;
HWND g_hBtnResetGunshi = NULL;
HWND g_hBtnResetNewFeature = NULL;

// _atkBase_文件相关
HWND g_hEditAtkBaseKJJ = NULL;    // 攻击力快捷键显示框
HWND g_hCheckAtkBaseKG = NULL;    // 攻击力开关按钮
HWND g_hComboAtkBase = NULL;      // 攻击力组合框
BOOL g_bAtkBaseSwitchOn = FALSE;
wchar_t g_szAtkBaseFileName[MAX_PATH] = { 0 };
BOOL g_bAtkBaseHotkeyRegistered = FALSE;
UINT g_vkAtkBaseHotkey = VK_F8;  // 默认Ctrl+Shift+F8
UINT g_modifiersAtkBase = MOD_CONTROL | MOD_SHIFT;

// _maxHP_文件相关
HWND g_hEditMaxHPKJJ = NULL;      // 最大生命值快捷键显示框
HWND g_hCheckMaxHPKG = NULL;      // 最大生命值开关按钮
HWND g_hComboMaxHP = NULL;        // 最大生命值组合框
BOOL g_bMaxHPSwitchOn = FALSE;
wchar_t g_szMaxHPFileName[MAX_PATH] = { 0 };
BOOL g_bMaxHPHotkeyRegistered = FALSE;
UINT g_vkMaxHPHotkey = VK_F10;    // 默认Ctrl+Shift+F10
UINT g_modifiersMaxHP = MOD_CONTROL | MOD_SHIFT;

// 四属性文件组相关
HWND g_hEditSzGroupKJJ = NULL;    // 四属性快捷键显示框
HWND g_hCheckSzGroupKG = NULL;    // 四属性开关按钮
HWND g_hComboSzHan = NULL;        // 寒属性组合框
HWND g_hComboSzHuo = NULL;        // 火属性组合框
HWND g_hComboSzDu = NULL;         // 毒属性组合框
HWND g_hComboSzLei = NULL;        // 雷属性组合框

// 保存和删除按钮句柄（新增）
HWND g_hBtnSaveAtkBase = NULL;
HWND g_hBtnDeleteAtkBase = NULL;
HWND g_hBtnSaveMaxHP = NULL;
HWND g_hBtnDeleteMaxHP = NULL;
HWND g_hBtnSaveSzHan = NULL;
HWND g_hBtnDeleteSzHan = NULL;
HWND g_hBtnSaveSzHuo = NULL;
HWND g_hBtnDeleteSzHuo = NULL;
HWND g_hBtnSaveSzDu = NULL;
HWND g_hBtnDeleteSzDu = NULL;
HWND g_hBtnSaveSzLei = NULL;
HWND g_hBtnDeleteSzLei = NULL;

BOOL g_bSzGroupSwitchOn = FALSE;
wchar_t g_szSzHanFileName[MAX_PATH] = { 0 };
wchar_t g_szSzHuoFileName[MAX_PATH] = { 0 };
wchar_t g_szSzDuFileName[MAX_PATH] = { 0 };
wchar_t g_szSzLeiFileName[MAX_PATH] = { 0 };
BOOL g_bSzGroupHotkeyRegistered = FALSE;
UINT g_vkSzGroupHotkey = VK_F12;  // 默认Ctrl+Shift+F12
UINT g_modifiersSzGroup = MOD_CONTROL | MOD_SHIFT;

// _infHP_文件相关
HWND g_hEditInfHPKJJ = NULL;      // 无限生命值快捷键显示框
HWND g_hCheckInfHPKG = NULL;      // 无限生命值开关按钮
BOOL g_bInfHPSwitchOn = FALSE;
wchar_t g_szInfHPFileName[MAX_PATH] = { 0 };
BOOL g_bInfHPHotkeyRegistered = FALSE;
UINT g_vkInfHPHotkey = VK_F9;     // 默认Ctrl+Shift+F9
UINT g_modifiersInfHP = MOD_CONTROL | MOD_SHIFT;

// 血量相关
HWND g_hEditXueliangKJJ = NULL;        // 血量快捷键显示框
HWND g_hBtnResetXueliang = NULL;       // 恢复快捷键按钮
HWND g_hBtnXueliang = NULL;            // 血量按钮
HWND g_hComboXueliang = NULL;          // 血量组合框
HWND g_hBtnAddXueliang = NULL;         // 血量添加按钮
HWND g_hBtnDeleteXueliang = NULL;      // 血量删除按钮

// 血量快捷键相关
UINT g_vkXueliangHotkey = '9';       // 默认Ctrl+Shift+9
UINT g_modifiersXueliang = MOD_CONTROL | MOD_SHIFT;
BOOL g_bXueliangHotkeyRegistered = FALSE;
#define HOTKEY_ID_XUELIANG 1007

// _gunshi_文件相关
HWND g_hEditGunshiKJJ = NULL;     // 棍式快捷键显示框
HWND g_hBtnGunshi = NULL;         // 棍式按钮
//HWND g_hComboGunshi = NULL;      // 棍式数字框（新增）
wchar_t g_szGunshiFileName[MAX_PATH] = { 0 };
BOOL g_bGunshiHotkeyRegistered = FALSE;
UINT g_vkGunshiHotkey = VK_F11;   // 默认Ctrl+Shift+F11
UINT g_modifiersGunshi = MOD_CONTROL | MOD_SHIFT;

// 新功能相关（需求1）
HWND g_hEditNewFeatureKJJ = NULL;     // 新功能快捷键显示框
HWND g_hBtnNewFeature = NULL;         // 新功能按钮
BOOL g_bNewFeatureHotkeyRegistered = FALSE;
UINT g_vkNewFeatureHotkey = VK_F7;    // 默认Ctrl+Shift+F7
UINT g_modifiersNewFeature = MOD_CONTROL | MOD_SHIFT;

// 棍势组合框相关变量
HWND g_hComboGunshi = NULL;          // 棍势组合框
HWND g_hBtnSaveGunshi = NULL;        // 棍势保存按钮
HWND g_hBtnDeleteGunshi = NULL;      // 棍势删除按钮

// 定义默认棍势选项和数值
struct GunshiOption {
    const wchar_t* name;
    int value;
};

const GunshiOption g_defaultGunshiOptions[] = {
    {L"100", 100},
    {L"210", 210},
    {L"330", 330},
    {L"480", 480},
    {L"880", 880}
};

const int g_nDefaultGunshiOptions = 5;

// 自定义棍势数值列表
std::vector<std::wstring> g_customGunshiValues;

BOOL g_bHotkeyDialogActive = FALSE;  // 标志：是否正在设置快捷键
BOOL g_bHotkeyProcessingBlocked = FALSE; // 标志：是否阻止快捷键处理

// 攻击力组合框默认选项
const GunshiOption g_defaultAtkBaseOptions[] = {
    {L"1", 1},
    {L"172", 172},
    {L"217", 217},
    {L"108000", 108000}
};
const int g_nDefaultAtkBaseOptions = 4;

// 血上限组合框默认选项
const GunshiOption g_defaultMaxHPOptions[] = {
    {L"300", 300},
    {L"360", 360},
    {L"2000", 2000},
    {L"108000", 108000}
};
const int g_nDefaultMaxHPOptions = 4;

// 血量组合框默认选项
struct XueliangOption {
    const wchar_t* name;
    int value;
};

const XueliangOption g_defaultXueliangOptions[] = {
    {L"169", 169},
    {L"300", 300},
    {L"360", 360},
    {L"666", 666}
};
const int g_nDefaultXueliangOptions = 4;

// 四灾属性组合框默认选项（先用3位数，后续可修改）
const GunshiOption g_defaultSzHanOptions[] = {
    {L"0", 0},
    {L"114", 114},
    {L"117", 117},
    {L"129", 129}
};
const int g_nDefaultSzHanOptions = 4;

const GunshiOption g_defaultSzHuoOptions[] = {
    {L"0", 0},
    {L"79", 99},
    {L"117", 117},
    {L"129", 129}
};
const int g_nDefaultSzHuoOptions = 4;

const GunshiOption g_defaultSzDuOptions[] = {
    {L"0", 0},
    {L"49", 49},
    {L"96", 96},
    {L"129", 129}
};
const int g_nDefaultSzDuOptions = 4;

const GunshiOption g_defaultSzLeiOptions[] = {
    {L"27", 27},
    {L"36", 36},
    {L"81", 81},
    {L"129", 129}
};
const int g_nDefaultSzLeiOptions = 4;

// 自定义数值列表
std::vector<std::wstring> g_customAtkBaseValues;
std::vector<std::wstring> g_customMaxHPValues;
std::vector<std::wstring> g_customSzHanValues;
std::vector<std::wstring> g_customSzHuoValues;
std::vector<std::wstring> g_customSzDuValues;
std::vector<std::wstring> g_customSzLeiValues;
// 自定义血量数值列表
std::vector<std::wstring> g_customXueliangValues;

// 通用变量
static BOOL g_bFirstRun = TRUE;
wchar_t g_szExePath[MAX_PATH] = { 0 };

// 颜色刷子
HBRUSH g_hGrayBrush = NULL;
HBRUSH g_hWhiteBrush = NULL;

// 键名映射表
std::map<UINT, std::wstring> g_keyNameMap;

// 函数声明
// 帮助菜单相关函数声明
void OnHelpUsage(HWND hwnd);
void OnHelpAbout(HWND hwnd);
INT_PTR CALLBACK UsageDialogProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
INT_PTR CALLBACK AboutDialogProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

// 文件检查函数
BOOL CheckAndInitializeAllFiles();
BOOL CheckAndInitializeFile(const wchar_t* prefix, const wchar_t* defaultSuffix, wchar_t* fileNameBuffer);

// 文件名更新函数
BOOL UpdateCurrentFileName(const wchar_t* prefix, wchar_t* fileNameBuffer);

// 文件重命名函数
BOOL RenameAtkBaseFile(const wchar_t* newName);
BOOL RenameMaxHPFile(const wchar_t* newName);
BOOL RenameSzGroupFiles(BOOL bOpen);
BOOL RenameInfHPFile(BOOL bOpen);
BOOL RenameGunshiFile();
BOOL RenameSingleFile(const wchar_t* prefix, const wchar_t* newName, wchar_t* fileNameBuffer);

// 保存数值相关函数
void LoadSavedNamesToCombo();
BOOL SaveCurrentValuesToConfig(const wchar_t* name);
BOOL LoadValuesFromConfig(const wchar_t* name);
BOOL DeleteValuesFromConfig(const wchar_t* name);
BOOL IsNameExistsInConfig(const wchar_t* name);
void GetCurrentValuesString(wchar_t* buffer, int bufferSize);
void SetValuesFromString(const wchar_t* valueString);
// 加载默认数值到控件
void LoadDefaultValues();

// 控件状态更新
void UpdateSZControlState();
void UpdateMaxHPSZControlState();
void UpdateSzGroupSZControlState();

// 快捷键相关
BOOL RegisterAllHotkeys();
void UnregisterAllHotkeys();

// 快捷键配置
void SaveAllHotkeysToConfig();
BOOL LoadAllHotkeysFromConfig();

// 程序状态
void SaveAllProgramState();
void LoadAllProgramState();
void SaveAtkBaseState();
void LoadAtkBaseState();
void SaveMaxHPState();
void LoadMaxHPState();
void SaveSzGroupState();
void LoadSzGroupState();
void SaveInfHPState();
void LoadInfHPState();
void SaveGunshiState();
//void LoadGunshiState();

// 新功能状态保存/加载
void SaveNewFeatureState();
void LoadNewFeatureState();

// 开关切换函数
void ToggleAtkBaseSwitch();
void ToggleMaxHPSwitch();
void ToggleSzGroupSwitch();
void ToggleInfHPSwitch();
void TriggerGunshi();

// 快捷键切换函数
void ToggleAtkBaseWithHotkey();
void ToggleMaxHPWithHotkey();
void ToggleSzGroupWithHotkey();
void ToggleInfHPWithHotkey();
void TriggerGunshiWithHotkey();

// 新功能快捷键函数
void ToggleNewFeatureWithHotkey();
void TriggerNewFeature();

// 棍势组合框相关函数声明
void LoadCustomGunshiValues();                      // 加载自定义棍势数值
void SaveCustomGunshiValues();                      // 保存自定义棍势数值
void AddCustomGunshiValue(const wchar_t* value);    // 添加自定义棍势数值
void DeleteSelectedCustomGunshiValue();             // 删除选中的自定义棍势数值
void InitGunshiComboBox();                          // 初始化棍势组合框
void SaveGunshiComboState();                        // 保存棍势组合框状态
void LoadGunshiComboState();                        // 加载棍势组合框状态

// ================ 六个新组合框相关函数声明 ================
// 攻击力组合框
void InitAtkBaseComboBox();
void SaveAtkBaseComboState();
void LoadAtkBaseComboState();
void SaveCustomAtkBaseValues();
void LoadCustomAtkBaseValues();
void AddCustomAtkBaseValue(const wchar_t* value);
void DeleteSelectedCustomAtkBaseValue();

//血量组合框
// 血量相关函数声明
void InitXueliangComboBox();
void SaveXueliangComboState();
void LoadXueliangComboState();
void SaveCustomXueliangValues();
void LoadCustomXueliangValues();
void AddCustomXueliangValue(const wchar_t* value);
void DeleteSelectedCustomXueliangValue();  // 注意：正确的拼写
void UpdateXueliangHotkeyDisplay();        // 注意：正确的拼写
void SetXueliangFunction();                // 注意：正确的拼写
void TriggerXueliangWithHotkey();          // 注意：正确的拼写

// 血上限组合框
void InitMaxHPComboBox();
void SaveMaxHPComboState();
void LoadMaxHPComboState();
void SaveCustomMaxHPValues();
void LoadCustomMaxHPValues();
void AddCustomMaxHPValue(const wchar_t* value);
void DeleteSelectedCustomMaxHPValue();

// 四灾组合框
void InitSzHanComboBox();
void InitSzHuoComboBox();
void InitSzDuComboBox();
void InitSzLeiComboBox();
void SaveSzHanComboState();
void SaveSzHuoComboState();
void SaveSzDuComboState();
void SaveSzLeiComboState();
void LoadSzHanComboState();
void LoadSzHuoComboState();
void LoadSzDuComboState();
void LoadSzLeiComboState();
void SaveCustomSzHanValues();
void SaveCustomSzHuoValues();
void SaveCustomSzDuValues();
void SaveCustomSzLeiValues();
void LoadCustomSzHanValues();
void LoadCustomSzHuoValues();
void LoadCustomSzDuValues();
void LoadCustomSzLeiValues();
void AddCustomSzHanValue(const wchar_t* value);
void AddCustomSzHuoValue(const wchar_t* value);
void AddCustomSzDuValue(const wchar_t* value);
void AddCustomSzLeiValue(const wchar_t* value);
void DeleteSelectedCustomSzHanValue();
void DeleteSelectedCustomSzHuoValue();
void DeleteSelectedCustomSzDuValue();
void DeleteSelectedCustomSzLeiValue();
// ================ 函数声明结束 ================

// 虚拟按键模拟
void SimulateCtrlF1();
void SimulateCtrlF10();
void SimulateCtrlF12();
void SimulateCtrlF2();
void SimulateCtrlF11();
void SimulateF5();  // 新功能的虚拟按键F5

// 界面相关
INT_PTR CALLBACK DialogProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
INT_PTR CALLBACK HotkeyInputDlgProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
void UpdateAllHotkeyDisplay();
void UpdateAtkBaseHotkeyDisplay();
void UpdateXuliangHotkeyDisplay();
void UpdateMaxHPHotkeyDisplay();
void UpdateSzGroupHotkeyDisplay();
void UpdateInfHPHotkeyDisplay();
void UpdateGunshiHotkeyDisplay();
void UpdateNewFeatureHotkeyDisplay();  // 新功能快捷键显示

// 按键名称相关
void InitKeyNameMap();
const wchar_t* GetKeyName(UINT vkCode);
void GetHotkeyDisplayName(UINT modifiers, UINT vkHotkey, wchar_t* buffer, int bufferSize);

// 程序关闭时重命名文件为默认值（需求2）
BOOL RenameAllFilesToDefault();
BOOL RenameFileToDefault(const wchar_t* prefix, const wchar_t* defaultName);

// 初始化键名映射表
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

// 检查并初始化所有文件
BOOL CheckAndInitializeAllFiles()
{
    // 获取当前程序所在目录
    GetModuleFileName(NULL, g_szExePath, MAX_PATH);
    wchar_t* lastBackslash = wcsrchr(g_szExePath, L'\\');
    if (lastBackslash)
    {
        *(lastBackslash + 1) = L'\0';
    }

    // 检查并初始化所有需要的文件
    BOOL bAllOk = TRUE;

    // _atkBase_文件
    if (!CheckAndInitializeFile(L"_atkBase_", L"-1", g_szAtkBaseFileName))
        bAllOk = FALSE;

    // _maxHP_文件
    if (!CheckAndInitializeFile(L"_maxHP_", L"-1", g_szMaxHPFileName))
        bAllOk = FALSE;

    // 四属性文件
    if (!CheckAndInitializeFile(L"_szHan_", L"-1", g_szSzHanFileName))
        bAllOk = FALSE;
    if (!CheckAndInitializeFile(L"_szHuo_", L"-1", g_szSzHuoFileName))
        bAllOk = FALSE;
    if (!CheckAndInitializeFile(L"_szDu_", L"-1", g_szSzDuFileName))
        bAllOk = FALSE;
    if (!CheckAndInitializeFile(L"_szLei_", L"-1", g_szSzLeiFileName))
        bAllOk = FALSE;

    // _infHP_文件
    if (!CheckAndInitializeFile(L"_infHP_", L"0", g_szInfHPFileName))
        bAllOk = FALSE;

    // _gunshi_文件
    if (!CheckAndInitializeFile(L"_gunshi_", L"0", g_szGunshiFileName))
        bAllOk = FALSE;

    return bAllOk;
}

// 检查并初始化单个文件
BOOL CheckAndInitializeFile(const wchar_t* prefix, const wchar_t* defaultSuffix, wchar_t* fileNameBuffer)
{
    // 查找以指定前缀开头的文件
    WIN32_FIND_DATA findData;
    wchar_t searchPath[MAX_PATH];
    wcscpy_s(searchPath, MAX_PATH, g_szExePath);
    wcscat_s(searchPath, MAX_PATH, prefix);
    wcscat_s(searchPath, MAX_PATH, L"*");

    HANDLE hFind = FindFirstFile(searchPath, &findData);

    if (hFind == INVALID_HANDLE_VALUE)
    {
        // 没有找到文件，检查是否应该创建
        if (g_bFirstRun)
        {
            // 第一次运行，创建默认文件
            wchar_t defaultFile[MAX_PATH];
            wcscpy_s(defaultFile, MAX_PATH, g_szExePath);
            wcscat_s(defaultFile, MAX_PATH, prefix);
            wcscat_s(defaultFile, MAX_PATH, defaultSuffix);

            HANDLE hFile = CreateFile(defaultFile, GENERIC_WRITE, 0, NULL,
                CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
            if (hFile != INVALID_HANDLE_VALUE)
            {
                CloseHandle(hFile);
                wcscpy_s(fileNameBuffer, MAX_PATH, defaultFile);
                return TRUE;
            }
        }
        return FALSE;
    }

    // 找到文件
    BOOL found = FALSE;
    do
    {
        if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
        {
            wcscpy_s(fileNameBuffer, MAX_PATH, g_szExePath);
            wcscat_s(fileNameBuffer, MAX_PATH, findData.cFileName);
            found = TRUE;
            break;
        }
    } while (FindNextFile(hFind, &findData));

    FindClose(hFind);
    return found;
}

// 更新当前文件名（重新查找文件）
BOOL UpdateCurrentFileName(const wchar_t* prefix, wchar_t* fileNameBuffer)
{
    WIN32_FIND_DATA findData;
    wchar_t searchPath[MAX_PATH];
    wcscpy_s(searchPath, MAX_PATH, g_szExePath);
    wcscat_s(searchPath, MAX_PATH, prefix);
    wcscat_s(searchPath, MAX_PATH, L"*");

    HANDLE hFind = FindFirstFile(searchPath, &findData);
    if (hFind == INVALID_HANDLE_VALUE)
    {
        return FALSE;
    }

    BOOL found = FALSE;
    do
    {
        if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
        {
            wcscpy_s(fileNameBuffer, MAX_PATH, g_szExePath);
            wcscat_s(fileNameBuffer, MAX_PATH, findData.cFileName);
            found = TRUE;
            break;
        }
    } while (FindNextFile(hFind, &findData));

    FindClose(hFind);
    return found;
}

// 重命名单个文件
BOOL RenameSingleFile(const wchar_t* prefix, const wchar_t* newName, wchar_t* fileNameBuffer)
{
    // 先更新当前文件名
    if (!UpdateCurrentFileName(prefix, fileNameBuffer))
    {
        return FALSE;
    }

    if (fileNameBuffer[0] == L'\0')
    {
        return FALSE;
    }

    // 构建新文件名
    wchar_t newPath[MAX_PATH];
    wcscpy_s(newPath, MAX_PATH, g_szExePath);
    wcscat_s(newPath, MAX_PATH, prefix);
    wcscat_s(newPath, MAX_PATH, newName);

    // 重命名文件
    if (MoveFile(fileNameBuffer, newPath))
    {
        wcscpy_s(fileNameBuffer, MAX_PATH, newPath);
        return TRUE;
    }

    return FALSE;
}

// 重命名_atkBase_文件
BOOL RenameAtkBaseFile(const wchar_t* newName)
{
    if (RenameSingleFile(L"_atkBase_", newName, g_szAtkBaseFileName))
    {
        SimulateCtrlF1();
        return TRUE;
    }
    return FALSE;
}

// 重命名_maxHP_文件
BOOL RenameMaxHPFile(const wchar_t* newName)
{
    if (RenameSingleFile(L"_maxHP_", newName, g_szMaxHPFileName))
    {
        SimulateCtrlF10();
        return TRUE;
    }
    return FALSE;
}

// 重命名四属性文件组
BOOL RenameSzGroupFiles(BOOL bOpen)
{
    BOOL bAllSuccess = TRUE;

    if (bOpen)
    {
        // 打开状态：读取四个数字框的值
        wchar_t szHan[32] = { 0 };
        wchar_t szHuo[32] = { 0 };
        wchar_t szDu[32] = { 0 };
        wchar_t szLei[32] = { 0 };

        if (g_hComboSzHan) GetWindowText(g_hComboSzHan, szHan, 32);
        if (g_hComboSzHuo) GetWindowText(g_hComboSzHuo, szHuo, 32);
        if (g_hComboSzDu) GetWindowText(g_hComboSzDu, szDu, 32);
        if (g_hComboSzLei) GetWindowText(g_hComboSzLei, szLei, 32);

        int han = _wtoi(szHan);
        int huo = _wtoi(szHuo);
        int du = _wtoi(szDu);
        int lei = _wtoi(szLei);

        // 限制数值范围
        if (han < 0) han = 0;          // 修改：从1改为0
        if (han >= 108000) han = 108000;
        if (huo < 0) huo = 0;          // 修改：从1改为0
        if (huo >= 108000) huo = 108000;
        if (du < 0) du = 0;            // 修改：从1改为0
        if (du >= 108000) du = 108000;
        if (lei < 0) lei = 0;          // 修改：从1改为0
        if (lei >= 108000) lei = 108000;

        // 更新数字框中的值
        if (g_hComboSzHan) SetWindowText(g_hComboSzHan, std::to_wstring(han).c_str());
        if (g_hComboSzHuo) SetWindowText(g_hComboSzHuo, std::to_wstring(huo).c_str());
        if (g_hComboSzDu) SetWindowText(g_hComboSzDu, std::to_wstring(du).c_str());
        if (g_hComboSzLei) SetWindowText(g_hComboSzLei, std::to_wstring(lei).c_str());

        wchar_t newHan[100], newHuo[100], newDu[100], newLei[100];
        wsprintf(newHan, L"%d", han);
        wsprintf(newHuo, L"%d", huo);
        wsprintf(newDu, L"%d", du);
        wsprintf(newLei, L"%d", lei);

        if (!RenameSingleFile(L"_szHan_", newHan, g_szSzHanFileName))
            bAllSuccess = FALSE;
        if (!RenameSingleFile(L"_szHuo_", newHuo, g_szSzHuoFileName))
            bAllSuccess = FALSE;
        if (!RenameSingleFile(L"_szDu_", newDu, g_szSzDuFileName))
            bAllSuccess = FALSE;
        if (!RenameSingleFile(L"_szLei_", newLei, g_szSzLeiFileName))
            bAllSuccess = FALSE;
    }
    else
    {
        // 关闭状态：重命名为-1
        if (!RenameSingleFile(L"_szHan_", L"-1", g_szSzHanFileName))
            bAllSuccess = FALSE;
        if (!RenameSingleFile(L"_szHuo_", L"-1", g_szSzHuoFileName))
            bAllSuccess = FALSE;
        if (!RenameSingleFile(L"_szDu_", L"-1", g_szSzDuFileName))
            bAllSuccess = FALSE;
        if (!RenameSingleFile(L"_szLei_", L"-1", g_szSzLeiFileName))
            bAllSuccess = FALSE;
    }

    if (bAllSuccess)
    {
        SimulateCtrlF12();
    }

    return bAllSuccess;
}

// 重命名_infHP_文件
BOOL RenameInfHPFile(BOOL bOpen)
{
    if (RenameSingleFile(L"_infHP_", bOpen ? L"1" : L"0", g_szInfHPFileName))
    {
        SimulateCtrlF2();
        return TRUE;
    }
    return FALSE;
}

// 重命名_gunshi_文件
BOOL RenameGunshiFile()
{
    // 读取组合框的值
    wchar_t szNumber[32] = { 0 };
    if (g_hComboGunshi)
    {
        GetWindowText(g_hComboGunshi, szNumber, 32);
    }

    int targetNumber = _wtoi(szNumber);
    if (targetNumber < 0) targetNumber = 0;        // 保持不变，已经是0
    if (targetNumber >= 108000) targetNumber = 108000;

    // 更新组合框中的值（如果与当前显示不同）
    if (g_hComboGunshi)
    {
        wchar_t currentText[32] = { 0 };
        GetWindowText(g_hComboGunshi, currentText, 32);
        if (_wtoi(currentText) != targetNumber)
        {
            SetWindowText(g_hComboGunshi, std::to_wstring(targetNumber).c_str());
        }
    }

    wchar_t newFileName[100] = { 0 };
    wsprintf(newFileName, L"%d", targetNumber);

    if (RenameSingleFile(L"_gunshi_", newFileName, g_szGunshiFileName))
    {
        SimulateCtrlF11();
        return TRUE;
    }
    return FALSE;
}

// 模拟Ctrl+F1按键
void SimulateCtrlF1()
{
    int maxWaitTime = 10000;
    int waitCount = 0;

    while ((GetAsyncKeyState(VK_CONTROL) & 0x8000) ||
        (GetAsyncKeyState(VK_SHIFT) & 0x8000) ||
        (GetAsyncKeyState(VK_MENU) & 0x8000))
    {
        Sleep(10);
        waitCount += 10;
        if (waitCount >= maxWaitTime) break;
    }

    Sleep(50);
    keybd_event(VK_CONTROL, 0, 0, 0);
    Sleep(10);
    keybd_event(VK_F1, 0, 0, 0);
    Sleep(10);
    keybd_event(VK_F1, 0, KEYEVENTF_KEYUP, 0);
    Sleep(10);
    keybd_event(VK_CONTROL, 0, KEYEVENTF_KEYUP, 0);
}

// 模拟Ctrl+F10按键
void SimulateCtrlF10()
{
    int maxWaitTime = 10000;
    int waitCount = 0;

    while ((GetAsyncKeyState(VK_CONTROL) & 0x8000) ||
        (GetAsyncKeyState(VK_SHIFT) & 0x8000) ||
        (GetAsyncKeyState(VK_MENU) & 0x8000))
    {
        Sleep(10);
        waitCount += 100;
        if (waitCount >= maxWaitTime) break;
    }

    Sleep(50);
    keybd_event(VK_CONTROL, 0, 0, 0);
    Sleep(10);
    keybd_event(VK_F10, 0, 0, 0);
    Sleep(10);
    keybd_event(VK_F10, 0, KEYEVENTF_KEYUP, 0);
    Sleep(10);
    keybd_event(VK_CONTROL, 0, KEYEVENTF_KEYUP, 0);
}

// 模拟Ctrl+F12按键
void SimulateCtrlF12()
{
    int maxWaitTime = 10000;
    int waitCount = 0;

    while ((GetAsyncKeyState(VK_CONTROL) & 0x8000) ||
        (GetAsyncKeyState(VK_SHIFT) & 0x8000) ||
        (GetAsyncKeyState(VK_MENU) & 0x8000))
    {
        Sleep(10);
        waitCount += 10;
        if (waitCount >= maxWaitTime) break;
    }

    Sleep(50);
    keybd_event(VK_CONTROL, 0, 0, 0);
    Sleep(10);
    keybd_event(VK_F12, 0, 0, 0);
    Sleep(10);
    keybd_event(VK_F12, 0, KEYEVENTF_KEYUP, 0);
    Sleep(10);
    keybd_event(VK_CONTROL, 0, KEYEVENTF_KEYUP, 0);
}

// 模拟Ctrl+F2按键
void SimulateCtrlF2()
{
    int maxWaitTime = 10000;
    int waitCount = 0;

    while ((GetAsyncKeyState(VK_CONTROL) & 0x8000) ||
        (GetAsyncKeyState(VK_SHIFT) & 0x8000) ||
        (GetAsyncKeyState(VK_MENU) & 0x8000))
    {
        Sleep(10);
        waitCount += 10;
        if (waitCount >= maxWaitTime) break;
    }

    Sleep(50);
    keybd_event(VK_CONTROL, 0, 0, 0);
    Sleep(10);
    keybd_event(VK_F2, 0, 0, 0);
    Sleep(10);
    keybd_event(VK_F2, 0, KEYEVENTF_KEYUP, 0);
    Sleep(10);
    keybd_event(VK_CONTROL, 0, KEYEVENTF_KEYUP, 0);
}

// 模拟Ctrl+F11按键
void SimulateCtrlF11()
{
    int maxWaitTime = 10000;
    int waitCount = 0;

    while ((GetAsyncKeyState(VK_CONTROL) & 0x8000) ||
        (GetAsyncKeyState(VK_SHIFT) & 0x8000) ||
        (GetAsyncKeyState(VK_MENU) & 0x8000))
    {
        Sleep(10);
        waitCount += 10;
        if (waitCount >= maxWaitTime) break;
    }

    Sleep(50);
    keybd_event(VK_CONTROL, 0, 0, 0);
    Sleep(10);
    keybd_event(VK_F11, 0, 0, 0);
    Sleep(10);
    keybd_event(VK_F11, 0, KEYEVENTF_KEYUP, 0);
    Sleep(10);
    keybd_event(VK_CONTROL, 0, KEYEVENTF_KEYUP, 0);
}

// 模拟F5按键（新功能的虚拟按键）
void SimulateF5()
{
    int maxWaitTime = 10000;
    int waitCount = 0;

    // 等待所有修饰键释放
    while ((GetAsyncKeyState(VK_CONTROL) & 0x8000) ||
        (GetAsyncKeyState(VK_SHIFT) & 0x8000) ||
        (GetAsyncKeyState(VK_MENU) & 0x8000))
    {
        Sleep(10);
        waitCount += 10;
        if (waitCount >= maxWaitTime) break;
    }

    Sleep(50);
    keybd_event(VK_F5, 0, 0, 0);
    Sleep(10);
    keybd_event(VK_F5, 0, KEYEVENTF_KEYUP, 0);
}

// 更新控件状态
void UpdateSZControlState()
{
    if (!g_hComboAtkBase) return;

    if (g_bAtkBaseSwitchOn)
    {
        SendMessage(g_hComboAtkBase, EM_SETREADONLY, TRUE, 0);
    }
    else
    {
        SendMessage(g_hComboAtkBase, EM_SETREADONLY, FALSE, 0);
    }
    InvalidateRect(g_hComboAtkBase, NULL, TRUE);
    UpdateWindow(g_hComboAtkBase);
}

void UpdateMaxHPSZControlState()
{
    if (!g_hComboMaxHP) return;

    if (g_bMaxHPSwitchOn)
    {
        SendMessage(g_hComboMaxHP, EM_SETREADONLY, TRUE, 0);
    }
    else
    {
        SendMessage(g_hComboMaxHP, EM_SETREADONLY, FALSE, 0);
    }
    InvalidateRect(g_hComboMaxHP, NULL, TRUE);
    UpdateWindow(g_hComboMaxHP);
}

void UpdateSzGroupSZControlState()
{
    if (g_bSzGroupSwitchOn)
    {
        if (g_hComboSzHan) SendMessage(g_hComboSzHan, EM_SETREADONLY, TRUE, 0);
        if (g_hComboSzHuo) SendMessage(g_hComboSzHuo, EM_SETREADONLY, TRUE, 0);
        if (g_hComboSzDu) SendMessage(g_hComboSzDu, EM_SETREADONLY, TRUE, 0);
        if (g_hComboSzLei) SendMessage(g_hComboSzLei, EM_SETREADONLY, TRUE, 0);
    }
    else
    {
        if (g_hComboSzHan) SendMessage(g_hComboSzHan, EM_SETREADONLY, FALSE, 0);
        if (g_hComboSzHuo) SendMessage(g_hComboSzHuo, EM_SETREADONLY, FALSE, 0);
        if (g_hComboSzDu) SendMessage(g_hComboSzDu, EM_SETREADONLY, FALSE, 0);
        if (g_hComboSzLei) SendMessage(g_hComboSzLei, EM_SETREADONLY, FALSE, 0);
    }

    if (g_hComboSzHan)
    {
        InvalidateRect(g_hComboSzHan, NULL, TRUE);
        UpdateWindow(g_hComboSzHan);
    }
    if (g_hComboSzHuo)
    {
        InvalidateRect(g_hComboSzHuo, NULL, TRUE);
        UpdateWindow(g_hComboSzHuo);
    }
    if (g_hComboSzDu)
    {
        InvalidateRect(g_hComboSzDu, NULL, TRUE);
        UpdateWindow(g_hComboSzDu);
    }
    if (g_hComboSzLei)
    {
        InvalidateRect(g_hComboSzLei, NULL, TRUE);
        UpdateWindow(g_hComboSzLei);
    }
}

// 切换开关函数
void ToggleAtkBaseSwitch()
{
    if (!g_bAtkBaseSwitchOn) // 关闭状态，要打开
    {
        wchar_t szNumber[32] = { 0 };
        if (g_hComboAtkBase)
        {
            GetWindowText(g_hComboAtkBase, szNumber, 32);
        }

        int targetNumber = _wtoi(szNumber);
        if (targetNumber < 0) targetNumber = 0;        // 修改：从1改为0
        else if (targetNumber >= 108000) targetNumber = 108000;

        // 更新数字框中的值
        if (g_hComboAtkBase) SetWindowText(g_hComboAtkBase, std::to_wstring(targetNumber).c_str());

        wchar_t newFileName[100] = { 0 };
        wsprintf(newFileName, L"%d", targetNumber);

        if (RenameAtkBaseFile(newFileName))
        {
            g_bAtkBaseSwitchOn = TRUE;
            if (g_hCheckAtkBaseKG)
            {
                Button_SetCheck(g_hCheckAtkBaseKG, BST_CHECKED);
                SetWindowText(g_hCheckAtkBaseKG, L"已打开");
            }
            UpdateSZControlState();
            SaveAtkBaseState();
        }
    }
    else // 打开状态，要关闭
    {
        if (RenameAtkBaseFile(L"-1"))
        {
            g_bAtkBaseSwitchOn = FALSE;
            if (g_hCheckAtkBaseKG)
            {
                Button_SetCheck(g_hCheckAtkBaseKG, BST_UNCHECKED);
                SetWindowText(g_hCheckAtkBaseKG, L"已关闭");
            }
            UpdateSZControlState();
            SaveAtkBaseState();
        }
    }
}

void ToggleMaxHPSwitch()
{
    if (!g_bMaxHPSwitchOn) // 关闭状态，要打开
    {
        wchar_t szNumber[32] = { 0 };
        if (g_hComboMaxHP)
        {
            GetWindowText(g_hComboMaxHP, szNumber, 32);
        }

        int targetNumber = _wtoi(szNumber);
        if (targetNumber < 0) targetNumber = 0;        // 修改：从1改为0
        else if (targetNumber >= 108000) targetNumber = 108000;

        // 更新数字框中的值
        if (g_hComboMaxHP) SetWindowText(g_hComboMaxHP, std::to_wstring(targetNumber).c_str());

        wchar_t newFileName[100] = { 0 };
        wsprintf(newFileName, L"%d", targetNumber);

        if (RenameMaxHPFile(newFileName))
        {
            g_bMaxHPSwitchOn = TRUE;
            if (g_hCheckMaxHPKG)
            {
                Button_SetCheck(g_hCheckMaxHPKG, BST_CHECKED);
                SetWindowText(g_hCheckMaxHPKG, L"已打开");
            }
            UpdateMaxHPSZControlState();
            SaveMaxHPState();
        }
    }
    else // 打开状态，要关闭
    {
        if (RenameMaxHPFile(L"-1"))
        {
            g_bMaxHPSwitchOn = FALSE;
            if (g_hCheckMaxHPKG)
            {
                Button_SetCheck(g_hCheckMaxHPKG, BST_UNCHECKED);
                SetWindowText(g_hCheckMaxHPKG, L"已关闭");
            }
            UpdateMaxHPSZControlState();
            SaveMaxHPState();
        }
    }
}

void ToggleSzGroupSwitch()
{
    if (!g_bSzGroupSwitchOn) // 关闭状态，要打开
    {
        if (RenameSzGroupFiles(TRUE))
        {
            g_bSzGroupSwitchOn = TRUE;
            if (g_hCheckSzGroupKG)
            {
                Button_SetCheck(g_hCheckSzGroupKG, BST_CHECKED);
                SetWindowText(g_hCheckSzGroupKG, L"已打开");
            }
            UpdateSzGroupSZControlState();
            SaveSzGroupState();
        }
    }
    else // 打开状态，要关闭
    {
        if (RenameSzGroupFiles(FALSE))
        {
            g_bSzGroupSwitchOn = FALSE;
            if (g_hCheckSzGroupKG)
            {
                Button_SetCheck(g_hCheckSzGroupKG, BST_UNCHECKED);
                SetWindowText(g_hCheckSzGroupKG, L"已关闭");
            }
            UpdateSzGroupSZControlState();
            SaveSzGroupState();
        }
    }
}

void ToggleInfHPSwitch()
{
    if (!g_bInfHPSwitchOn) // 关闭状态，要打开
    {
        if (RenameInfHPFile(TRUE))
        {
            g_bInfHPSwitchOn = TRUE;
            if (g_hCheckInfHPKG)
            {
                Button_SetCheck(g_hCheckInfHPKG, BST_CHECKED);
                SetWindowText(g_hCheckInfHPKG, L"已打开");
            }
            SaveInfHPState();
        }
    }
    else // 打开状态，要关闭
    {
        if (RenameInfHPFile(FALSE))
        {
            g_bInfHPSwitchOn = FALSE;
            if (g_hCheckInfHPKG)
            {
                Button_SetCheck(g_hCheckInfHPKG, BST_UNCHECKED);
                SetWindowText(g_hCheckInfHPKG, L"已关闭");
            }
            SaveInfHPState();
        }
    }
}

void TriggerGunshi()
{
    if (RenameGunshiFile())
    {
        FlashWindow(g_hWndMain, TRUE);
    }
}

// 快捷键切换函数
void ToggleAtkBaseWithHotkey()
{
    ToggleAtkBaseSwitch();
    FlashWindow(g_hWndMain, TRUE);
}

void ToggleMaxHPWithHotkey()
{
    ToggleMaxHPSwitch();
    FlashWindow(g_hWndMain, TRUE);
}

void ToggleSzGroupWithHotkey()
{
    ToggleSzGroupSwitch();
    FlashWindow(g_hWndMain, TRUE);
}

void ToggleInfHPWithHotkey()
{
    ToggleInfHPSwitch();
    FlashWindow(g_hWndMain, TRUE);
}

void TriggerGunshiWithHotkey()
{
    // 执行棍势功能
    TriggerGunshi();

    // 同时执行血量设置功能
    SetXueliangFunction();

    // 保持原来的窗口闪烁
    FlashWindow(g_hWndMain, TRUE);
}

// 新功能快捷键函数
void ToggleNewFeatureWithHotkey()
{
    TriggerNewFeature();
    FlashWindow(g_hWndMain, TRUE);
}

void TriggerNewFeature()
{
    SimulateF5();
    FlashWindow(g_hWndMain, TRUE);
}

// 快捷键输入对话框处理函数
INT_PTR CALLBACK HotkeyInputDlgProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    static HWND hKeyDisplay = NULL;
    static UINT tempVkHotkey = 0;
    static UINT tempModifiers = 0;
    static HHOOK hKeyboardHook = NULL;
    static BOOL bCtrlPressed = FALSE;
    static BOOL bShiftPressed = FALSE;
    static BOOL bAltPressed = FALSE;
    static int nHotkeyType = 0; // 0: atkbase, 1: maxhp, 2: szgroup, 3: infhp, 4: gunshi, 5: newfeature

    auto CheckModConflict = [](UINT modifiers, UINT vkCode) -> BOOL
        {
            // 检查F5
            if (vkCode == VK_F5 && modifiers == 0)
                return TRUE;

            // 检查Ctrl+F1
            if (vkCode == VK_F1 && modifiers == MOD_CONTROL)
                return TRUE;

            // 检查Ctrl+F2
            if (vkCode == VK_F2 && modifiers == MOD_CONTROL)
                return TRUE;

            // 检查Ctrl+F10
            if (vkCode == VK_F10 && modifiers == MOD_CONTROL)
                return TRUE;

            // 检查Ctrl+F11
            if (vkCode == VK_F11 && modifiers == MOD_CONTROL)
                return TRUE;

            // 检查Ctrl+F12
            if (vkCode == VK_F12 && modifiers == MOD_CONTROL)
                return TRUE;

            return FALSE;
        };

    auto KeyboardHookProc = [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT
        {
            if (nCode == HC_ACTION)
            {
                KBDLLHOOKSTRUCT* pKbStruct = (KBDLLHOOKSTRUCT*)lParam;
                HWND hwndDlg = FindWindow(NULL, L"设置快捷键");
                if (!hwndDlg) return CallNextHookEx(NULL, nCode, wParam, lParam);
                PostMessage(hwndDlg, WM_USER + 100, wParam, pKbStruct->vkCode);
            }
            return CallNextHookEx(NULL, nCode, wParam, lParam);
        };

    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        // 设置窗口标题，确保单实例检查能够找到
        SetWindowText(hwndDlg, L"小风灵（作者：尖奕）");

        // 获取恢复默认按钮句柄
        g_hBtnResetAtkBase = GetDlgItem(hwndDlg, IDC_BTN_RESET_ATKBASE);
        g_hBtnResetMaxHP = GetDlgItem(hwndDlg, IDC_BTN_RESET_MAXHP);
        g_hBtnResetSzGroup = GetDlgItem(hwndDlg, IDC_BTN_RESET_SZGROUP);
        g_hBtnResetInfHP = GetDlgItem(hwndDlg, IDC_BTN_RESET_INFHP);
        g_hBtnResetGunshi = GetDlgItem(hwndDlg, IDC_BTN_RESET_GUNSHI);
        g_hBtnResetNewFeature = GetDlgItem(hwndDlg, IDC_BTN_RESET_NEWFEATURE);

        // 1. 暂停主程序快捷键监测
        UnregisterAllHotkeys();

        // 2. 设置标志阻止快捷键处理
        g_bHotkeyDialogActive = TRUE;
        g_bHotkeyProcessingBlocked = TRUE;

        // 3. 禁用主窗口，防止任何用户交互
        EnableWindow(g_hWndMain, FALSE);

        // 4. 清空主窗口的消息队列，移除所有未处理的WM_HOTKEY消息
        // 这是一个额外的安全措施
        MSG msg;
        while (PeekMessage(&msg, g_hWndMain, WM_HOTKEY, WM_HOTKEY, PM_REMOVE))
        {
            // 移除所有WM_HOTKEY消息
        }

        nHotkeyType = (int)lParam; // 传递的热键类型
        SetWindowText(hwndDlg, L"设置快捷键");
        hKeyDisplay = GetDlgItem(hwndDlg, IDC_KEY_DISPLAY);

        // 居中显示
        RECT rcMain, rcDlg;
        GetWindowRect(g_hWndMain, &rcMain);
        GetWindowRect(hwndDlg, &rcDlg);
        int x = rcMain.left + (rcMain.right - rcMain.left - (rcDlg.right - rcDlg.left)) / 2;
        int y = rcMain.top + (rcMain.bottom - rcMain.top - (rcDlg.bottom - rcDlg.top)) / 2;

        SetWindowLong(hwndDlg, GWL_EXSTYLE, GetWindowLong(hwndDlg, GWL_EXSTYLE) | WS_EX_LAYERED);
        SetLayeredWindowAttributes(hwndDlg, 0, 220, LWA_ALPHA);
        SetWindowPos(hwndDlg, NULL, x, y, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_SHOWWINDOW);

        // 根据热键类型设置提示文本
        const wchar_t* promptText = L"请按下新的快捷键组合...\n(按ESC取消，按回车确认)";
        SetWindowText(hKeyDisplay, promptText);

        // 重置临时变量
        tempVkHotkey = 0;
        tempModifiers = 0;
        bCtrlPressed = FALSE;
        bShiftPressed = FALSE;
        bAltPressed = FALSE;

        // 安装键盘钩子
        hKeyboardHook = SetWindowsHookEx(WH_KEYBOARD_LL, (HOOKPROC)KeyboardHookProc, GetModuleHandle(NULL), 0);

        // 设置焦点
        SetForegroundWindow(hwndDlg);
        SetActiveWindow(hwndDlg);
        SetFocus(hwndDlg);
        BringWindowToTop(hwndDlg);

        // 创建定时器检查焦点
        SetTimer(hwndDlg, 1, 100, NULL);
        return TRUE;
    }

    case WM_USER + 100:  // 来自键盘钩子的自定义消息
    {
        WPARAM msgType = wParam;
        UINT vkCode = (UINT)lParam;

        if (msgType == WM_KEYDOWN)
        {
            if (vkCode == VK_ESCAPE)
            {
                KillTimer(hwndDlg, 1);
                if (hKeyboardHook)
                {
                    UnhookWindowsHookEx(hKeyboardHook);
                    hKeyboardHook = NULL;
                }
                EndDialog(hwndDlg, 0);
                return TRUE;
            }

            if (vkCode == VK_RETURN)
            {
                if (tempVkHotkey != 0)
                {
                    // 第一步：检查是否与数显MOD默认快捷键冲突
                    if (CheckModConflict(tempModifiers, tempVkHotkey))
                    {
                        wchar_t msg[512] = { 0 };
                        wchar_t hotkeyName[256] = { 0 };

                        if (tempModifiers & MOD_CONTROL) wcscat_s(hotkeyName, 256, L"Ctrl+");
                        if (tempModifiers & MOD_SHIFT) wcscat_s(hotkeyName, 256, L"Shift+");
                        if (tempModifiers & MOD_ALT) wcscat_s(hotkeyName, 256, L"Alt+");

                        const wchar_t* keyName = GetKeyName(tempVkHotkey);
                        if (keyName) wcscat_s(hotkeyName, 256, keyName);

                        wsprintf(msg, L"快捷键 %s 与数显MOD的默认快捷键冲突！\n\n请重新选择其他快捷键组合。", hotkeyName);

                        SetForegroundWindow(hwndDlg);
                        MessageBox(hwndDlg, msg, L"快捷键冲突", MB_OK | MB_ICONWARNING | MB_TOPMOST);

                        tempVkHotkey = 0;
                        tempModifiers = 0;
                        bCtrlPressed = FALSE;
                        bShiftPressed = FALSE;
                        bAltPressed = FALSE;

                        SetWindowText(hKeyDisplay, L"与数显MOD默认快捷键冲突！\n请重新按下新的快捷键组合...\n(按ESC取消，按回车确认)");

                        return TRUE;
                    }

                    // 第二步：检查是否与程序中的其他快捷键冲突
                    BOOL bConflict = FALSE;
                    wchar_t conflictName[256] = { 0 };

                    // 检查与现有快捷键的冲突
                    if (nHotkeyType != 0 && tempModifiers == g_modifiersAtkBase && tempVkHotkey == g_vkAtkBaseHotkey)
                    {
                        bConflict = TRUE;
                        wcscpy_s(conflictName, L"攻击力");
                    }
                    else if (nHotkeyType != 6 && tempModifiers == g_modifiersXueliang && tempVkHotkey == g_vkXueliangHotkey)  // 添加血量检查
                    {
                        bConflict = TRUE;
                        wcscpy_s(conflictName, L"血量");
                    }
                    else if (nHotkeyType != 1 && tempModifiers == g_modifiersMaxHP && tempVkHotkey == g_vkMaxHPHotkey)
                    {
                        bConflict = TRUE;
                        wcscpy_s(conflictName, L"最大生命值");
                    }
                    else if (nHotkeyType != 2 && tempModifiers == g_modifiersSzGroup && tempVkHotkey == g_vkSzGroupHotkey)
                    {
                        bConflict = TRUE;
                        wcscpy_s(conflictName, L"四属性");
                    }
                    else if (nHotkeyType != 3 && tempModifiers == g_modifiersInfHP && tempVkHotkey == g_vkInfHPHotkey)
                    {
                        bConflict = TRUE;
                        wcscpy_s(conflictName, L"无限生命值");
                    }
                    else if (nHotkeyType != 4 && tempModifiers == g_modifiersGunshi && tempVkHotkey == g_vkGunshiHotkey)
                    {
                        bConflict = TRUE;
                        wcscpy_s(conflictName, L"棍式");
                    }
                    else if (nHotkeyType != 5 && tempModifiers == g_modifiersNewFeature && tempVkHotkey == g_vkNewFeatureHotkey)
                    {
                        bConflict = TRUE;
                        wcscpy_s(conflictName, L"新功能");
                    }

                    if (bConflict)
                    {
                        wchar_t msg[512] = { 0 };
                        wchar_t hotkeyName[256] = { 0 };

                        if (tempModifiers & MOD_CONTROL) wcscat_s(hotkeyName, 256, L"Ctrl+");
                        if (tempModifiers & MOD_SHIFT) wcscat_s(hotkeyName, 256, L"Shift+");
                        if (tempModifiers & MOD_ALT) wcscat_s(hotkeyName, 256, L"Alt+");

                        const wchar_t* keyName = GetKeyName(tempVkHotkey);
                        if (keyName) wcscat_s(hotkeyName, 256, keyName);

                        wsprintf(msg, L"快捷键 %s 与 %s 功能快捷键冲突！\n\n请重新选择其他快捷键组合。", hotkeyName, conflictName);

                        SetForegroundWindow(hwndDlg);
                        MessageBox(hwndDlg, msg, L"快捷键冲突", MB_OK | MB_ICONWARNING | MB_TOPMOST);

                        tempVkHotkey = 0;
                        tempModifiers = 0;
                        bCtrlPressed = FALSE;
                        bShiftPressed = FALSE;
                        bAltPressed = FALSE;

                        SetWindowText(hKeyDisplay, L"与其他功能快捷键冲突！\n请重新按下新的快捷键组合...\n(按ESC取消，按回车确认)");

                        return TRUE;
                    }

                    KillTimer(hwndDlg, 1);
                    if (hKeyboardHook)
                    {
                        UnhookWindowsHookEx(hKeyboardHook);
                        hKeyboardHook = NULL;
                    }

                    // 检查是否与当前快捷键相同
                    if ((nHotkeyType == 0 && tempModifiers == g_modifiersAtkBase && tempVkHotkey == g_vkAtkBaseHotkey) ||
                        (nHotkeyType == 1 && tempModifiers == g_modifiersMaxHP && tempVkHotkey == g_vkMaxHPHotkey) ||
                        (nHotkeyType == 2 && tempModifiers == g_modifiersSzGroup && tempVkHotkey == g_vkSzGroupHotkey) ||
                        (nHotkeyType == 3 && tempModifiers == g_modifiersInfHP && tempVkHotkey == g_vkInfHPHotkey) ||
                        (nHotkeyType == 4 && tempModifiers == g_modifiersGunshi && tempVkHotkey == g_vkGunshiHotkey) ||
                        (nHotkeyType == 5 && tempModifiers == g_modifiersNewFeature && tempVkHotkey == g_vkNewFeatureHotkey) ||
                        (nHotkeyType == 6 && tempModifiers == g_modifiersXueliang && tempVkHotkey == g_vkXueliangHotkey))  // 添加血量
                    {
                        // 与当前快捷键相同，不需要更改
                        EndDialog(hwndDlg, 1);
                        return TRUE;
                    }

                    // 保存旧的快捷键设置
                    UINT oldVk = 0, oldMod = 0;
                    BOOL* pRegistered = NULL;
                    UINT hotkeyId = HOTKEY_ID_ATKBASE + nHotkeyType;

                    // 根据热键类型设置变量
                    if (nHotkeyType == 0)
                    {
                        oldVk = g_vkAtkBaseHotkey;
                        oldMod = g_modifiersAtkBase;
                        pRegistered = &g_bAtkBaseHotkeyRegistered;
                    }
                    else if (nHotkeyType == 1)
                    {
                        oldVk = g_vkMaxHPHotkey;
                        oldMod = g_modifiersMaxHP;
                        pRegistered = &g_bMaxHPHotkeyRegistered;
                    }
                    else if (nHotkeyType == 2)
                    {
                        oldVk = g_vkSzGroupHotkey;
                        oldMod = g_modifiersSzGroup;
                        pRegistered = &g_bSzGroupHotkeyRegistered;
                    }
                    else if (nHotkeyType == 3)
                    {
                        oldVk = g_vkInfHPHotkey;
                        oldMod = g_modifiersInfHP;
                        pRegistered = &g_bInfHPHotkeyRegistered;
                    }
                    else if (nHotkeyType == 4)
                    {
                        oldVk = g_vkGunshiHotkey;
                        oldMod = g_modifiersGunshi;
                        pRegistered = &g_bGunshiHotkeyRegistered;
                    }
                    else if (nHotkeyType == 5)  // 新功能
                    {
                        oldVk = g_vkNewFeatureHotkey;
                        oldMod = g_modifiersNewFeature;
                        pRegistered = &g_bNewFeatureHotkeyRegistered;
                    }
                    else if (nHotkeyType == 6)  // 血量
                    {
                        oldVk = g_vkXueliangHotkey;
                        oldMod = g_modifiersXueliang;
                        pRegistered = &g_bXueliangHotkeyRegistered;
                    }

                    // =========== 关键修改开始：彻底注销旧快捷键 ===========
                    // 1. 注销当前功能的所有可能快捷键（多次尝试确保彻底）
                    if (pRegistered && *pRegistered)
                    {
                        for (int i = 0; i < 3; i++)
                        {
                            UnregisterHotKey(g_hWndMain, hotkeyId);
                        }
                        *pRegistered = FALSE;
                    }

                    // 2. 清除可能残留的热键消息
                    MSG msg;
                    while (PeekMessage(&msg, g_hWndMain, WM_HOTKEY, WM_HOTKEY, PM_REMOVE))
                    {
                        // 移除所有热键消息
                    }

                    // 3. 等待一小段时间，确保系统完成注销
                    Sleep(50);
                    // =========== 关键修改结束 ===========

                    // 尝试注册新的快捷键（带重试机制）
                    BOOL bSuccess = FALSE;
                    for (int retry = 0; retry < 3; retry++)
                    {
                        if (RegisterHotKey(g_hWndMain, hotkeyId, tempModifiers, tempVkHotkey))
                        {
                            bSuccess = TRUE;
                            break;
                        }
                        Sleep(50);  // 等待后重试
                    }

                    if (bSuccess)
                    {
                        // 更新全局变量
                        if (nHotkeyType == 0)
                        {
                            g_vkAtkBaseHotkey = tempVkHotkey;
                            g_modifiersAtkBase = tempModifiers;
                            g_bAtkBaseHotkeyRegistered = TRUE;
                        }
                        else if (nHotkeyType == 1)
                        {
                            g_vkMaxHPHotkey = tempVkHotkey;
                            g_modifiersMaxHP = tempModifiers;
                            g_bMaxHPHotkeyRegistered = TRUE;
                        }
                        else if (nHotkeyType == 2)
                        {
                            g_vkSzGroupHotkey = tempVkHotkey;
                            g_modifiersSzGroup = tempModifiers;
                            g_bSzGroupHotkeyRegistered = TRUE;
                        }
                        else if (nHotkeyType == 3)
                        {
                            g_vkInfHPHotkey = tempVkHotkey;
                            g_modifiersInfHP = tempModifiers;
                            g_bInfHPHotkeyRegistered = TRUE;
                        }
                        else if (nHotkeyType == 4)
                        {
                            g_vkGunshiHotkey = tempVkHotkey;
                            g_modifiersGunshi = tempModifiers;
                            g_bGunshiHotkeyRegistered = TRUE;
                        }
                        else if (nHotkeyType == 5)  // 新功能
                        {
                            g_vkNewFeatureHotkey = tempVkHotkey;
                            g_modifiersNewFeature = tempModifiers;
                            g_bNewFeatureHotkeyRegistered = TRUE;
                        }
                        else if (nHotkeyType == 6)  // 血量
                        {
                            g_vkXueliangHotkey = tempVkHotkey;
                            g_modifiersXueliang = tempModifiers;
                            g_bXueliangHotkeyRegistered = TRUE;
                        }

                        // =========== 添加：重新注册所有快捷键确保状态一致 ===========
                        RegisterAllHotkeys();
                        // =========== 添加结束 ===========

                        // 保存配置并关闭对话框
                        SaveAllHotkeysToConfig();
                        EndDialog(hwndDlg, 1);
                        return TRUE;
                    }
                    else
                    {
                        // 注册失败，恢复原来的快捷键
                        DWORD error = GetLastError();
                        wchar_t errorMsg[256] = { 0 };

                        if (error == ERROR_HOTKEY_ALREADY_REGISTERED)
                        {
                            wchar_t tempBuffer[256] = { 0 };
                            if (tempModifiers & MOD_CONTROL) wcscat_s(tempBuffer, 256, L"Ctrl+");
                            if (tempModifiers & MOD_SHIFT) wcscat_s(tempBuffer, 256, L"Shift+");
                            if (tempModifiers & MOD_ALT) wcscat_s(tempBuffer, 256, L"Alt+");

                            const wchar_t* keyName = GetKeyName(tempVkHotkey);
                            if (keyName) wcscat_s(tempBuffer, 256, keyName);
                            else
                            {
                                wchar_t tempKey[32];
                                wsprintf(tempKey, L"键%d", tempVkHotkey);
                                wcscat_s(tempBuffer, 256, tempKey);
                            }

                            wsprintf(errorMsg, L"快捷键 %s 已被其他程序占用！\n\n请选择其他按键组合。", tempBuffer);
                        }
                        else
                        {
                            wsprintf(errorMsg, L"注册全局快捷键失败！错误代码: %d\n\n请尝试其他按键组合。", error);
                        }

                        // 显示错误并恢复原来的快捷键
                        SetForegroundWindow(hwndDlg);
                        MessageBox(hwndDlg, errorMsg, L"快捷键冲突", MB_OK | MB_ICONWARNING | MB_TOPMOST);

                        // 恢复原来的快捷键
                        if (oldVk != 0)
                        {
                            // 先清理
                            UnregisterHotKey(g_hWndMain, hotkeyId);

                            // 尝试恢复注册
                            if (RegisterHotKey(g_hWndMain, hotkeyId, oldMod, oldVk))
                            {
                                *pRegistered = TRUE;
                            }
                        }

                        // 重置对话框状态
                        tempVkHotkey = 0;
                        tempModifiers = 0;
                        bCtrlPressed = FALSE;
                        bShiftPressed = FALSE;
                        bAltPressed = FALSE;
                        SetWindowText(hKeyDisplay, L"请按下新的快捷键组合...\n(按ESC取消，按回车确认)");

                        // 重新安装键盘钩子
                        hKeyboardHook = SetWindowsHookEx(WH_KEYBOARD_LL, (HOOKPROC)KeyboardHookProc, GetModuleHandle(NULL), 0);
                        SetTimer(hwndDlg, 1, 100, NULL);
                        SetForegroundWindow(hwndDlg);
                        SetActiveWindow(hwndDlg);
                        SetFocus(hKeyDisplay);

                        return TRUE;
                    }
                }
                else
                {
                    SetForegroundWindow(hwndDlg);
                    MessageBox(hwndDlg, L"请先按下有效的快捷键组合！", L"提示", MB_OK | MB_ICONINFORMATION | MB_TOPMOST);
                    return TRUE;
                }
            }

            // 更新修饰键状态
            if (vkCode == VK_CONTROL || vkCode == VK_LCONTROL || vkCode == VK_RCONTROL)
            {
                bCtrlPressed = TRUE;
                tempModifiers |= MOD_CONTROL;
            }
            else if (vkCode == VK_SHIFT || vkCode == VK_LSHIFT || vkCode == VK_RSHIFT)
            {
                bShiftPressed = TRUE;
                tempModifiers |= MOD_SHIFT;
            }
            else if (vkCode == VK_MENU || vkCode == VK_LMENU || vkCode == VK_RMENU)
            {
                bAltPressed = TRUE;
                tempModifiers |= MOD_ALT;
            }
            else
            {
                tempVkHotkey = vkCode;
            }

            // 更新显示文本
            wchar_t displayText[512] = { 0 };
            if (tempVkHotkey == 0 && tempModifiers == 0)
            {
                wcscpy_s(displayText, L"请按下新的快捷键组合...\n(按ESC取消，按回车确认)");
            }
            else
            {
                wchar_t modifiersText[128] = { 0 };
                if (bCtrlPressed) wcscat_s(modifiersText, L"Ctrl+");
                if (bShiftPressed) wcscat_s(modifiersText, L"Shift+");
                if (bAltPressed) wcscat_s(modifiersText, L"Alt+");

                if (tempVkHotkey != 0)
                {
                    const wchar_t* name = GetKeyName(tempVkHotkey);
                    if (name)
                    {
                        wsprintf(displayText, L"当前快捷键: %s%s\n\n按回车确认，按ESC取消", modifiersText, name);
                    }
                    else
                    {
                        wsprintf(displayText, L"当前快捷键: %s键%d\n\n按回车确认，按ESC取消", modifiersText, tempVkHotkey);
                    }
                }
                else
                {
                    if (wcslen(modifiersText) > 0)
                    {
                        modifiersText[wcslen(modifiersText) - 1] = L'\0';
                        wsprintf(displayText, L"当前快捷键: %s\n\n按回车确认，按ESC取消", modifiersText);
                    }
                    else
                    {
                        wsprintf(displayText, L"等待按键...\n\n按回车确认，按ESC取消");
                    }
                }
            }

            SetWindowText(hKeyDisplay, displayText);
        }
        else if (msgType == WM_KEYUP)
        {
            if (vkCode == VK_CONTROL || vkCode == VK_LCONTROL || vkCode == VK_RCONTROL)
                bCtrlPressed = FALSE;
            else if (vkCode == VK_SHIFT || vkCode == VK_LSHIFT || vkCode == VK_RSHIFT)
                bShiftPressed = FALSE;
            else if (vkCode == VK_MENU || vkCode == VK_LMENU || vkCode == VK_RMENU)
                bAltPressed = FALSE;
        }
        return TRUE;
    }

    case WM_TIMER:
        if (wParam == 1 && GetForegroundWindow() != hwndDlg)
        {
            SetForegroundWindow(hwndDlg);
            SetActiveWindow(hwndDlg);
            SetFocus(hwndDlg);
        }
        return TRUE;

    case WM_ACTIVATE:
        if (LOWORD(wParam) != WA_INACTIVE)
        {
            SetFocus(hwndDlg);
        }
        return TRUE;

    case WM_CLOSE:
    case WM_DESTROY:
    {
        // =========== 开始添加 ===========
        // 1. 恢复主窗口
        EnableWindow(g_hWndMain, TRUE);

        // 2. 清除阻止标志
        g_bHotkeyProcessingBlocked = FALSE;
        g_bHotkeyDialogActive = FALSE;

        // 3. 重新注册所有快捷键
        RegisterAllHotkeys();

        // 4. 将主窗口带到前台并获取焦点
        SetForegroundWindow(g_hWndMain);
        SetActiveWindow(g_hWndMain);
        SetFocus(g_hWndMain);
        // =========== 添加结束 ===========

        KillTimer(hwndDlg, 1);
        if (hKeyboardHook)
        {
            UnhookWindowsHookEx(hKeyboardHook);
            hKeyboardHook = NULL;
        }
        EndDialog(hwndDlg, 0);
        return TRUE;
    }
    }

    return FALSE;
}

// 注册所有快捷键
BOOL RegisterAllHotkeys()
{
    // 先清理所有可能存在的旧注册
    UnregisterAllHotkeys();

    BOOL bAllSuccess = TRUE;

    // 注册攻击力快捷键
    if (g_vkAtkBaseHotkey != 0)
    {
        if (!RegisterHotKey(g_hWndMain, HOTKEY_ID_ATKBASE, g_modifiersAtkBase, g_vkAtkBaseHotkey))
        {
            g_bAtkBaseHotkeyRegistered = FALSE;
            bAllSuccess = FALSE;

            // 输出调试信息
#ifdef _DEBUG
            wchar_t debugMsg[256];
            wsprintf(debugMsg, L"[调试] 注册攻击力快捷键失败: Mod=%d, Key=%d", g_modifiersAtkBase, g_vkAtkBaseHotkey);
            OutputDebugString(debugMsg);
#endif
        }
        else
        {
            g_bAtkBaseHotkeyRegistered = TRUE;
        }
    }

    // 注册血量快捷键
    if (g_vkXueliangHotkey != 0)
    {
        if (!RegisterHotKey(g_hWndMain, HOTKEY_ID_XUELIANG, g_modifiersXueliang, g_vkXueliangHotkey))
        {
            g_bXueliangHotkeyRegistered = FALSE;
            bAllSuccess = FALSE;
            // 输出调试信息
#ifdef _DEBUG
            wchar_t debugMsg[256];
            wsprintf(debugMsg, L"[调试] 注册攻击力快捷键失败: Mod=%d, Key=%d", g_modifiersXueliang, g_vkXueliangHotkey);
            OutputDebugString(debugMsg);
#endif
        }
        else
        {
            g_bXueliangHotkeyRegistered = TRUE;
        }
    }

    // 注册最大生命值快捷键
    if (g_vkMaxHPHotkey != 0)
    {
        if (!RegisterHotKey(g_hWndMain, HOTKEY_ID_MAXHP, g_modifiersMaxHP, g_vkMaxHPHotkey))
        {
            g_bMaxHPHotkeyRegistered = FALSE;
            bAllSuccess = FALSE;

#ifdef _DEBUG
            wchar_t debugMsg[256];
            wsprintf(debugMsg, L"[调试] 注册最大生命值快捷键失败: Mod=%d, Key=%d", g_modifiersMaxHP, g_vkMaxHPHotkey);
            OutputDebugString(debugMsg);
#endif
        }
        else
        {
            g_bMaxHPHotkeyRegistered = TRUE;
        }
    }

    // 注册四属性组快捷键
    if (g_vkSzGroupHotkey != 0)
    {
        if (!RegisterHotKey(g_hWndMain, HOTKEY_ID_SZGROUP, g_modifiersSzGroup, g_vkSzGroupHotkey))
        {
            g_bSzGroupHotkeyRegistered = FALSE;
            bAllSuccess = FALSE;

#ifdef _DEBUG
            wchar_t debugMsg[256];
            wsprintf(debugMsg, L"[调试] 注册四属性快捷键失败: Mod=%d, Key=%d", g_modifiersSzGroup, g_vkSzGroupHotkey);
            OutputDebugString(debugMsg);
#endif
        }
        else
        {
            g_bSzGroupHotkeyRegistered = TRUE;
        }
    }

    // 注册无限生命值快捷键
    if (g_vkInfHPHotkey != 0)
    {
        if (!RegisterHotKey(g_hWndMain, HOTKEY_ID_INFHP, g_modifiersInfHP, g_vkInfHPHotkey))
        {
            g_bInfHPHotkeyRegistered = FALSE;
            bAllSuccess = FALSE;

#ifdef _DEBUG
            wchar_t debugMsg[256];
            wsprintf(debugMsg, L"[调试] 注册无限生命值快捷键失败: Mod=%d, Key=%d", g_modifiersInfHP, g_vkInfHPHotkey);
            OutputDebugString(debugMsg);
#endif
        }
        else
        {
            g_bInfHPHotkeyRegistered = TRUE;
        }
    }

    // 注册棍式快捷键
    if (g_vkGunshiHotkey != 0)
    {
        if (!RegisterHotKey(g_hWndMain, HOTKEY_ID_GUNSHI, g_modifiersGunshi, g_vkGunshiHotkey))
        {
            g_bGunshiHotkeyRegistered = FALSE;
            bAllSuccess = FALSE;

#ifdef _DEBUG
            wchar_t debugMsg[256];
            wsprintf(debugMsg, L"[调试] 注册棍式快捷键失败: Mod=%d, Key=%d", g_modifiersGunshi, g_vkGunshiHotkey);
            OutputDebugString(debugMsg);
#endif
        }
        else
        {
            g_bGunshiHotkeyRegistered = TRUE;
        }
    }

    // 注册新功能快捷键
    if (g_vkNewFeatureHotkey != 0)
    {
        if (!RegisterHotKey(g_hWndMain, HOTKEY_ID_NEW_FEATURE, g_modifiersNewFeature, g_vkNewFeatureHotkey))
        {
            g_bNewFeatureHotkeyRegistered = FALSE;
            bAllSuccess = FALSE;

#ifdef _DEBUG
            wchar_t debugMsg[256];
            wsprintf(debugMsg, L"[调试] 注册新功能快捷键失败: Mod=%d, Key=%d", g_modifiersNewFeature, g_vkNewFeatureHotkey);
            OutputDebugString(debugMsg);
#endif
        }
        else
        {
            g_bNewFeatureHotkeyRegistered = TRUE;
        }
    }

    return bAllSuccess;
}

// 注销所有快捷键
void UnregisterAllHotkeys()
{
    // 清理攻击力快捷键
    if (g_bAtkBaseHotkeyRegistered)
    {
        // 多次尝试确保彻底注销
        for (int i = 0; i < 3; i++)
        {
            UnregisterHotKey(g_hWndMain, HOTKEY_ID_ATKBASE);
        }
        g_bAtkBaseHotkeyRegistered = FALSE;
    }

    // 清理血量快捷键
    if (g_bXueliangHotkeyRegistered)
    {
        for (int i = 0; i < 3; i++)
        {
            UnregisterHotKey(g_hWndMain, HOTKEY_ID_XUELIANG);
        }
        g_bXueliangHotkeyRegistered = FALSE;
    }

    // 清理最大生命值快捷键
    if (g_bMaxHPHotkeyRegistered)
    {
        for (int i = 0; i < 3; i++)
        {
            UnregisterHotKey(g_hWndMain, HOTKEY_ID_MAXHP);
        }
        g_bMaxHPHotkeyRegistered = FALSE;
    }

    // 清理四属性快捷键
    if (g_bSzGroupHotkeyRegistered)
    {
        for (int i = 0; i < 3; i++)
        {
            UnregisterHotKey(g_hWndMain, HOTKEY_ID_SZGROUP);
        }
        g_bSzGroupHotkeyRegistered = FALSE;
    }

    // 清理无限生命值快捷键
    if (g_bInfHPHotkeyRegistered)
    {
        for (int i = 0; i < 3; i++)
        {
            UnregisterHotKey(g_hWndMain, HOTKEY_ID_INFHP);
        }
        g_bInfHPHotkeyRegistered = FALSE;
    }

    // 清理棍式快捷键
    if (g_bGunshiHotkeyRegistered)
    {
        for (int i = 0; i < 3; i++)
        {
            UnregisterHotKey(g_hWndMain, HOTKEY_ID_GUNSHI);
        }
        g_bGunshiHotkeyRegistered = FALSE;
    }

    // 清理新功能快捷键
    if (g_bNewFeatureHotkeyRegistered)
    {
        for (int i = 0; i < 3; i++)
        {
            UnregisterHotKey(g_hWndMain, HOTKEY_ID_NEW_FEATURE);
        }
        g_bNewFeatureHotkeyRegistered = FALSE;
    }

    // 清除所有残留的热键消息
    MSG msg;
    while (PeekMessage(&msg, g_hWndMain, WM_HOTKEY, WM_HOTKEY, PM_REMOVE))
    {
        // 移除所有热键消息
    }
}

// 保存所有快捷键配置
void SaveAllHotkeysToConfig()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    // 保存_atkBase_快捷键
    wchar_t buffer[20];
    wsprintf(buffer, L"%d", g_vkAtkBaseHotkey);
    WritePrivateProfileString(L"AtkBaseHotkey", L"Key", buffer, iniPath);
    wsprintf(buffer, L"%d", g_modifiersAtkBase);
    WritePrivateProfileString(L"AtkBaseHotkey", L"Modifiers", buffer, iniPath);

    // 保存血量快捷键
    wsprintf(buffer, L"%d", g_vkXueliangHotkey);
    WritePrivateProfileString(L"XueliangHotkey", L"Key", buffer, iniPath);
    wsprintf(buffer, L"%d", g_modifiersXueliang);
    WritePrivateProfileString(L"XueliangHotkey", L"Modifiers", buffer, iniPath);

    // 保存_maxHP_快捷键
    wsprintf(buffer, L"%d", g_vkMaxHPHotkey);
    WritePrivateProfileString(L"MaxHPHotkey", L"Key", buffer, iniPath);
    wsprintf(buffer, L"%d", g_modifiersMaxHP);
    WritePrivateProfileString(L"MaxHPHotkey", L"Modifiers", buffer, iniPath);

    // 保存四属性组快捷键
    wsprintf(buffer, L"%d", g_vkSzGroupHotkey);
    WritePrivateProfileString(L"SzGroupHotkey", L"Key", buffer, iniPath);
    wsprintf(buffer, L"%d", g_modifiersSzGroup);
    WritePrivateProfileString(L"SzGroupHotkey", L"Modifiers", buffer, iniPath);

    // 保存_infHP_快捷键
    wsprintf(buffer, L"%d", g_vkInfHPHotkey);
    WritePrivateProfileString(L"InfHPHotkey", L"Key", buffer, iniPath);
    wsprintf(buffer, L"%d", g_modifiersInfHP);
    WritePrivateProfileString(L"InfHPHotkey", L"Modifiers", buffer, iniPath);

    // 保存_gunshi_快捷键
    wsprintf(buffer, L"%d", g_vkGunshiHotkey);
    WritePrivateProfileString(L"GunshiHotkey", L"Key", buffer, iniPath);
    wsprintf(buffer, L"%d", g_modifiersGunshi);
    WritePrivateProfileString(L"GunshiHotkey", L"Modifiers", buffer, iniPath);

    // 保存新功能快捷键
    wsprintf(buffer, L"%d", g_vkNewFeatureHotkey);
    WritePrivateProfileString(L"NewFeatureHotkey", L"Key", buffer, iniPath);
    wsprintf(buffer, L"%d", g_modifiersNewFeature);
    WritePrivateProfileString(L"NewFeatureHotkey", L"Modifiers", buffer, iniPath);
}

// 加载所有快捷键配置
BOOL LoadAllHotkeysFromConfig()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    // 加载_atkBase_快捷键
    UINT vk = GetPrivateProfileInt(L"AtkBaseHotkey", L"Key", VK_F8, iniPath);
    if (vk > 0 && vk <= 0xFF) g_vkAtkBaseHotkey = vk;
    UINT mod = GetPrivateProfileInt(L"AtkBaseHotkey", L"Modifiers", MOD_CONTROL | MOD_SHIFT, iniPath);
    g_modifiersAtkBase = mod;

    // 加载血量快捷键
    vk = GetPrivateProfileInt(L"XueliangHotkey", L"Key", '9', iniPath);  // 修改：默认值从VK_F9改为'9'
    if (vk > 0 && vk <= 0xFF) g_vkXueliangHotkey = vk;
    mod = GetPrivateProfileInt(L"XueliangHotkey", L"Modifiers", MOD_CONTROL | MOD_SHIFT, iniPath);
    g_modifiersXueliang = mod;

    // 加载_maxHP_快捷键
    vk = GetPrivateProfileInt(L"MaxHPHotkey", L"Key", VK_F10, iniPath);
    if (vk > 0 && vk <= 0xFF) g_vkMaxHPHotkey = vk;
    mod = GetPrivateProfileInt(L"MaxHPHotkey", L"Modifiers", MOD_CONTROL | MOD_SHIFT, iniPath);
    g_modifiersMaxHP = mod;

    // 加载四属性组快捷键
    vk = GetPrivateProfileInt(L"SzGroupHotkey", L"Key", VK_F12, iniPath);
    if (vk > 0 && vk <= 0xFF) g_vkSzGroupHotkey = vk;
    mod = GetPrivateProfileInt(L"SzGroupHotkey", L"Modifiers", MOD_CONTROL | MOD_SHIFT, iniPath);
    g_modifiersSzGroup = mod;

    // 加载_infHP_快捷键
    vk = GetPrivateProfileInt(L"InfHPHotkey", L"Key", VK_F9, iniPath);
    if (vk > 0 && vk <= 0xFF) g_vkInfHPHotkey = vk;
    mod = GetPrivateProfileInt(L"InfHPHotkey", L"Modifiers", MOD_CONTROL | MOD_SHIFT, iniPath);
    g_modifiersInfHP = mod;

    // 加载_gunshi_快捷键
    vk = GetPrivateProfileInt(L"GunshiHotkey", L"Key", VK_F11, iniPath);
    if (vk > 0 && vk <= 0xFF) g_vkGunshiHotkey = vk;
    mod = GetPrivateProfileInt(L"GunshiHotkey", L"Modifiers", MOD_CONTROL | MOD_SHIFT, iniPath);
    g_modifiersGunshi = mod;

    // 加载新功能快捷键
    vk = GetPrivateProfileInt(L"NewFeatureHotkey", L"Key", VK_F7, iniPath);
    if (vk > 0 && vk <= 0xFF) g_vkNewFeatureHotkey = vk;
    mod = GetPrivateProfileInt(L"NewFeatureHotkey", L"Modifiers", MOD_CONTROL | MOD_SHIFT, iniPath);
    g_modifiersNewFeature = mod;

    return TRUE;
}

// 保存所有程序状态
void SaveAllProgramState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    // 保存是否是第一次运行
    WritePrivateProfileString(L"State", L"FirstRun", g_bFirstRun ? L"1" : L"0", iniPath);

    // 保存所有开关状态为关闭状态
    WritePrivateProfileString(L"State", L"AtkBaseSwitch", L"0", iniPath);
    WritePrivateProfileString(L"State", L"MaxHPSwitch", L"0", iniPath);
    WritePrivateProfileString(L"State", L"SzGroupSwitch", L"0", iniPath);
    WritePrivateProfileString(L"State", L"InfHPSwitch", L"0", iniPath);

    // 保存组合框当前文本
    if (g_hComboSaveName)
    {
        wchar_t currentText[256] = { 0 };
        GetWindowText(g_hComboSaveName, currentText, 256);
        WritePrivateProfileString(L"State", L"ComboCurrentText", currentText, iniPath);
    }

    // 调用各个模块的保存函数
    SaveAtkBaseState();
    SaveMaxHPState();
    SaveSzGroupState();
    SaveInfHPState();
    SaveGunshiState();
    SaveNewFeatureState();
}

// 加载所有程序状态
void LoadAllProgramState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    // 加载是否是第一次运行
    UINT firstRun = GetPrivateProfileInt(L"State", L"FirstRun", 1, iniPath);
    g_bFirstRun = (firstRun == 1);

    // 加载组合框当前文本
    GetPrivateProfileString(L"State", L"ComboCurrentText", L"", g_szComboCurrentText, 256, iniPath);

    // 重置所有开关状态为关闭
    g_bAtkBaseSwitchOn = FALSE;
    g_bMaxHPSwitchOn = FALSE;
    g_bSzGroupSwitchOn = FALSE;
    g_bInfHPSwitchOn = FALSE;

    // 调用各个模块的加载函数（只加载数字值，不加载开关状态）
    // 注意：这里不再调用 LoadAtkBaseState() 等加载开关状态的函数
    // 而是直接调用各个模块的数字值加载
}

// _atkBase_状态保存/加载
void SaveAtkBaseState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    WritePrivateProfileString(L"AtkBaseState", L"SwitchOn", g_bAtkBaseSwitchOn ? L"1" : L"0", iniPath);

    if (g_hComboAtkBase)
    {
        wchar_t szNumber[32] = { 0 };
        GetWindowText(g_hComboAtkBase, szNumber, 32);
        if (wcslen(szNumber) > 0)
        {
            WritePrivateProfileString(L"AtkBaseState", L"LastNumber", szNumber, iniPath);
        }
    }
}

void LoadAtkBaseState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    // 不再加载开关状态，始终保持关闭
    // UINT switchOn = GetPrivateProfileInt(L"AtkBaseState", L"SwitchOn", 0, iniPath);
    // g_bAtkBaseSwitchOn = (switchOn == 1);
    // 改为：
    g_bAtkBaseSwitchOn = FALSE;
}

// _maxHP_状态保存/加载
void SaveMaxHPState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    WritePrivateProfileString(L"MaxHPState", L"SwitchOn", g_bMaxHPSwitchOn ? L"1" : L"0", iniPath);

    if (g_hComboMaxHP)
    {
        wchar_t szNumber[32] = { 0 };
        GetWindowText(g_hComboMaxHP, szNumber, 32);
        if (wcslen(szNumber) > 0)
        {
            WritePrivateProfileString(L"MaxHPState", L"LastNumber", szNumber, iniPath);
        }
    }
}

void LoadMaxHPState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    // 不再加载开关状态，始终保持关闭
    //UINT switchOn = GetPrivateProfileInt(L"MaxHPState", L"SwitchOn", 0, iniPath);
    //g_bMaxHPSwitchOn = (switchOn == 1);
    // 改为：
    g_bMaxHPSwitchOn = FALSE;
}

// 四属性组状态保存/加载
void SaveSzGroupState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    WritePrivateProfileString(L"SzGroupState", L"SwitchOn", g_bSzGroupSwitchOn ? L"1" : L"0", iniPath);

    if (g_hComboSzHan)
    {
        wchar_t szNumber[32] = { 0 };
        GetWindowText(g_hComboSzHan, szNumber, 32);
        if (wcslen(szNumber) > 0)
        {
            WritePrivateProfileString(L"SzGroupState", L"LastNumberHan", szNumber, iniPath);
        }
    }

    if (g_hComboSzHuo)
    {
        wchar_t szNumber[32] = { 0 };
        GetWindowText(g_hComboSzHuo, szNumber, 32);
        if (wcslen(szNumber) > 0)
        {
            WritePrivateProfileString(L"SzGroupState", L"LastNumberHuo", szNumber, iniPath);
        }
    }

    if (g_hComboSzDu)
    {
        wchar_t szNumber[32] = { 0 };
        GetWindowText(g_hComboSzDu, szNumber, 32);
        if (wcslen(szNumber) > 0)
        {
            WritePrivateProfileString(L"SzGroupState", L"LastNumberDu", szNumber, iniPath);
        }
    }

    if (g_hComboSzLei)
    {
        wchar_t szNumber[32] = { 0 };
        GetWindowText(g_hComboSzLei, szNumber, 32);
        if (wcslen(szNumber) > 0)
        {
            WritePrivateProfileString(L"SzGroupState", L"LastNumberLei", szNumber, iniPath);
        }
    }
}

void LoadSzGroupState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    // 不再加载开关状态，始终保持关闭
    //UINT switchOn = GetPrivateProfileInt(L"SzGroupState", L"SwitchOn", 0, iniPath);
    //g_bSzGroupSwitchOn = (switchOn == 1);
    // 改为：
    g_bSzGroupSwitchOn = FALSE;
}

// _infHP_状态保存/加载
void SaveInfHPState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    WritePrivateProfileString(L"InfHPState", L"SwitchOn", g_bInfHPSwitchOn ? L"1" : L"0", iniPath);
}

void LoadInfHPState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    // 不再加载开关状态，始终保持关闭
    //UINT switchOn = GetPrivateProfileInt(L"InfHPState", L"SwitchOn", 0, iniPath);
    //g_bInfHPSwitchOn = (switchOn == 1);
    // 改为：
    g_bInfHPSwitchOn = FALSE;
}

// _gunshi_状态保存/加载
void SaveGunshiState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    if (g_hComboGunshi)
    {
        wchar_t szNumber[32] = { 0 };
        GetWindowText(g_hComboGunshi, szNumber, 32);
        if (wcslen(szNumber) > 0)
        {
            WritePrivateProfileString(L"GunshiState", L"LastNumber", szNumber, iniPath);
        }
    }
}

//void LoadGunshiState()
//{
//    wchar_t iniPath[MAX_PATH];
//    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
//    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    // gunshi没有开关状态，只需要加载数字框的值
    // 状态加载在对话框初始化中处理
//}

// 新功能状态保存/加载
void SaveNewFeatureState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    // 新功能没有需要保存的状态
}

void LoadNewFeatureState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    // 新功能没有需要加载的状态
}

// 更新快捷键显示
void UpdateAllHotkeyDisplay()
{
    UpdateAtkBaseHotkeyDisplay();
    UpdateMaxHPHotkeyDisplay();
    UpdateSzGroupHotkeyDisplay();
    UpdateInfHPHotkeyDisplay();
    UpdateGunshiHotkeyDisplay();
    UpdateNewFeatureHotkeyDisplay();
    UpdateXueliangHotkeyDisplay();  // 新增血量
}

void UpdateAtkBaseHotkeyDisplay()
{
    if (g_hEditAtkBaseKJJ)
    {
        wchar_t hotkeyText[256] = { 0 };
        GetHotkeyDisplayName(g_modifiersAtkBase, g_vkAtkBaseHotkey, hotkeyText, 256);
        SetWindowText(g_hEditAtkBaseKJJ, hotkeyText);
    }
}

void UpdateMaxHPHotkeyDisplay()
{
    if (g_hEditMaxHPKJJ)
    {
        wchar_t hotkeyText[256] = { 0 };
        GetHotkeyDisplayName(g_modifiersMaxHP, g_vkMaxHPHotkey, hotkeyText, 256);
        SetWindowText(g_hEditMaxHPKJJ, hotkeyText);
    }
}

void UpdateSzGroupHotkeyDisplay()
{
    if (g_hEditSzGroupKJJ)
    {
        wchar_t hotkeyText[256] = { 0 };
        GetHotkeyDisplayName(g_modifiersSzGroup, g_vkSzGroupHotkey, hotkeyText, 256);
        SetWindowText(g_hEditSzGroupKJJ, hotkeyText);
    }
}

void UpdateInfHPHotkeyDisplay()
{
    if (g_hEditInfHPKJJ)
    {
        wchar_t hotkeyText[256] = { 0 };
        GetHotkeyDisplayName(g_modifiersInfHP, g_vkInfHPHotkey, hotkeyText, 256);
        SetWindowText(g_hEditInfHPKJJ, hotkeyText);
    }
}

void UpdateGunshiHotkeyDisplay()
{
    if (g_hEditGunshiKJJ)
    {
        wchar_t hotkeyText[256] = { 0 };
        GetHotkeyDisplayName(g_modifiersGunshi, g_vkGunshiHotkey, hotkeyText, 256);
        SetWindowText(g_hEditGunshiKJJ, hotkeyText);
    }
}

void UpdateNewFeatureHotkeyDisplay()
{
    if (g_hEditNewFeatureKJJ)
    {
        wchar_t hotkeyText[256] = { 0 };
        GetHotkeyDisplayName(g_modifiersNewFeature, g_vkNewFeatureHotkey, hotkeyText, 256);
        SetWindowText(g_hEditNewFeatureKJJ, hotkeyText);
    }
}

// 程序关闭时重命名文件为默认值
BOOL RenameAllFilesToDefault()
{
    BOOL bAllSuccess = TRUE;

    // ============ 添加调试输出 ============
#ifdef _DEBUG
    wchar_t debugMsg[512];
    wsprintf(debugMsg, L"[调试] 开始执行 RenameAllFilesToDefault()\n开关状态: AtkBase=%d, MaxHP=%d, SzGroup=%d, InfHP=%d",
        g_bAtkBaseSwitchOn, g_bMaxHPSwitchOn, g_bSzGroupSwitchOn, g_bInfHPSwitchOn);
    OutputDebugString(debugMsg);
#endif

    // ============ 1. 攻击力文件 ============
    // 不再检查开关状态，无条件重命名
    if (!RenameSingleFile(L"_atkBase_", L"-1", g_szAtkBaseFileName))
    {
        bAllSuccess = FALSE;
#ifdef _DEBUG
        OutputDebugString(L"[调试] 重命名 _atkBase_ 文件失败");
#endif
    }
    else
    {
#ifdef _DEBUG
        OutputDebugString(L"[调试] 重命名 _atkBase_ 文件成功");
#endif
    }

    // ============ 2. 血上限文件 ============
    if (!RenameSingleFile(L"_maxHP_", L"-1", g_szMaxHPFileName))
    {
        bAllSuccess = FALSE;
#ifdef _DEBUG
        OutputDebugString(L"[调试] 重命名 _maxHP_ 文件失败");
#endif
    }
    else
    {
#ifdef _DEBUG
        OutputDebugString(L"[调试] 重命名 _maxHP_ 文件成功");
#endif
    }

    // ============ 3. 四灾文件组 ============
    if (!RenameSingleFile(L"_szHan_", L"-1", g_szSzHanFileName))
    {
        bAllSuccess = FALSE;
#ifdef _DEBUG
        OutputDebugString(L"[调试] 重命名 _szHan_ 文件失败");
#endif
    }
    else
    {
#ifdef _DEBUG
        OutputDebugString(L"[调试] 重命名 _szHan_ 文件成功");
#endif
    }

    if (!RenameSingleFile(L"_szHuo_", L"-1", g_szSzHuoFileName))
    {
        bAllSuccess = FALSE;
#ifdef _DEBUG
        OutputDebugString(L"[调试] 重命名 _szHuo_ 文件失败");
#endif
    }
    else
    {
#ifdef _DEBUG
        OutputDebugString(L"[调试] 重命名 _szHuo_ 文件成功");
#endif
    }

    if (!RenameSingleFile(L"_szDu_", L"-1", g_szSzDuFileName))
    {
        bAllSuccess = FALSE;
#ifdef _DEBUG
        OutputDebugString(L"[调试] 重命名 _szDu_ 文件失败");
#endif
    }
    else
    {
#ifdef _DEBUG
        OutputDebugString(L"[调试] 重命名 _szDu_ 文件成功");
#endif
    }

    if (!RenameSingleFile(L"_szLei_", L"-1", g_szSzLeiFileName))
    {
        bAllSuccess = FALSE;
#ifdef _DEBUG
        OutputDebugString(L"[调试] 重命名 _szLei_ 文件失败");
#endif
    }
    else
    {
#ifdef _DEBUG
        OutputDebugString(L"[调试] 重命名 _szLei_ 文件成功");
#endif
    }

    // ============ 4. 无限生命文件 ============
    if (!RenameSingleFile(L"_infHP_", L"0", g_szInfHPFileName))
    {
        bAllSuccess = FALSE;
#ifdef _DEBUG
        OutputDebugString(L"[调试] 重命名 _infHP_ 文件失败");
#endif
    }
    else
    {
#ifdef _DEBUG
        OutputDebugString(L"[调试] 重命名 _infHP_ 文件成功");
#endif
    }

    // ============ 5. 棍式文件（保持原样） ============
    // 注意：_gunshi_ 文件不需要重命名，因为它没有开关状态
    // 保持当前数值即可

#ifdef _DEBUG
    OutputDebugString(L"[调试] RenameAllFilesToDefault() 执行完成");
#endif

    return bAllSuccess;
}
BOOL RenameFileToDefault(const wchar_t* prefix, const wchar_t* defaultName)
{
    wchar_t searchPath[MAX_PATH];
    wcscpy_s(searchPath, MAX_PATH, g_szExePath);
    wcscat_s(searchPath, MAX_PATH, prefix);
    wcscat_s(searchPath, MAX_PATH, L"*");

    WIN32_FIND_DATA findData;
    HANDLE hFind = FindFirstFile(searchPath, &findData);

    if (hFind == INVALID_HANDLE_VALUE)
    {
        return FALSE;
    }

    BOOL found = FALSE;
    wchar_t currentFile[MAX_PATH] = { 0 };

    do
    {
        if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
        {
            wcscpy_s(currentFile, MAX_PATH, g_szExePath);
            wcscat_s(currentFile, MAX_PATH, findData.cFileName);
            found = TRUE;
            break;
        }
    } while (FindNextFile(hFind, &findData));

    FindClose(hFind);

    if (!found)
    {
        return FALSE;
    }

    // 构建新的文件名
    wchar_t newPath[MAX_PATH];
    wcscpy_s(newPath, MAX_PATH, g_szExePath);
    wcscat_s(newPath, MAX_PATH, prefix);
    wcscat_s(newPath, MAX_PATH, defaultName);

    // 重命名文件
    if (MoveFile(currentFile, newPath))
    {
        return TRUE;
    }

    return FALSE;
}

// 主对话框处理函数
INT_PTR CALLBACK DialogProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        g_hWndMain = hwndDlg;

        // 获取所有控件句柄
        g_hEditAtkBaseKJJ = GetDlgItem(hwndDlg, IDC_ATK_BASE_KJJ);  // 攻击力快捷键显示框
        g_hCheckAtkBaseKG = GetDlgItem(hwndDlg, IDC_ATK_BASE_KG);   // 攻击力开关按钮
        g_hComboAtkBase = GetDlgItem(hwndDlg, IDC_ATK_BASE_SZ);    // 攻击力数字框

        g_hEditMaxHPKJJ = GetDlgItem(hwndDlg, IDC_MAXHP_KJJ);      // 最大生命值快捷键显示框
        g_hCheckMaxHPKG = GetDlgItem(hwndDlg, IDC_MAXHP_KG);       // 最大生命值开关按钮
        g_hComboMaxHP = GetDlgItem(hwndDlg, IDC_MAXHP_SZ);        // 最大生命值数字框

        g_hEditSzGroupKJJ = GetDlgItem(hwndDlg, IDC_SZGROUP_KJJ);  // 四属性快捷键显示框
        g_hCheckSzGroupKG = GetDlgItem(hwndDlg, IDC_SZGROUP_KG);   // 四属性开关按钮
        g_hComboSzHan = GetDlgItem(hwndDlg, IDC_SZHAN_SZ);        // 寒属性数字框
        g_hComboSzHuo = GetDlgItem(hwndDlg, IDC_SZHUO_SZ);        // 火属性数字框
        g_hComboSzDu = GetDlgItem(hwndDlg, IDC_SZDU_SZ);          // 毒属性数字框
        g_hComboSzLei = GetDlgItem(hwndDlg, IDC_SZLEI_SZ);        // 雷属性数字框

        g_hEditInfHPKJJ = GetDlgItem(hwndDlg, IDC_INFHP_KJJ);      // 无限生命值快捷键显示框
        g_hCheckInfHPKG = GetDlgItem(hwndDlg, IDC_INFHP_KG);       // 无限生命值开关按钮

        g_hEditGunshiKJJ = GetDlgItem(hwndDlg, IDC_GUNSHI_KJJ);    // 棍式快捷键显示框
        g_hBtnGunshi = GetDlgItem(hwndDlg, IDC_GUNSHI_BTN);        // 棍式按钮
        g_hComboGunshi = GetDlgItem(hwndDlg, IDC_GUNSHI_SZ);       // 获取棍势组合框句柄

        // 获取棍势保存和删除按钮句柄
        g_hBtnSaveGunshi = GetDlgItem(hwndDlg, IDC_GUNSHI_SAVE);
        g_hBtnDeleteGunshi = GetDlgItem(hwndDlg, IDC_GUNSHI_DELETE);

        // 获取保存和删除按钮句柄（新增的按钮）
        g_hBtnSaveAtkBase = GetDlgItem(hwndDlg, IDC_ATK_BASE_SAVE);
        g_hBtnDeleteAtkBase = GetDlgItem(hwndDlg, IDC_ATK_BASE_DELETE);
        g_hBtnSaveMaxHP = GetDlgItem(hwndDlg, IDC_MAXHP_SAVE);
        g_hBtnDeleteMaxHP = GetDlgItem(hwndDlg, IDC_MAXHP_DELETE);
        g_hBtnSaveSzHan = GetDlgItem(hwndDlg, IDC_SZHAN_SAVE);
        g_hBtnDeleteSzHan = GetDlgItem(hwndDlg, IDC_SZHAN_DELETE);
        g_hBtnSaveSzHuo = GetDlgItem(hwndDlg, IDC_SZHUO_SAVE);
        g_hBtnDeleteSzHuo = GetDlgItem(hwndDlg, IDC_SZHUO_DELETE);
        g_hBtnSaveSzDu = GetDlgItem(hwndDlg, IDC_SZDU_SAVE);
        g_hBtnDeleteSzDu = GetDlgItem(hwndDlg, IDC_SZDU_DELETE);
        g_hBtnSaveSzLei = GetDlgItem(hwndDlg, IDC_SZLEI_SAVE);
        g_hBtnDeleteSzLei = GetDlgItem(hwndDlg, IDC_SZLEI_DELETE);

        // 获取血量控件句柄
        g_hEditXueliangKJJ = GetDlgItem(hwndDlg, IDC_XUELIANG_KJJ);
        g_hBtnResetXueliang = GetDlgItem(hwndDlg, IDC_BTN_RESET_XUELIANG);
        g_hBtnXueliang = GetDlgItem(hwndDlg, IDC_XUELIANG_BTN);
        g_hComboXueliang = GetDlgItem(hwndDlg, IDC_XUELIANG_SZ);
        g_hBtnAddXueliang = GetDlgItem(hwndDlg, IDC_XUELIANG_ADD);
        g_hBtnDeleteXueliang = GetDlgItem(hwndDlg, IDC_XUELIANG_DELETE);

        // ================ 初始化棍势组合框 ================
        // 确保组合框是可编辑的下拉框
        if (g_hComboGunshi)
        {
            // 设置组合框为下拉式（可编辑）
            LONG style = GetWindowLong(g_hComboGunshi, GWL_STYLE);
            style |= CBS_DROPDOWN;  // 允许编辑
            SetWindowLong(g_hComboGunshi, GWL_STYLE, style);

            // 限制文本长度
            SendMessage(g_hComboGunshi, CB_LIMITTEXT, 10, 0);

            // 初始化组合框内容
            InitGunshiComboBox();

            // 加载保存的状态
            LoadGunshiComboState();

            // 强制设置第一个选项的数值
            SetWindowText(g_hComboGunshi, L"100");

            // 防止文本全选
            PostMessage(g_hComboGunshi, CB_SETEDITSEL, 0, MAKELPARAM(32767, 32767));
        }

        // 加载自定义棍势数值
        LoadCustomGunshiValues();

        // 初始化组合框
        InitGunshiComboBox();

        // 加载棍势组合框的当前状态
        LoadGunshiComboState();

        // ================ 初始化六个新组合框 ================
        // 攻击力组合框
        if (g_hComboAtkBase)
        {
            // 设置组合框为下拉式（允许编辑）
            LONG_PTR style = GetWindowLongPtr(g_hComboAtkBase, GWL_STYLE);
            style |= CBS_DROPDOWN;
            SetWindowLongPtr(g_hComboAtkBase, GWL_STYLE, style);
            SendMessage(g_hComboAtkBase, CB_LIMITTEXT, 10, 0);

            // 加载自定义数值
            LoadCustomAtkBaseValues();

            // 初始化组合框
            InitAtkBaseComboBox();

            // 加载状态
            LoadAtkBaseComboState();

            // 防止文本全选：将光标移动到文本末尾
            PostMessage(g_hComboAtkBase, CB_SETEDITSEL, 0, MAKELPARAM(32767, 32767));
        }

        // ================ 初始化血量组合框 ================
        if (g_hComboXueliang)
        {
            // 设置组合框为下拉式（允许编辑）
            LONG_PTR style = GetWindowLongPtr(g_hComboXueliang, GWL_STYLE);
            style |= CBS_DROPDOWN;
            SetWindowLongPtr(g_hComboXueliang, GWL_STYLE, style);
            SendMessage(g_hComboXueliang, CB_LIMITTEXT, 10, 0);

            // 设置数字限制
            HWND hEdit = FindWindowEx(g_hComboXueliang, NULL, L"Edit", NULL);
            if (hEdit)
            {
                LONG_PTR editStyle = GetWindowLongPtr(hEdit, GWL_STYLE);
                editStyle |= ES_NUMBER;
                SetWindowLongPtr(hEdit, GWL_STYLE, editStyle);
            }

            // 加载自定义数值
            LoadCustomXueliangValues();

            // 初始化组合框内容
            InitXueliangComboBox();

            // 加载状态
            LoadXueliangComboState();

            // 禁用自动完成（如果之前有添加相关代码）
            // SendMessage(g_hComboXueliang, 0x1703, 0, (LPARAM)L"");

            // 防止文本全选
            PostMessage(g_hComboXueliang, CB_SETEDITSEL, 0, MAKELPARAM(32767, 32767));
        }

        // 血上限组合框
        if (g_hComboMaxHP)
        {
            LONG_PTR style = GetWindowLongPtr(g_hComboMaxHP, GWL_STYLE);
            style |= CBS_DROPDOWN;
            SetWindowLongPtr(g_hComboMaxHP, GWL_STYLE, style);
            SendMessage(g_hComboMaxHP, CB_LIMITTEXT, 10, 0);

            LoadCustomMaxHPValues();
            InitMaxHPComboBox();
            LoadMaxHPComboState();

            // 防止文本全选
            PostMessage(g_hComboMaxHP, CB_SETEDITSEL, 0, MAKELPARAM(32767, 32767));
        }

        // 寒属性组合框
        if (g_hComboSzHan)
        {
            LONG_PTR style = GetWindowLongPtr(g_hComboSzHan, GWL_STYLE);
            style |= CBS_DROPDOWN;
            SetWindowLongPtr(g_hComboSzHan, GWL_STYLE, style);
            SendMessage(g_hComboSzHan, CB_LIMITTEXT, 10, 0);

            LoadCustomSzHanValues();
            InitSzHanComboBox();
            LoadSzHanComboState();

            // 防止文本全选
            PostMessage(g_hComboSzHan, CB_SETEDITSEL, 0, MAKELPARAM(32767, 32767));
        }

        // 火属性组合框
        if (g_hComboSzHuo)
        {
            LONG_PTR style = GetWindowLongPtr(g_hComboSzHuo, GWL_STYLE);
            style |= CBS_DROPDOWN;
            SetWindowLongPtr(g_hComboSzHuo, GWL_STYLE, style);
            SendMessage(g_hComboSzHuo, CB_LIMITTEXT, 10, 0);

            LoadCustomSzHuoValues();
            InitSzHuoComboBox();
            LoadSzHuoComboState();

            // 防止文本全选
            PostMessage(g_hComboSzHuo, CB_SETEDITSEL, 0, MAKELPARAM(32767, 32767));
        }

        // 毒属性组合框
        if (g_hComboSzDu)
        {
            LONG_PTR style = GetWindowLongPtr(g_hComboSzDu, GWL_STYLE);
            style |= CBS_DROPDOWN;
            SetWindowLongPtr(g_hComboSzDu, GWL_STYLE, style);
            SendMessage(g_hComboSzDu, CB_LIMITTEXT, 10, 0);

            LoadCustomSzDuValues();
            InitSzDuComboBox();
            LoadSzDuComboState();

            // 防止文本全选
            PostMessage(g_hComboSzDu, CB_SETEDITSEL, 0, MAKELPARAM(32767, 32767));
        }

        // 雷属性组合框
        if (g_hComboSzLei)
        {
            LONG_PTR style = GetWindowLongPtr(g_hComboSzLei, GWL_STYLE);
            style |= CBS_DROPDOWN;
            SetWindowLongPtr(g_hComboSzLei, GWL_STYLE, style);
            SendMessage(g_hComboSzLei, CB_LIMITTEXT, 10, 0);

            LoadCustomSzLeiValues();
            InitSzLeiComboBox();
            LoadSzLeiComboState();

            // 防止文本全选
            PostMessage(g_hComboSzLei, CB_SETEDITSEL, 0, MAKELPARAM(32767, 32767));
        }

        // 攻击力组合框数字限制
        if (g_hComboAtkBase)
        {
            // 获取组合框的编辑框句柄
            HWND hEdit = FindWindowEx(g_hComboAtkBase, NULL, L"Edit", NULL);
            if (hEdit)
            {
                // 设置数字样式
                LONG_PTR style = GetWindowLongPtr(hEdit, GWL_STYLE);
                style |= ES_NUMBER;
                SetWindowLongPtr(hEdit, GWL_STYLE, style);
            }
        }

        // 血上限组合框数字限制
        if (g_hComboMaxHP)
        {
            HWND hEdit = FindWindowEx(g_hComboMaxHP, NULL, L"Edit", NULL);
            if (hEdit)
            {
                LONG_PTR style = GetWindowLongPtr(hEdit, GWL_STYLE);
                style |= ES_NUMBER;
                SetWindowLongPtr(hEdit, GWL_STYLE, style);
            }
        }

        // 棍势组合框数字限制
        if (g_hComboGunshi)
        {
            HWND hEdit = FindWindowEx(g_hComboGunshi, NULL, L"Edit", NULL);
            if (hEdit)
            {
                LONG_PTR style = GetWindowLongPtr(hEdit, GWL_STYLE);
                style |= ES_NUMBER;
                SetWindowLongPtr(hEdit, GWL_STYLE, style);
            }
        }

        // 四灾组合框数字限制
        if (g_hComboSzHan)
        {
            HWND hEdit = FindWindowEx(g_hComboSzHan, NULL, L"Edit", NULL);
            if (hEdit)
            {
                LONG_PTR style = GetWindowLongPtr(hEdit, GWL_STYLE);
                style |= ES_NUMBER;
                SetWindowLongPtr(hEdit, GWL_STYLE, style);
            }
        }

        if (g_hComboSzHuo)
        {
            HWND hEdit = FindWindowEx(g_hComboSzHuo, NULL, L"Edit", NULL);
            if (hEdit)
            {
                LONG_PTR style = GetWindowLongPtr(hEdit, GWL_STYLE);
                style |= ES_NUMBER;
                SetWindowLongPtr(hEdit, GWL_STYLE, style);
            }
        }

        if (g_hComboSzDu)
        {
            HWND hEdit = FindWindowEx(g_hComboSzDu, NULL, L"Edit", NULL);
            if (hEdit)
            {
                LONG_PTR style = GetWindowLongPtr(hEdit, GWL_STYLE);
                style |= ES_NUMBER;
                SetWindowLongPtr(hEdit, GWL_STYLE, style);
            }
        }

        if (g_hComboSzLei)
        {
            HWND hEdit = FindWindowEx(g_hComboSzLei, NULL, L"Edit", NULL);
            if (hEdit)
            {
                LONG_PTR style = GetWindowLongPtr(hEdit, GWL_STYLE);
                style |= ES_NUMBER;
                SetWindowLongPtr(hEdit, GWL_STYLE, style);
            }
        }

        // ================ 新增：获取WebTEXT_EDIT控件句柄 ================
        g_hEditWebText = GetDlgItem(hwndDlg, IDC_WebTEXT_EDIT);

        // ================ 设置WebTEXT_EDIT控件的文本 ================
        if (g_hEditWebText)
        {
            // 设置显示的文本
            const wchar_t* webText = L"黑神话悟空关键数据显示MOD网址：\r\n https://b1.davidingplus.cn/";

            // 设置文本
            SetWindowText(g_hEditWebText, webText);

            // 设置为只读，防止用户修改
            SendMessage(g_hEditWebText, EM_SETREADONLY, TRUE, 0);

            // 设置为单行模式（默认就是单行）
            LONG style = GetWindowLong(g_hEditWebText, GWL_STYLE);
            style |= ES_READONLY;
            SetWindowLong(g_hEditWebText, GWL_STYLE, style);

            // 设置字体（使用对话框字体）
            HFONT hFont = (HFONT)SendMessage(hwndDlg, WM_GETFONT, 0, 0);
            if (hFont)
            {
                SendMessage(g_hEditWebText, WM_SETFONT, (WPARAM)hFont, TRUE);
            }

            // 设置文本颜色（可选，突出显示网址）
            // 需要在WM_CTLCOLOREDIT消息中处理

            // 取消文本选择状态
            SendMessage(g_hEditWebText, EM_SETSEL, 0, 0);

            // 设置提示文本（Tooltip，可选）
            // 可以为控件添加工具提示，当鼠标悬停时显示更多信息
        }

        // 获取新功能控件句柄
        g_hEditNewFeatureKJJ = GetDlgItem(hwndDlg, IDC_NEW_FEATURE_KJJ);  // 新功能快捷键显示框
        g_hBtnNewFeature = GetDlgItem(hwndDlg, IDC_NEW_FEATURE_BTN);      // 新功能按钮

        // 获取保存数值相关控件句柄
        g_hComboSaveName = GetDlgItem(hwndDlg, IDC_COMBO_SAVE_NAME);     // 保存名称组合框
        g_hBtnSaveValues = GetDlgItem(hwndDlg, IDC_BTN_SAVE_VALUES);     // 保存数值按钮
        g_hBtnDeleteValues = GetDlgItem(hwndDlg, IDC_BTN_DELETE_VALUES); // 删除数值按钮

        // ================ 新增：获取字符画显示控件句柄 ================
        g_hAsciiArtDisplay = GetDlgItem(hwndDlg, IDC_ASCII_ART_DISPLAY);

        // ================ 初始化字符画显示 ================
        if (g_hAsciiArtDisplay)
        {
            // 创建适合的字体 - 对于249x301像素显示85x57字符画，使用5像素字体
            g_hAsciiArtFont = CreateFont(
                -5,                      // 5像素高度（负值表示字符高度）
                0,                       // 宽度自动（0表示根据高度自动计算）
                0,                       // 文本倾斜度
                0,                       // 字符倾斜度
                FW_NORMAL,               // 字体粗细
                FALSE,                   // 是否为斜体
                FALSE,                   // 是否有下划线
                FALSE,                   // 是否有删除线
                DEFAULT_CHARSET,         // 字符集
                OUT_DEFAULT_PRECIS,      // 输出精度
                CLIP_DEFAULT_PRECIS,     // 裁剪精度
                NONANTIALIASED_QUALITY,  // 不使用抗锯齿，小字体更清晰
                FIXED_PITCH | FF_MODERN, // 固定宽度字体
                L"Courier New"              // 字体名称
            );

            // 如果Terminal字体不可用，使用备用字体
            if (!g_hAsciiArtFont)
            {
                g_hAsciiArtFont = CreateFont(
                    -5, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                    NONANTIALIASED_QUALITY, FIXED_PITCH | FF_MODERN,
                    L"Terminal"
                );
            }

            // 设置字体
            if (g_hAsciiArtFont)
            {
                SendMessage(g_hAsciiArtDisplay, WM_SETFONT, (WPARAM)g_hAsciiArtFont, TRUE);
            }

            // 构建并设置字符画文本
            wchar_t szArtText[6000] = L""; // 分配足够空间

            for (int i = 0; i < g_nAsciiArtLines; i++)
            {
                wcscat_s(szArtText, 6000, g_szAsciiArt[i]);
                wcscat_s(szArtText, 6000, L"\r\n"); // Windows换行符
            }

            SetWindowText(g_hAsciiArtDisplay, szArtText);
        }

        // 初始化
        InitKeyNameMap();
        LoadAllProgramState();
        LoadAllHotkeysFromConfig();

        // 检查并初始化文件
        if (!CheckAndInitializeAllFiles())
        {
            MessageBox(hwndDlg,
                L"无法找到或创建必要的文件！\n程序将退出。",
                L"错误",
                MB_ICONERROR | MB_OK);
            EndDialog(hwndDlg, 0);
            return TRUE;
        }

        wchar_t iniPath[MAX_PATH];
        wcscpy_s(iniPath, MAX_PATH, g_szExePath);
        wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

        // 初始化_atkBase_控件
        if (g_hComboAtkBase)
        {
            wchar_t lastNumber[32] = { 0 };
            GetPrivateProfileString(L"AtkBaseState", L"LastNumber", L"0", lastNumber, 32, iniPath);
            SetWindowText(g_hComboAtkBase, lastNumber);
            SetWindowLongPtr(g_hComboAtkBase, GWL_STYLE, GetWindowLongPtr(g_hComboAtkBase, GWL_STYLE) | ES_NUMBER);
            SendMessage(g_hComboAtkBase, EM_SETLIMITTEXT, 10, 0);
        }

        if (g_hCheckAtkBaseKG)
        {
            Button_SetCheck(g_hCheckAtkBaseKG, BST_UNCHECKED);
            SetWindowText(g_hCheckAtkBaseKG, L"已关闭");
        }

        // 初始化_maxHP_控件
        if (g_hComboMaxHP)
        {
            wchar_t lastNumber[32] = { 0 };
            // 读取配置文件，如果没有则使用默认值360
            GetPrivateProfileString(L"MaxHPState", L"LastNumber", L"360", lastNumber, 32, iniPath);

            // 如果是第一次运行或值为空，设置为360
            if (wcslen(lastNumber) == 0 || wcscmp(lastNumber, L"0") == 0)
            {
                wcscpy_s(lastNumber, L"360");
                // 保存到配置文件
                WritePrivateProfileString(L"MaxHPState", L"LastNumber", lastNumber, iniPath);
            }

            SetWindowText(g_hComboMaxHP, lastNumber);
            SetWindowLongPtr(g_hComboMaxHP, GWL_STYLE, GetWindowLongPtr(g_hComboMaxHP, GWL_STYLE) | ES_NUMBER);
            SendMessage(g_hComboMaxHP, EM_SETLIMITTEXT, 10, 0);
        }

        if (g_hCheckMaxHPKG)
        {
            Button_SetCheck(g_hCheckMaxHPKG, BST_UNCHECKED);
            SetWindowText(g_hCheckMaxHPKG, L"已关闭");
        }

        // 初始化四属性组控件
        if (g_hComboSzHan)
        {
            wchar_t lastNumber[32] = { 0 };
            GetPrivateProfileString(L"SzGroupState", L"LastNumberHan", L"0", lastNumber, 32, iniPath);
            SetWindowText(g_hComboSzHan, lastNumber);
            SetWindowLongPtr(g_hComboSzHan, GWL_STYLE, GetWindowLongPtr(g_hComboSzHan, GWL_STYLE) | ES_NUMBER);
            SendMessage(g_hComboSzHan, EM_SETLIMITTEXT, 10, 0);
        }

        if (g_hComboSzHuo)
        {
            wchar_t lastNumber[32] = { 0 };
            GetPrivateProfileString(L"SzGroupState", L"LastNumberHuo", L"0", lastNumber, 32, iniPath);
            SetWindowText(g_hComboSzHuo, lastNumber);
            SetWindowLongPtr(g_hComboSzHuo, GWL_STYLE, GetWindowLongPtr(g_hComboSzHuo, GWL_STYLE) | ES_NUMBER);
            SendMessage(g_hComboSzHuo, EM_SETLIMITTEXT, 10, 0);
        }

        if (g_hComboSzDu)
        {
            wchar_t lastNumber[32] = { 0 };
            GetPrivateProfileString(L"SzGroupState", L"LastNumberDu", L"0", lastNumber, 32, iniPath);
            SetWindowText(g_hComboSzDu, lastNumber);
            SetWindowLongPtr(g_hComboSzDu, GWL_STYLE, GetWindowLongPtr(g_hComboSzDu, GWL_STYLE) | ES_NUMBER);
            SendMessage(g_hComboSzDu, EM_SETLIMITTEXT, 10, 0);
        }

        if (g_hComboSzLei)
        {
            wchar_t lastNumber[32] = { 0 };
            GetPrivateProfileString(L"SzGroupState", L"LastNumberLei", L"0", lastNumber, 32, iniPath);
            SetWindowText(g_hComboSzLei, lastNumber);
            SetWindowLongPtr(g_hComboSzLei, GWL_STYLE, GetWindowLongPtr(g_hComboSzLei, GWL_STYLE) | ES_NUMBER);
            SendMessage(g_hComboSzLei, EM_SETLIMITTEXT, 10, 0);
        }

        if (g_hCheckSzGroupKG)
        {
            Button_SetCheck(g_hCheckSzGroupKG, BST_UNCHECKED);
            SetWindowText(g_hCheckSzGroupKG, L"已关闭");
        }

        // 初始化_infHP_控件
        if (g_hCheckInfHPKG)
        {
            Button_SetCheck(g_hCheckInfHPKG, BST_UNCHECKED);
            SetWindowText(g_hCheckInfHPKG, L"已关闭");
        }

        // 初始化_gunshi_控件
        if (g_hBtnGunshi)
        {
            SetWindowText(g_hBtnGunshi, L"");
        }

        if (g_hComboGunshi)
        {
            wchar_t lastNumber[32] = { 0 };
            GetPrivateProfileString(L"GunshiState", L"LastNumber", L"0", lastNumber, 32, iniPath);
            SetWindowText(g_hComboGunshi, lastNumber);
            SetWindowLongPtr(g_hComboGunshi, GWL_STYLE, GetWindowLongPtr(g_hComboGunshi, GWL_STYLE) | ES_NUMBER);
            SendMessage(g_hComboGunshi, EM_SETLIMITTEXT, 10, 0);
        }

        // 初始化新功能控件
        if (g_hBtnNewFeature)
        {
            SetWindowText(g_hBtnNewFeature, L"");
        }

        // 初始化保存数值相关控件
        if (g_hComboSaveName)
        {
            // 设置为可编辑的下拉框
            SetWindowLongPtr(g_hComboSaveName, GWL_STYLE,
                GetWindowLongPtr(g_hComboSaveName, GWL_STYLE) | CBS_DROPDOWN);
            SendMessage(g_hComboSaveName, CB_LIMITTEXT, 255, 0);

            // 加载已保存的名称（包括"默认"选项）
            LoadSavedNamesToCombo();

            // ============ 修改：程序第一次运行时显示"默认" ============
            if (g_bFirstRun)
            {
                // 第一次运行，设置为"默认"
                SetWindowText(g_hComboSaveName, L"默认");

                // 选中"默认"项
                int defaultIndex = (int)SendMessage(g_hComboSaveName, CB_FINDSTRINGEXACT, -1, (LPARAM)L"默认");
                if (defaultIndex != CB_ERR)
                {
                    SendMessage(g_hComboSaveName, CB_SETCURSEL, defaultIndex, 0);
                }

                // 设置全局变量
                wcscpy_s(g_szComboCurrentText, 256, L"默认");

                // 加载默认数值（我们将在下一步实现这个函数）
                LoadDefaultValues();
            }
            else
            {
                // 不是第一次运行，恢复上次的文本
                if (g_szComboCurrentText[0] != L'\0')
                {
                    SetWindowText(g_hComboSaveName, g_szComboCurrentText);

                    // 尝试在列表中找到这个项目，如果有则选中它
                    int index = (int)SendMessage(g_hComboSaveName, CB_FINDSTRINGEXACT, -1, (LPARAM)g_szComboCurrentText);
                    if (index != CB_ERR)
                    {
                        SendMessage(g_hComboSaveName, CB_SETCURSEL, index, 0);

                        // 直接加载数值，不依赖CBN_SELCHANGE事件
                        // 这是关键修复：确保即使事件没有触发，也能加载数值
                        LoadValuesFromConfig(g_szComboCurrentText);

                        // 同时，为了确保一致性，也更新全局变量
                        wcscpy_s(g_szComboCurrentText, 256, g_szComboCurrentText);
                    }
                    else
                    {
                        // 如果没找到，设置为"默认"
                        SetWindowText(g_hComboSaveName, L"默认");
                        int defaultIndex = (int)SendMessage(g_hComboSaveName, CB_FINDSTRINGEXACT, -1, (LPARAM)L"默认");
                        if (defaultIndex != CB_ERR)
                        {
                            SendMessage(g_hComboSaveName, CB_SETCURSEL, defaultIndex, 0);
                        }
                    }
                }
                else
                {
                    // 如果全局变量为空，设置为"默认"
                    SetWindowText(g_hComboSaveName, L"默认");
                    int defaultIndex = (int)SendMessage(g_hComboSaveName, CB_FINDSTRINGEXACT, -1, (LPARAM)L"默认");
                    if (defaultIndex != CB_ERR)
                    {
                        SendMessage(g_hComboSaveName, CB_SETCURSEL, defaultIndex, 0);
                    }
                }
            }
        }

        if (g_hBtnSaveValues)
        {
            SetWindowText(g_hBtnSaveValues, L"保存");
        }

        if (g_hBtnDeleteValues)
        {
            SetWindowText(g_hBtnDeleteValues, L"删除");
        }

        // 更新控件状态
        UpdateSZControlState();
        UpdateMaxHPSZControlState();
        UpdateSzGroupSZControlState();

        // 更新快捷键显示
        UpdateAllHotkeyDisplay();

        // 注册所有快捷键
        if (!RegisterAllHotkeys())
        {
            // 如果注册失败，使用默认值重试
            g_vkAtkBaseHotkey = VK_F8;
            g_modifiersAtkBase = MOD_CONTROL | MOD_SHIFT;
            g_vkXueliangHotkey = '9';
            g_modifiersMaxHP = MOD_CONTROL | MOD_SHIFT;
            g_vkMaxHPHotkey = VK_F10;
            g_modifiersMaxHP = MOD_CONTROL | MOD_SHIFT;
            g_vkSzGroupHotkey = VK_F12;
            g_modifiersSzGroup = MOD_CONTROL | MOD_SHIFT;
            g_vkInfHPHotkey = VK_F9;
            g_modifiersInfHP = MOD_CONTROL | MOD_SHIFT;
            g_vkGunshiHotkey = VK_F11;
            g_modifiersGunshi = MOD_CONTROL | MOD_SHIFT;
            g_vkNewFeatureHotkey = VK_F7;
            g_modifiersNewFeature = MOD_CONTROL | MOD_SHIFT;
            RegisterAllHotkeys();
            SaveAllHotkeysToConfig();
            UpdateAllHotkeyDisplay();
        }
        // 加载光标资源
        g_hHandCursor = LoadCursor(NULL, IDC_HAND);
        g_hArrowCursor = LoadCursor(NULL, IDC_ARROW);

        g_bFirstRun = FALSE;
        return TRUE;
    }

    case WM_HOTKEY:
        // =========== 添加：检查是否阻止快捷键处理 ===========
        if (g_bHotkeyProcessingBlocked)
        {
            return TRUE;  // 直接返回，不处理快捷键
        }

        switch (wParam)
        {
        case HOTKEY_ID_ATKBASE:
            ToggleAtkBaseWithHotkey();
            return TRUE;
        case HOTKEY_ID_XUELIANG:
            TriggerXueliangWithHotkey();
            return TRUE;
        case HOTKEY_ID_MAXHP:
            ToggleMaxHPWithHotkey();
            return TRUE;
        case HOTKEY_ID_SZGROUP:
            ToggleSzGroupWithHotkey();
            return TRUE;
        case HOTKEY_ID_INFHP:
            ToggleInfHPWithHotkey();
            return TRUE;
        case HOTKEY_ID_GUNSHI:
            TriggerGunshiWithHotkey();
            return TRUE;
        case HOTKEY_ID_NEW_FEATURE:
            ToggleNewFeatureWithHotkey();
            return TRUE;
        }
        break;

    case WM_SETCURSOR:
    {
        HWND hWnd = (HWND)wParam;
        UINT nHitTest = LOWORD(lParam);
        UINT uMsg = HIWORD(lParam);

        // 只有在客户端区域且不是最小化状态才处理
        if (nHitTest == HTCLIENT)
        {
            // 获取鼠标下的窗口
            POINT pt;
            GetCursorPos(&pt);
            ScreenToClient(g_hWndMain, &pt);
            HWND hWndUnderCursor = ChildWindowFromPoint(g_hWndMain, pt);

            // 检查鼠标下的窗口是否是我们的快捷键静态文本框
            if (hWndUnderCursor == g_hEditAtkBaseKJJ ||
                hWndUnderCursor == g_hEditMaxHPKJJ ||
                hWndUnderCursor == g_hEditSzGroupKJJ ||
                hWndUnderCursor == g_hEditInfHPKJJ ||
                hWndUnderCursor == g_hEditGunshiKJJ ||
                hWndUnderCursor == g_hEditNewFeatureKJJ ||
                hWndUnderCursor == g_hEditXueliangKJJ)  // 添加血量快捷键
            {
                if (g_hHandCursor)
                {
                    SetCursor(g_hHandCursor);
                    SetWindowLongPtr(g_hWndMain, DWLP_MSGRESULT, TRUE);
                    return TRUE;
                }
            }
        }

        // 其他情况使用默认光标
        break;
    }

    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORSTATIC:
    {
        UINT ctrlId = GetDlgCtrlID((HWND)lParam);
        HDC hdc = (HDC)wParam;

        // _atkBase_数字框
        if (ctrlId == IDC_ATK_BASE_SZ)
        {
            if (g_bAtkBaseSwitchOn)
            {
                SetBkColor(hdc, RGB(200, 200, 200));
                SetTextColor(hdc, RGB(100, 100, 100));
                SetBkMode(hdc, OPAQUE);
                return (INT_PTR)g_hGrayBrush;
            }
            else
            {
                SetBkColor(hdc, RGB(255, 255, 255));
                SetTextColor(hdc, RGB(0, 0, 0));
                SetBkMode(hdc, OPAQUE);
                return (INT_PTR)g_hWhiteBrush;
            }
        }

        // _maxHP_数字框
        else if (ctrlId == IDC_MAXHP_SZ)
        {
            if (g_bMaxHPSwitchOn)
            {
                SetBkColor(hdc, RGB(200, 200, 200));
                SetTextColor(hdc, RGB(100, 100, 100));
                SetBkMode(hdc, OPAQUE);
                return (INT_PTR)g_hGrayBrush;
            }
            else
            {
                SetBkColor(hdc, RGB(255, 255, 255));
                SetTextColor(hdc, RGB(0, 0, 0));
                SetBkMode(hdc, OPAQUE);
                return (INT_PTR)g_hWhiteBrush;
            }
        }

        // 四属性数字框
        else if (ctrlId == IDC_SZHAN_SZ || ctrlId == IDC_SZHUO_SZ ||
            ctrlId == IDC_SZDU_SZ || ctrlId == IDC_SZLEI_SZ)
        {
            if (g_bSzGroupSwitchOn)
            {
                SetBkColor(hdc, RGB(200, 200, 200));
                SetTextColor(hdc, RGB(100, 100, 100));
                SetBkMode(hdc, OPAQUE);
                return (INT_PTR)g_hGrayBrush;
            }
            else
            {
                SetBkColor(hdc, RGB(255, 255, 255));
                SetTextColor(hdc, RGB(0, 0, 0));
                SetBkMode(hdc, OPAQUE);
                return (INT_PTR)g_hWhiteBrush;
            }
        }

        // _gunshi_数字框
        else if (ctrlId == IDC_GUNSHI_SZ)
        {
            // gunshi数字框始终可编辑
            SetBkColor(hdc, RGB(255, 255, 255));
            SetTextColor(hdc, RGB(0, 0, 0));
            SetBkMode(hdc, OPAQUE);
            return (INT_PTR)g_hWhiteBrush;
        }

        return FALSE;
    }

    case WM_DESTROY:
        UnregisterAllHotkeys();
        if (g_hGrayBrush) DeleteObject(g_hGrayBrush);
        if (g_hWhiteBrush) DeleteObject(g_hWhiteBrush);
        if (g_hAsciiArtFont) DeleteObject(g_hAsciiArtFont);  // 清理字体
        // 不需要删除系统光标，只是清理变量
        g_hHandCursor = NULL;
        g_hArrowCursor = NULL;
        break;

    case WM_CTLCOLORDLG:
        return (INT_PTR)GetSysColorBrush(COLOR_BTNFACE);

    case WM_COMMAND:
    {
        int id = LOWORD(wParam);
        int event = HIWORD(wParam);

        // ================ 棍势组合框选择改变事件 ================
        if (id == IDC_GUNSHI_SZ && event == CBN_SELCHANGE)
        {
            if (g_hComboGunshi)
            {
                int sel = (int)SendMessage(g_hComboGunshi, CB_GETCURSEL, 0, 0);
                if (sel != CB_ERR)
                {
                    wchar_t selectedName[256] = { 0 };
                    SendMessage(g_hComboGunshi, CB_GETLBTEXT, sel, (LPARAM)selectedName);

                    // 检查是否是默认选项
                    for (int i = 0; i < g_nDefaultGunshiOptions; i++)
                    {
                        if (wcscmp(selectedName, g_defaultGunshiOptions[i].name) == 0)
                        {
                            // 是默认选项，显示对应的数值
                            wchar_t numStr[32];
                            wsprintf(numStr, L"%d", g_defaultGunshiOptions[i].value);
                            SetWindowText(g_hComboGunshi, numStr);
                            break;
                        }
                    }
                    // 自定义数值直接显示数值本身，无需修改

                    // 保存当前状态
                    SaveGunshiComboState();
                }
            }
            return TRUE;
        }

        // ================ 棍势保存按钮点击 ================
        else if (id == IDC_GUNSHI_SAVE && event == BN_CLICKED)
        {
            if (g_hComboGunshi)
            {
                wchar_t currentText[256] = { 0 };
                GetWindowText(g_hComboGunshi, currentText, 256);

                // 检查是否为空
                if (wcslen(currentText) == 0)
                {
                    MessageBox(g_hWndMain,
                        L"请输入要保存的数值",
                        L"提示",
                        MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否为有效数字
                wchar_t* endPtr;
                long value = wcstol(currentText, &endPtr, 10);
                if (endPtr == currentText || *endPtr != L'\0')
                {
                    MessageBox(g_hWndMain,
                        L"请输入有效的数字",  // 修改：从"正数"改为"数字"
                        L"提示",
                        MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }
                if (value < 0 || value > 108000)  // 修改：增加上限检查
                {
                    MessageBox(g_hWndMain,
                        L"请输入0-108000之间的数字",
                        L"提示",
                        MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否已经是默认值
                BOOL isDefault = FALSE;
                for (int i = 0; i < g_nDefaultGunshiOptions; i++)
                {
                    if (value == g_defaultGunshiOptions[i].value)
                    {
                        isDefault = TRUE;
                        break;
                    }
                }

                if (isDefault)
                {
                    MessageBox(g_hWndMain,
                        L"该数值是默认值，请从下拉列表中选择对应的名称",
                        L"提示",
                        MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否已存在（在调用AddCustomGunshiValue之前检查）
                BOOL alreadyExists = FALSE;
                for (const auto& existing : g_customGunshiValues)
                {
                    if (existing == currentText)
                    {
                        alreadyExists = TRUE;
                        break;
                    }
                }

                if (alreadyExists)
                {
                    MessageBox(g_hWndMain,
                        L"该数值已存在",
                        L"提示",
                        MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 保存自定义数值
                AddCustomGunshiValue(currentText);

                MessageBox(g_hWndMain,
                    L"保存成功！",
                    L"提示",
                    MB_OK | MB_ICONINFORMATION);
            }
            return TRUE;
        }

        // ================ 棍势删除按钮点击 ================
        else if (id == IDC_GUNSHI_DELETE && event == BN_CLICKED)
        {
            if (g_hComboGunshi)
            {
                // 获取当前编辑框中的文本
                wchar_t currentText[256] = { 0 };
                GetWindowText(g_hComboGunshi, currentText, 256);

                // 检查是否为空
                if (wcslen(currentText) == 0)
                {
                    MessageBox(g_hWndMain,
                        L"请选择或输入要删除的数值",
                        L"提示",
                        MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否为有效数字
                wchar_t* endPtr;
                long value = wcstol(currentText, &endPtr, 10);
                if (endPtr == currentText || *endPtr != L'\0')
                {
                    MessageBox(g_hWndMain,
                        L"请输入有效的数字",
                        L"提示",
                        MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否为默认值
                BOOL isDefault = FALSE;
                for (int i = 0; i < g_nDefaultGunshiOptions; i++)
                {
                    if (value == g_defaultGunshiOptions[i].value)
                    {
                        isDefault = TRUE;
                        break;
                    }
                }

                if (isDefault)
                {
                    MessageBox(g_hWndMain,
                        L"不能删除默认选项",
                        L"提示",
                        MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否存在于自定义数值列表中
                std::wstring valueToDelete = currentText;
                BOOL foundInCustom = FALSE;
                for (const auto& customValue : g_customGunshiValues)
                {
                    if (customValue == valueToDelete)
                    {
                        foundInCustom = TRUE;
                        break;
                    }
                }

                if (!foundInCustom)
                {
                    MessageBox(g_hWndMain,
                        L"该数值不存在于自定义列表中",
                        L"提示",
                        MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 确认删除
                wchar_t message[512];
                wsprintf(message, L"确定要删除数值 %s 吗？", currentText);

                int result = MessageBox(g_hWndMain,
                    message,
                    L"确认删除",
                    MB_YESNO | MB_ICONQUESTION);

                if (result == IDYES)
                {
                    // 从自定义列表中删除
                    for (auto it = g_customGunshiValues.begin(); it != g_customGunshiValues.end(); ++it)
                    {
                        if (*it == valueToDelete)
                        {
                            g_customGunshiValues.erase(it);
                            SaveCustomGunshiValues();
                            break;
                        }
                    }

                    // 重新初始化组合框
                    InitGunshiComboBox();

                    // 将组合框设置为空或默认值
                    SetWindowText(g_hComboGunshi, L"");

                    MessageBox(g_hWndMain,
                        L"删除成功！",
                        L"提示",
                        MB_OK | MB_ICONINFORMATION);
                }
            }
            return TRUE;
        }

        // ================ 攻击力保存按钮点击 ================
        else if (id == IDC_ATK_BASE_SAVE && event == BN_CLICKED)
        {
            if (g_hComboAtkBase)
            {
                wchar_t currentText[256] = { 0 };
                GetWindowText(g_hComboAtkBase, currentText, 256);
                if (wcslen(currentText) == 0)
                {
                    MessageBox(g_hWndMain, L"请输入要保存的数值", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }
                wchar_t* endPtr;
                long value = wcstol(currentText, &endPtr, 10);
                if (endPtr == currentText || *endPtr != L'\0')
                {
                    MessageBox(g_hWndMain, L"请输入有效的数字", L"提示", MB_OK | MB_ICONINFORMATION);  // 修改：从"正数"改为"数字"
                    return TRUE;
                }
                if (value < 0 || value > 108000)  // 修改：增加上限检查
                {
                    MessageBox(g_hWndMain, L"请输入0-108000之间的数字", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }
                BOOL isDefault = FALSE;
                for (int i = 0; i < g_nDefaultAtkBaseOptions; i++)
                {
                    if (value == g_defaultAtkBaseOptions[i].value)
                    {
                        isDefault = TRUE;
                        break;
                    }
                }
                if (isDefault)
                {
                    MessageBox(g_hWndMain, L"该数值是默认值，请从下拉列表中选择", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 新增：检查是否已存在
                BOOL alreadyExists = FALSE;
                for (const auto& existing : g_customAtkBaseValues)
                {
                    if (existing == currentText)
                    {
                        alreadyExists = TRUE;
                        break;
                    }
                }
                if (alreadyExists)
                {
                    MessageBox(g_hWndMain, L"该数值已存在", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                AddCustomAtkBaseValue(currentText);
                MessageBox(g_hWndMain, L"保存成功！", L"提示", MB_OK | MB_ICONINFORMATION);
            }
            return TRUE;
        }

        // ================ 攻击力删除按钮点击 ================
        else if (id == IDC_ATK_BASE_DELETE && event == BN_CLICKED)
        {
            if (g_hComboAtkBase)
            {
                // 获取当前编辑框中的文本
                wchar_t currentText[256] = { 0 };
                GetWindowText(g_hComboAtkBase, currentText, 256);

                // 检查是否为空
                if (wcslen(currentText) == 0)
                {
                    MessageBox(g_hWndMain, L"请选择或输入要删除的数值", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否为有效数字
                wchar_t* endPtr;
                long value = wcstol(currentText, &endPtr, 10);
                if (endPtr == currentText || *endPtr != L'\0')
                {
                    MessageBox(g_hWndMain, L"请输入有效的数字", L"提示", MB_OK | MB_ICONINFORMATION);  // 修改：从"正数"改为"数字"
                    return TRUE;
                }

                // 检查是否为默认值
                BOOL isDefault = FALSE;
                for (int i = 0; i < g_nDefaultAtkBaseOptions; i++)
                {
                    if (value == g_defaultAtkBaseOptions[i].value)
                    {
                        isDefault = TRUE;
                        break;
                    }
                }

                if (isDefault)
                {
                    MessageBox(g_hWndMain, L"不能删除默认选项", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否存在于自定义数值列表中
                std::wstring valueToDelete = currentText;
                BOOL foundInCustom = FALSE;
                for (const auto& customValue : g_customAtkBaseValues)
                {
                    if (customValue == valueToDelete)
                    {
                        foundInCustom = TRUE;
                        break;
                    }
                }

                if (!foundInCustom)
                {
                    MessageBox(g_hWndMain, L"该数值不存在于自定义列表中", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 确认删除
                wchar_t message[512];
                wsprintf(message, L"确定要删除数值 %s 吗？", currentText);

                int result = MessageBox(g_hWndMain,
                    message,
                    L"确认删除",
                    MB_YESNO | MB_ICONQUESTION);

                if (result == IDYES)
                {
                    // 从自定义列表中删除
                    for (auto it = g_customAtkBaseValues.begin(); it != g_customAtkBaseValues.end(); ++it)
                    {
                        if (*it == valueToDelete)
                        {
                            g_customAtkBaseValues.erase(it);
                            SaveCustomAtkBaseValues();
                            break;
                        }
                    }

                    // 重新初始化组合框
                    InitAtkBaseComboBox();

                    // 将组合框设置为空或默认值
                    SetWindowText(g_hComboAtkBase, L"");

                    MessageBox(g_hWndMain, L"删除成功！", L"提示", MB_OK | MB_ICONINFORMATION);
                }
            }
            return TRUE;
        }

        // 血量快捷键文本框点击
        else if (id == IDC_XUELIANG_KJJ && (event == STN_CLICKED || event == STN_DBLCLK))
        {
            HINSTANCE hInstance = (HINSTANCE)GetWindowLongPtr(g_hWndMain, GWLP_HINSTANCE);
            INT_PTR result = DialogBoxParam(hInstance, MAKEINTRESOURCE(IDD_HOTKEY_INPUT_DIALOG),
                g_hWndMain, HotkeyInputDlgProc, 6);  // 6代表血量
            if (result > 0)
            {
                UpdateXueliangHotkeyDisplay();
                SaveAllHotkeysToConfig();
                wchar_t hotkeyName[256];
                GetHotkeyDisplayName(g_modifiersXueliang, g_vkXueliangHotkey, hotkeyName, 256);
                wchar_t msg[512];
                wsprintf(msg, L"血量快捷键已成功设置为: %s", hotkeyName);
                MessageBox(g_hWndMain, msg, L"设置成功", MB_OK | MB_ICONINFORMATION);
            }
            return TRUE;
            }

            // 恢复血量快捷键为默认
        else if (id == IDC_BTN_RESET_XUELIANG && event == BN_CLICKED)
        {
            if (g_bXueliangHotkeyRegistered)
            {
                UnregisterHotKey(g_hWndMain, HOTKEY_ID_XUELIANG);
                g_bXueliangHotkeyRegistered = FALSE;
            }

            g_vkXueliangHotkey = '9';    
            g_modifiersXueliang = MOD_CONTROL | MOD_SHIFT;

            if (RegisterHotKey(g_hWndMain, HOTKEY_ID_XUELIANG, g_modifiersXueliang, g_vkXueliangHotkey))
            {
                g_bXueliangHotkeyRegistered = TRUE;
                UpdateXueliangHotkeyDisplay();
                SaveAllHotkeysToConfig();
                // 修改提示信息
                // MessageBox(g_hWndMain, L"血量快捷键已恢复为默认：Ctrl+Shift+9", L"恢复默认", MB_OK | MB_ICONINFORMATION);
            }
            else
            {
                MessageBox(g_hWndMain, L"恢复默认快捷键失败，可能被其他程序占用。", L"错误", MB_OK | MB_ICONERROR);
            }
            return TRUE;
}

            // 血量按钮点击
        else if (id == IDC_XUELIANG_BTN && event == BN_CLICKED)
        {
            SetXueliangFunction();
            return TRUE;
            }

            // 血量添加按钮点击
        else if (id == IDC_XUELIANG_ADD && event == BN_CLICKED)
        {
            if (g_hComboXueliang)
            {
                wchar_t currentText[256] = { 0 };
                GetWindowText(g_hComboXueliang, currentText, 256);

                if (wcslen(currentText) == 0)
                {
                    MessageBox(g_hWndMain, L"请输入要保存的数值", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否为有效数字
                wchar_t* endPtr;
                long value = wcstol(currentText, &endPtr, 10);
                if (endPtr == currentText || *endPtr != L'\0' || value <= 0)
                {
                    MessageBox(g_hWndMain, L"请输入有效的正数", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否已经是默认值
                BOOL isDefault = FALSE;
                for (int i = 0; i < g_nDefaultXueliangOptions; i++)
                {
                    if (value == g_defaultXueliangOptions[i].value)
                    {
                        isDefault = TRUE;
                        break;
                    }
                }

                if (isDefault)
                {
                    MessageBox(g_hWndMain, L"该数值是默认值，请从下拉列表中选择", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否已存在
                BOOL alreadyExists = FALSE;
                for (const auto& existing : g_customXueliangValues)
                {
                    if (existing == currentText)
                    {
                        alreadyExists = TRUE;
                        break;
                    }
                }

                if (alreadyExists)
                {
                    MessageBox(g_hWndMain, L"该数值已存在", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                AddCustomXueliangValue(currentText);
                MessageBox(g_hWndMain, L"保存成功！", L"提示", MB_OK | MB_ICONINFORMATION);
            }
            return TRUE;
            }

            // 血量删除按钮点击
        else if (id == IDC_XUELIANG_DELETE && event == BN_CLICKED)
        {
            if (g_hComboXueliang)
            {
                // 获取当前编辑框中的文本
                wchar_t currentText[256] = { 0 };
                GetWindowText(g_hComboXueliang, currentText, 256);

                // 检查是否为空
                if (wcslen(currentText) == 0)
                {
                    MessageBox(g_hWndMain, L"请选择或输入要删除的数值", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否为有效数字
                wchar_t* endPtr;
                long value = wcstol(currentText, &endPtr, 10);
                if (endPtr == currentText || *endPtr != L'\0' || value <= 0)
                {
                    MessageBox(g_hWndMain, L"请输入有效的正数", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否为默认值
                BOOL isDefault = FALSE;
                for (int i = 0; i < g_nDefaultXueliangOptions; i++)
                {
                    if (value == g_defaultXueliangOptions[i].value)
                    {
                        isDefault = TRUE;
                        break;
                    }
                }

                if (isDefault)
                {
                    MessageBox(g_hWndMain, L"不能删除默认选项", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否存在于自定义数值列表中
                std::wstring valueToDelete = currentText;
                BOOL foundInCustom = FALSE;
                for (const auto& customValue : g_customXueliangValues)
                {
                    if (customValue == valueToDelete)
                    {
                        foundInCustom = TRUE;
                        break;
                    }
                }

                if (!foundInCustom)
                {
                    MessageBox(g_hWndMain, L"该数值不存在于自定义列表中", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 确认删除
                wchar_t message[512];
                wsprintf(message, L"确定要删除数值 %s 吗？", currentText);

                int result = MessageBox(g_hWndMain,
                    message,
                    L"确认删除",
                    MB_YESNO | MB_ICONQUESTION);

                if (result == IDYES)
                {
                    // 从自定义列表中删除
                    for (auto it = g_customXueliangValues.begin(); it != g_customXueliangValues.end(); ++it)
                    {
                        if (*it == valueToDelete)
                        {
                            g_customXueliangValues.erase(it);
                            SaveCustomXueliangValues();
                            break;
                        }
                    }

                    // 重新初始化组合框
                    InitXueliangComboBox();

                    // 将组合框设置为空或默认值
                    SetWindowText(g_hComboXueliang, L"");

                    MessageBox(g_hWndMain, L"删除成功！", L"提示", MB_OK | MB_ICONINFORMATION);
                }
            }
            return TRUE;
            }

        // ================ 血上限保存按钮点击 ================
        else if (id == IDC_MAXHP_SAVE && event == BN_CLICKED)
        {
            if (g_hComboMaxHP)
            {
                wchar_t currentText[256] = { 0 };
                GetWindowText(g_hComboMaxHP, currentText, 256);
                if (wcslen(currentText) == 0)
                {
                    MessageBox(g_hWndMain, L"请输入要保存的数值", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }
                wchar_t* endPtr;
                long value = wcstol(currentText, &endPtr, 10);
                if (endPtr == currentText || *endPtr != L'\0')
                {
                    MessageBox(g_hWndMain, L"请输入有效的数字", L"提示", MB_OK | MB_ICONINFORMATION);  // 修改：从"正数"改为"数字"
                    return TRUE;
                }
                if (value < 0 || value > 108000)  // 修改：增加上限检查
                {
                    MessageBox(g_hWndMain, L"请输入0-108000之间的数字", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }
                BOOL isDefault = FALSE;
                for (int i = 0; i < g_nDefaultMaxHPOptions; i++)
                {
                    if (value == g_defaultMaxHPOptions[i].value)
                    {
                        isDefault = TRUE;
                        break;
                    }
                }
                if (isDefault)
                {
                    MessageBox(g_hWndMain, L"该数值是默认值，请从下拉列表中选择", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 新增：检查是否已存在
                BOOL alreadyExists = FALSE;
                for (const auto& existing : g_customMaxHPValues)
                {
                    if (existing == currentText)
                    {
                        alreadyExists = TRUE;
                        break;
                    }
                }
                if (alreadyExists)
                {
                    MessageBox(g_hWndMain, L"该数值已存在", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                AddCustomMaxHPValue(currentText);
                MessageBox(g_hWndMain, L"保存成功！", L"提示", MB_OK | MB_ICONINFORMATION);
            }
            return TRUE;
        }

        // ================ 血上限删除按钮点击 ================
        else if (id == IDC_MAXHP_DELETE && event == BN_CLICKED)
        {
            if (g_hComboMaxHP)
            {
                // 获取当前编辑框中的文本
                wchar_t currentText[256] = { 0 };
                GetWindowText(g_hComboMaxHP, currentText, 256);

                // 检查是否为空
                if (wcslen(currentText) == 0)
                {
                    MessageBox(g_hWndMain, L"请选择或输入要删除的数值", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否为有效数字
                wchar_t* endPtr;
                long value = wcstol(currentText, &endPtr, 10);
                if (endPtr == currentText || *endPtr != L'\0')
                {
                    MessageBox(g_hWndMain, L"请输入有效的数字", L"提示", MB_OK | MB_ICONINFORMATION);  // 修改：从"正数"改为"数字"
                    return TRUE;
                }

                // 检查是否为默认值
                BOOL isDefault = FALSE;
                for (int i = 0; i < g_nDefaultMaxHPOptions; i++)
                {
                    if (value == g_defaultMaxHPOptions[i].value)
                    {
                        isDefault = TRUE;
                        break;
                    }
                }

                if (isDefault)
                {
                    MessageBox(g_hWndMain, L"不能删除默认选项", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否存在于自定义数值列表中
                std::wstring valueToDelete = currentText;
                BOOL foundInCustom = FALSE;
                for (const auto& customValue : g_customMaxHPValues)
                {
                    if (customValue == valueToDelete)
                    {
                        foundInCustom = TRUE;
                        break;
                    }
                }

                if (!foundInCustom)
                {
                    MessageBox(g_hWndMain, L"该数值不存在于自定义列表中", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 确认删除
                wchar_t message[512];
                wsprintf(message, L"确定要删除数值 %s 吗？", currentText);

                int result = MessageBox(g_hWndMain,
                    message,
                    L"确认删除",
                    MB_YESNO | MB_ICONQUESTION);

                if (result == IDYES)
                {
                    // 从自定义列表中删除
                    for (auto it = g_customMaxHPValues.begin(); it != g_customMaxHPValues.end(); ++it)
                    {
                        if (*it == valueToDelete)
                        {
                            g_customMaxHPValues.erase(it);
                            SaveCustomMaxHPValues();
                            break;
                        }
                    }

                    // 重新初始化组合框
                    InitMaxHPComboBox();

                    // 将组合框设置为空或默认值
                    SetWindowText(g_hComboMaxHP, L"");

                    MessageBox(g_hWndMain, L"删除成功！", L"提示", MB_OK | MB_ICONINFORMATION);
                }
            }
            return TRUE;
        }

        // ================ 寒属性保存按钮点击 ================
        else if (id == IDC_SZHAN_SAVE && event == BN_CLICKED)
        {
            if (g_hComboSzHan)
            {
                wchar_t currentText[256] = { 0 };
                GetWindowText(g_hComboSzHan, currentText, 256);
                if (wcslen(currentText) == 0)
                {
                    MessageBox(g_hWndMain, L"请输入要保存的数值", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }
                wchar_t* endPtr;
                long value = wcstol(currentText, &endPtr, 10);
                if (endPtr == currentText || *endPtr != L'\0')
                {
                    MessageBox(g_hWndMain, L"请输入有效的数字", L"提示", MB_OK | MB_ICONINFORMATION);  // 修改：从"正数"改为"数字"
                    return TRUE;
                }
                if (value < 0 || value > 108000)  // 修改：增加上限检查
                {
                    MessageBox(g_hWndMain, L"请输入0-108000之间的数字", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }
                BOOL isDefault = FALSE;
                for (int i = 0; i < g_nDefaultSzHanOptions; i++)
                {
                    if (value == g_defaultSzHanOptions[i].value)
                    {
                        isDefault = TRUE;
                        break;
                    }
                }
                if (isDefault)
                {
                    MessageBox(g_hWndMain, L"该数值是默认值，请从下拉列表中选择", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 新增：检查是否已存在
                BOOL alreadyExists = FALSE;
                for (const auto& existing : g_customSzHanValues)
                {
                    if (existing == currentText)
                    {
                        alreadyExists = TRUE;
                        break;
                    }
                }
                if (alreadyExists)
                {
                    MessageBox(g_hWndMain, L"该数值已存在", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                AddCustomSzHanValue(currentText);
                MessageBox(g_hWndMain, L"保存成功！", L"提示", MB_OK | MB_ICONINFORMATION);
            }
            return TRUE;
        }

        // ================ 寒属性删除按钮点击 ================
        else if (id == IDC_SZHAN_DELETE && event == BN_CLICKED)
        {
            if (g_hComboSzHan)
            {
                // 获取当前编辑框中的文本
                wchar_t currentText[256] = { 0 };
                GetWindowText(g_hComboSzHan, currentText, 256);

                // 检查是否为空
                if (wcslen(currentText) == 0)
                {
                    MessageBox(g_hWndMain, L"请选择或输入要删除的数值", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否为有效数字
                wchar_t* endPtr;
                long value = wcstol(currentText, &endPtr, 10);
                if (endPtr == currentText || *endPtr != L'\0')
                {
                    MessageBox(g_hWndMain, L"请输入有效的数字", L"提示", MB_OK | MB_ICONINFORMATION);  // 修改：从"正数"改为"数字"
                    return TRUE;
                }

                // 检查是否为默认值
                BOOL isDefault = FALSE;
                for (int i = 0; i < g_nDefaultSzHanOptions; i++)
                {
                    if (value == g_defaultSzHanOptions[i].value)
                    {
                        isDefault = TRUE;
                        break;
                    }
                }

                if (isDefault)
                {
                    MessageBox(g_hWndMain, L"不能删除默认选项", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否存在于自定义数值列表中
                std::wstring valueToDelete = currentText;
                BOOL foundInCustom = FALSE;
                for (const auto& customValue : g_customSzHanValues)
                {
                    if (customValue == valueToDelete)
                    {
                        foundInCustom = TRUE;
                        break;
                    }
                }

                if (!foundInCustom)
                {
                    MessageBox(g_hWndMain, L"该数值不存在于自定义列表中", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 确认删除
                wchar_t message[512];
                wsprintf(message, L"确定要删除数值 %s 吗？", currentText);

                int result = MessageBox(g_hWndMain,
                    message,
                    L"确认删除",
                    MB_YESNO | MB_ICONQUESTION);

                if (result == IDYES)
                {
                    // 从自定义列表中删除
                    for (auto it = g_customSzHanValues.begin(); it != g_customSzHanValues.end(); ++it)
                    {
                        if (*it == valueToDelete)
                        {
                            g_customSzHanValues.erase(it);
                            SaveCustomSzHanValues();
                            break;
                        }
                    }

                    // 重新初始化组合框
                    InitSzHanComboBox();

                    // 将组合框设置为空或默认值
                    SetWindowText(g_hComboSzHan, L"");

                    MessageBox(g_hWndMain, L"删除成功！", L"提示", MB_OK | MB_ICONINFORMATION);
                }
            }
            return TRUE;
        }

        // ================ 火属性保存按钮点击 ================
        else if (id == IDC_SZHUO_SAVE && event == BN_CLICKED)
        {
            if (g_hComboSzHuo)
            {
                wchar_t currentText[256] = { 0 };
                GetWindowText(g_hComboSzHuo, currentText, 256);
                if (wcslen(currentText) == 0)
                {
                    MessageBox(g_hWndMain, L"请输入要保存的数值", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }
                wchar_t* endPtr;
                long value = wcstol(currentText, &endPtr, 10);
                if (endPtr == currentText || *endPtr != L'\0')
                {
                    MessageBox(g_hWndMain, L"请输入有效的数字", L"提示", MB_OK | MB_ICONINFORMATION);  // 修改：从"正数"改为"数字"
                    return TRUE;
                }
                if (value < 0 || value > 108000)  // 修改：增加上限检查
                {
                    MessageBox(g_hWndMain, L"请输入0-108000之间的数字", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }
                BOOL isDefault = FALSE;
                for (int i = 0; i < g_nDefaultSzHuoOptions; i++)
                {
                    if (value == g_defaultSzHuoOptions[i].value)
                    {
                        isDefault = TRUE;
                        break;
                    }
                }
                if (isDefault)
                {
                    MessageBox(g_hWndMain, L"该数值是默认值，请从下拉列表中选择", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 新增：检查是否已存在
                BOOL alreadyExists = FALSE;
                for (const auto& existing : g_customSzHuoValues)
                {
                    if (existing == currentText)
                    {
                        alreadyExists = TRUE;
                        break;
                    }
                }
                if (alreadyExists)
                {
                    MessageBox(g_hWndMain, L"该数值已存在", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                AddCustomSzHuoValue(currentText);
                MessageBox(g_hWndMain, L"保存成功！", L"提示", MB_OK | MB_ICONINFORMATION);
            }
            return TRUE;
        }

        // ================ 火属性删除按钮点击 ================
        else if (id == IDC_SZHUO_DELETE && event == BN_CLICKED)
        {
            if (g_hComboSzHuo)
            {
                // 获取当前编辑框中的文本
                wchar_t currentText[256] = { 0 };
                GetWindowText(g_hComboSzHuo, currentText, 256);

                // 检查是否为空
                if (wcslen(currentText) == 0)
                {
                    MessageBox(g_hWndMain, L"请选择或输入要删除的数值", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否为有效数字
                wchar_t* endPtr;
                long value = wcstol(currentText, &endPtr, 10);
                if (endPtr == currentText || *endPtr != L'\0')
                {
                    MessageBox(g_hWndMain, L"请输入有效的数字", L"提示", MB_OK | MB_ICONINFORMATION);  // 修改：从"正数"改为"数字"
                    return TRUE;
                }

                // 检查是否为默认值
                BOOL isDefault = FALSE;
                for (int i = 0; i < g_nDefaultSzHuoOptions; i++)
                {
                    if (value == g_defaultSzHuoOptions[i].value)
                    {
                        isDefault = TRUE;
                        break;
                    }
                }

                if (isDefault)
                {
                    MessageBox(g_hWndMain, L"不能删除默认选项", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否存在于自定义数值列表中
                std::wstring valueToDelete = currentText;
                BOOL foundInCustom = FALSE;
                for (const auto& customValue : g_customSzHuoValues)
                {
                    if (customValue == valueToDelete)
                    {
                        foundInCustom = TRUE;
                        break;
                    }
                }

                if (!foundInCustom)
                {
                    MessageBox(g_hWndMain, L"该数值不存在于自定义列表中", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 确认删除
                wchar_t message[512];
                wsprintf(message, L"确定要删除数值 %s 吗？", currentText);

                int result = MessageBox(g_hWndMain,
                    message,
                    L"确认删除",
                    MB_YESNO | MB_ICONQUESTION);

                if (result == IDYES)
                {
                    // 从自定义列表中删除
                    for (auto it = g_customSzHuoValues.begin(); it != g_customSzHuoValues.end(); ++it)
                    {
                        if (*it == valueToDelete)
                        {
                            g_customSzHuoValues.erase(it);
                            SaveCustomSzHuoValues();
                            break;
                        }
                    }

                    // 重新初始化组合框
                    InitSzHuoComboBox();

                    // 将组合框设置为空或默认值
                    SetWindowText(g_hComboSzHuo, L"");

                    MessageBox(g_hWndMain, L"删除成功！", L"提示", MB_OK | MB_ICONINFORMATION);
                }
            }
            return TRUE;
        }

        // ================ 毒属性保存按钮点击 ================
        else if (id == IDC_SZDU_SAVE && event == BN_CLICKED)
        {
            if (g_hComboSzDu)
            {
                wchar_t currentText[256] = { 0 };
                GetWindowText(g_hComboSzDu, currentText, 256);
                if (wcslen(currentText) == 0)
                {
                    MessageBox(g_hWndMain, L"请输入要保存的数值", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }
                wchar_t* endPtr;
                long value = wcstol(currentText, &endPtr, 10);
                if (endPtr == currentText || *endPtr != L'\0')
                {
                    MessageBox(g_hWndMain, L"请输入有效的数字", L"提示", MB_OK | MB_ICONINFORMATION);  // 修改：从"正数"改为"数字"
                    return TRUE;
                }
                if (value < 0 || value > 108000)  // 修改：增加上限检查
                {
                    MessageBox(g_hWndMain, L"请输入0-108000之间的数字", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }
                BOOL isDefault = FALSE;
                for (int i = 0; i < g_nDefaultSzDuOptions; i++)
                {
                    if (value == g_defaultSzDuOptions[i].value)
                    {
                        isDefault = TRUE;
                        break;
                    }
                }
                if (isDefault)
                {
                    MessageBox(g_hWndMain, L"该数值是默认值，请从下拉列表中选择", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 新增：检查是否已存在
                BOOL alreadyExists = FALSE;
                for (const auto& existing : g_customSzDuValues)
                {
                    if (existing == currentText)
                    {
                        alreadyExists = TRUE;
                        break;
                    }
                }
                if (alreadyExists)
                {
                    MessageBox(g_hWndMain, L"该数值已存在", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                AddCustomSzDuValue(currentText);
                MessageBox(g_hWndMain, L"保存成功！", L"提示", MB_OK | MB_ICONINFORMATION);
            }
            return TRUE;
        }

        // ================ 毒属性删除按钮点击 ================
        else if (id == IDC_SZDU_DELETE && event == BN_CLICKED)
        {
            if (g_hComboSzDu)
            {
                // 获取当前编辑框中的文本
                wchar_t currentText[256] = { 0 };
                GetWindowText(g_hComboSzDu, currentText, 256);

                // 检查是否为空
                if (wcslen(currentText) == 0)
                {
                    MessageBox(g_hWndMain, L"请选择或输入要删除的数值", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否为有效数字
                wchar_t* endPtr;
                long value = wcstol(currentText, &endPtr, 10);
                if (endPtr == currentText || *endPtr != L'\0')
                {
                    MessageBox(g_hWndMain, L"请输入有效的数字", L"提示", MB_OK | MB_ICONINFORMATION);  // 修改：从"正数"改为"数字"
                    return TRUE;
                }

                // 检查是否为默认值
                BOOL isDefault = FALSE;
                for (int i = 0; i < g_nDefaultSzDuOptions; i++)
                {
                    if (value == g_defaultSzDuOptions[i].value)
                    {
                        isDefault = TRUE;
                        break;
                    }
                }

                if (isDefault)
                {
                    MessageBox(g_hWndMain, L"不能删除默认选项", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否存在于自定义数值列表中
                std::wstring valueToDelete = currentText;
                BOOL foundInCustom = FALSE;
                for (const auto& customValue : g_customSzDuValues)
                {
                    if (customValue == valueToDelete)
                    {
                        foundInCustom = TRUE;
                        break;
                    }
                }

                if (!foundInCustom)
                {
                    MessageBox(g_hWndMain, L"该数值不存在于自定义列表中", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 确认删除
                wchar_t message[512];
                wsprintf(message, L"确定要删除数值 %s 吗？", currentText);

                int result = MessageBox(g_hWndMain,
                    message,
                    L"确认删除",
                    MB_YESNO | MB_ICONQUESTION);

                if (result == IDYES)
                {
                    // 从自定义列表中删除
                    for (auto it = g_customSzDuValues.begin(); it != g_customSzDuValues.end(); ++it)
                    {
                        if (*it == valueToDelete)
                        {
                            g_customSzDuValues.erase(it);
                            SaveCustomSzDuValues();
                            break;
                        }
                    }

                    // 重新初始化组合框
                    InitSzDuComboBox();

                    // 将组合框设置为空或默认值
                    SetWindowText(g_hComboSzDu, L"");

                    MessageBox(g_hWndMain, L"删除成功！", L"提示", MB_OK | MB_ICONINFORMATION);
                }
            }
            return TRUE;
        }

        // ================ 雷属性保存按钮点击 ================
        else if (id == IDC_SZLEI_SAVE && event == BN_CLICKED)
        {
            if (g_hComboSzLei)
            {
                wchar_t currentText[256] = { 0 };
                GetWindowText(g_hComboSzLei, currentText, 256);
                if (wcslen(currentText) == 0)
                {
                    MessageBox(g_hWndMain, L"请输入要保存的数值", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }
                wchar_t* endPtr;
                long value = wcstol(currentText, &endPtr, 10);
                if (endPtr == currentText || *endPtr != L'\0')
                {
                    MessageBox(g_hWndMain, L"请输入有效的数字", L"提示", MB_OK | MB_ICONINFORMATION);  // 修改：从"正数"改为"数字"
                    return TRUE;
                }
                if (value < 0 || value > 108000)  // 修改：增加上限检查
                {
                    MessageBox(g_hWndMain, L"请输入0-108000之间的数字", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }
                BOOL isDefault = FALSE;
                for (int i = 0; i < g_nDefaultSzLeiOptions; i++)
                {
                    if (value == g_defaultSzLeiOptions[i].value)
                    {
                        isDefault = TRUE;
                        break;
                    }
                }
                if (isDefault)
                {
                    MessageBox(g_hWndMain, L"该数值是默认值，请从下拉列表中选择", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 新增：检查是否已存在
                BOOL alreadyExists = FALSE;
                for (const auto& existing : g_customSzLeiValues)
                {
                    if (existing == currentText)
                    {
                        alreadyExists = TRUE;
                        break;
                    }
                }
                if (alreadyExists)
                {
                    MessageBox(g_hWndMain, L"该数值已存在", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                AddCustomSzLeiValue(currentText);
                MessageBox(g_hWndMain, L"保存成功！", L"提示", MB_OK | MB_ICONINFORMATION);
            }
            return TRUE;
        }

        // ================ 雷属性删除按钮点击 ================
        else if (id == IDC_SZLEI_DELETE && event == BN_CLICKED)
        {
            if (g_hComboSzLei)
            {
                // 获取当前编辑框中的文本
                wchar_t currentText[256] = { 0 };
                GetWindowText(g_hComboSzLei, currentText, 256);

                // 检查是否为空
                if (wcslen(currentText) == 0)
                {
                    MessageBox(g_hWndMain, L"请选择或输入要删除的数值", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否为有效数字
                wchar_t* endPtr;
                long value = wcstol(currentText, &endPtr, 10);
                if (endPtr == currentText || *endPtr != L'\0')
                {
                    MessageBox(g_hWndMain, L"请输入有效的数字", L"提示", MB_OK | MB_ICONINFORMATION);  // 修改：从"正数"改为"数字"
                    return TRUE;
                }

                // 检查是否为默认值
                BOOL isDefault = FALSE;
                for (int i = 0; i < g_nDefaultSzLeiOptions; i++)
                {
                    if (value == g_defaultSzLeiOptions[i].value)
                    {
                        isDefault = TRUE;
                        break;
                    }
                }

                if (isDefault)
                {
                    MessageBox(g_hWndMain, L"不能删除默认选项", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 检查是否存在于自定义数值列表中
                std::wstring valueToDelete = currentText;
                BOOL foundInCustom = FALSE;
                for (const auto& customValue : g_customSzLeiValues)
                {
                    if (customValue == valueToDelete)
                    {
                        foundInCustom = TRUE;
                        break;
                    }
                }

                if (!foundInCustom)
                {
                    MessageBox(g_hWndMain, L"该数值不存在于自定义列表中", L"提示", MB_OK | MB_ICONINFORMATION);
                    return TRUE;
                }

                // 确认删除
                wchar_t message[512];
                wsprintf(message, L"确定要删除数值 %s 吗？", currentText);

                int result = MessageBox(g_hWndMain,
                    message,
                    L"确认删除",
                    MB_YESNO | MB_ICONQUESTION);

                if (result == IDYES)
                {
                    // 从自定义列表中删除
                    for (auto it = g_customSzLeiValues.begin(); it != g_customSzLeiValues.end(); ++it)
                    {
                        if (*it == valueToDelete)
                        {
                            g_customSzLeiValues.erase(it);
                            SaveCustomSzLeiValues();
                            break;
                        }
                    }

                    // 重新初始化组合框
                    InitSzLeiComboBox();

                    // 将组合框设置为空或默认值
                    SetWindowText(g_hComboSzLei, L"");

                    MessageBox(g_hWndMain, L"删除成功！", L"提示", MB_OK | MB_ICONINFORMATION);
                }
            }
            return TRUE;
        }

        // ================ 新增：处理菜单命令 ================
        // event为0表示是菜单命令
        if (event == 0)
        {
            switch (id)
            {
            case ID_HELP_USAGE:
                OnHelpUsage(hwndDlg);
                return TRUE;

            case ID_HELP_ABOUT:
                OnHelpAbout(hwndDlg);
                return TRUE;
            }
        }

        // _atkBase_快捷键文本框点击
        if (id == IDC_ATK_BASE_KJJ && (event == STN_CLICKED || event == STN_DBLCLK))
        {
            HINSTANCE hInstance = (HINSTANCE)GetWindowLongPtr(g_hWndMain, GWLP_HINSTANCE);
            INT_PTR result = DialogBoxParam(hInstance, MAKEINTRESOURCE(IDD_HOTKEY_INPUT_DIALOG),
                g_hWndMain, HotkeyInputDlgProc, 0);
            if (result > 0)
            {
                UpdateAtkBaseHotkeyDisplay();
                SaveAllHotkeysToConfig();
                wchar_t hotkeyName[256];
                GetHotkeyDisplayName(g_modifiersAtkBase, g_vkAtkBaseHotkey, hotkeyName, 256);
                wchar_t msg[512];
                wsprintf(msg, L"攻击力快捷键已成功设置为: %s", hotkeyName);
                MessageBox(g_hWndMain, msg, L"设置成功", MB_OK | MB_ICONINFORMATION);
            }
            return TRUE;
        }

        // _maxHP_快捷键文本框点击
        else if (id == IDC_MAXHP_KJJ && (event == STN_CLICKED || event == STN_DBLCLK))
        {
            HINSTANCE hInstance = (HINSTANCE)GetWindowLongPtr(g_hWndMain, GWLP_HINSTANCE);
            INT_PTR result = DialogBoxParam(hInstance, MAKEINTRESOURCE(IDD_HOTKEY_INPUT_DIALOG),
                g_hWndMain, HotkeyInputDlgProc, 1);
            if (result > 0)
            {
                UpdateMaxHPHotkeyDisplay();
                SaveAllHotkeysToConfig();
                wchar_t hotkeyName[256];
                GetHotkeyDisplayName(g_modifiersMaxHP, g_vkMaxHPHotkey, hotkeyName, 256);
                wchar_t msg[512];
                wsprintf(msg, L"最大生命值快捷键已成功设置为: %s", hotkeyName);
                MessageBox(g_hWndMain, msg, L"设置成功", MB_OK | MB_ICONINFORMATION);
            }
            return TRUE;
        }

        // 四属性组快捷键文本框点击
        else if (id == IDC_SZGROUP_KJJ && (event == STN_CLICKED || event == STN_DBLCLK))
        {
            HINSTANCE hInstance = (HINSTANCE)GetWindowLongPtr(g_hWndMain, GWLP_HINSTANCE);
            INT_PTR result = DialogBoxParam(hInstance, MAKEINTRESOURCE(IDD_HOTKEY_INPUT_DIALOG),
                g_hWndMain, HotkeyInputDlgProc, 2);
            if (result > 0)
            {
                UpdateSzGroupHotkeyDisplay();
                SaveAllHotkeysToConfig();
                wchar_t hotkeyName[256];
                GetHotkeyDisplayName(g_modifiersSzGroup, g_vkSzGroupHotkey, hotkeyName, 256);
                wchar_t msg[512];
                wsprintf(msg, L"四属性快捷键已成功设置为: %s", hotkeyName);
                MessageBox(g_hWndMain, msg, L"设置成功", MB_OK | MB_ICONINFORMATION);
            }
            return TRUE;
        }

        // _infHP_快捷键文本框点击
        else if (id == IDC_INFHP_KJJ && (event == STN_CLICKED || event == STN_DBLCLK))
        {
            HINSTANCE hInstance = (HINSTANCE)GetWindowLongPtr(g_hWndMain, GWLP_HINSTANCE);
            INT_PTR result = DialogBoxParam(hInstance, MAKEINTRESOURCE(IDD_HOTKEY_INPUT_DIALOG),
                g_hWndMain, HotkeyInputDlgProc, 3);
            if (result > 0)
            {
                UpdateInfHPHotkeyDisplay();
                SaveAllHotkeysToConfig();
                wchar_t hotkeyName[256];
                GetHotkeyDisplayName(g_modifiersInfHP, g_vkInfHPHotkey, hotkeyName, 256);
                wchar_t msg[512];
                wsprintf(msg, L"无限生命值快捷键已成功设置为: %s", hotkeyName);
                MessageBox(g_hWndMain, msg, L"设置成功", MB_OK | MB_ICONINFORMATION);
            }
            return TRUE;
        }

        // _gunshi_快捷键文本框点击
        else if (id == IDC_GUNSHI_KJJ && (event == STN_CLICKED || event == STN_DBLCLK))
        {
            HINSTANCE hInstance = (HINSTANCE)GetWindowLongPtr(g_hWndMain, GWLP_HINSTANCE);
            INT_PTR result = DialogBoxParam(hInstance, MAKEINTRESOURCE(IDD_HOTKEY_INPUT_DIALOG),
                g_hWndMain, HotkeyInputDlgProc, 4);
            if (result > 0)
            {
                UpdateGunshiHotkeyDisplay();
                SaveAllHotkeysToConfig();
                wchar_t hotkeyName[256];
                GetHotkeyDisplayName(g_modifiersGunshi, g_vkGunshiHotkey, hotkeyName, 256);
                wchar_t msg[512];
                wsprintf(msg, L"棍式快捷键已成功设置为: %s", hotkeyName);
                MessageBox(g_hWndMain, msg, L"设置成功", MB_OK | MB_ICONINFORMATION);
            }
            return TRUE;
        }

        // 新功能快捷键文本框点击
        else if (id == IDC_NEW_FEATURE_KJJ && (event == STN_CLICKED || event == STN_DBLCLK))
        {
            HINSTANCE hInstance = (HINSTANCE)GetWindowLongPtr(g_hWndMain, GWLP_HINSTANCE);
            INT_PTR result = DialogBoxParam(hInstance, MAKEINTRESOURCE(IDD_HOTKEY_INPUT_DIALOG),
                g_hWndMain, HotkeyInputDlgProc, 5);
            if (result > 0)
            {
                UpdateNewFeatureHotkeyDisplay();
                SaveAllHotkeysToConfig();
                wchar_t hotkeyName[256];
                GetHotkeyDisplayName(g_modifiersNewFeature, g_vkNewFeatureHotkey, hotkeyName, 256);
                wchar_t msg[512];
                wsprintf(msg, L"新功能快捷键已成功设置为: %s", hotkeyName);
                MessageBox(g_hWndMain, msg, L"设置成功", MB_OK | MB_ICONINFORMATION);
            }
            return TRUE;
        }

        // 恢复攻击力快捷键为默认
        else if (id == IDC_BTN_RESET_ATKBASE && event == BN_CLICKED)
        {
            // 先注销当前快捷键
            if (g_bAtkBaseHotkeyRegistered)
            {
                UnregisterHotKey(g_hWndMain, HOTKEY_ID_ATKBASE);
                g_bAtkBaseHotkeyRegistered = FALSE;
            }

            // 设置默认值
            g_vkAtkBaseHotkey = VK_F8;
            g_modifiersAtkBase = MOD_CONTROL | MOD_SHIFT;

            // 注册默认快捷键
            if (RegisterHotKey(g_hWndMain, HOTKEY_ID_ATKBASE, g_modifiersAtkBase, g_vkAtkBaseHotkey))
            {
                g_bAtkBaseHotkeyRegistered = TRUE;
                UpdateAtkBaseHotkeyDisplay();
                SaveAllHotkeysToConfig();
                //MessageBox(g_hWndMain, L"攻击力快捷键已恢复为默认：Ctrl+Shift+F8", L"恢复默认", MB_OK | MB_ICONINFORMATION);
            }
            else
            {
                MessageBox(g_hWndMain, L"恢复默认快捷键失败，可能被其他程序占用。", L"错误", MB_OK | MB_ICONERROR);
            }
            return TRUE;
        }

        // 恢复最大生命值快捷键为默认
        else if (id == IDC_BTN_RESET_MAXHP && event == BN_CLICKED)
        {
            if (g_bMaxHPHotkeyRegistered)
            {
                UnregisterHotKey(g_hWndMain, HOTKEY_ID_MAXHP);
                g_bMaxHPHotkeyRegistered = FALSE;
            }

            g_vkMaxHPHotkey = VK_F10;
            g_modifiersMaxHP = MOD_CONTROL | MOD_SHIFT;

            if (RegisterHotKey(g_hWndMain, HOTKEY_ID_MAXHP, g_modifiersMaxHP, g_vkMaxHPHotkey))
            {
                g_bMaxHPHotkeyRegistered = TRUE;
                UpdateMaxHPHotkeyDisplay();
                SaveAllHotkeysToConfig();
                //MessageBox(g_hWndMain, L"最大生命值快捷键已恢复为默认：Ctrl+Shift+F10", L"恢复默认", MB_OK | MB_ICONINFORMATION);
            }
            else
            {
                MessageBox(g_hWndMain, L"恢复默认快捷键失败，可能被其他程序占用。", L"错误", MB_OK | MB_ICONERROR);
            }
            return TRUE;
        }

        // 恢复四属性快捷键为默认
        else if (id == IDC_BTN_RESET_SZGROUP && event == BN_CLICKED)
        {
            if (g_bSzGroupHotkeyRegistered)
            {
                UnregisterHotKey(g_hWndMain, HOTKEY_ID_SZGROUP);
                g_bSzGroupHotkeyRegistered = FALSE;
            }

            g_vkSzGroupHotkey = VK_F12;
            g_modifiersSzGroup = MOD_CONTROL | MOD_SHIFT;

            if (RegisterHotKey(g_hWndMain, HOTKEY_ID_SZGROUP, g_modifiersSzGroup, g_vkSzGroupHotkey))
            {
                g_bSzGroupHotkeyRegistered = TRUE;
                UpdateSzGroupHotkeyDisplay();
                SaveAllHotkeysToConfig();
                //MessageBox(g_hWndMain, L"四属性快捷键已恢复为默认：Ctrl+Shift+F12", L"恢复默认", MB_OK | MB_ICONINFORMATION);
            }
            else
            {
                MessageBox(g_hWndMain, L"恢复默认快捷键失败，可能被其他程序占用。", L"错误", MB_OK | MB_ICONERROR);
            }
            return TRUE;
        }

        // 恢复无限生命值快捷键为默认
        else if (id == IDC_BTN_RESET_INFHP && event == BN_CLICKED)
        {
            if (g_bInfHPHotkeyRegistered)
            {
                UnregisterHotKey(g_hWndMain, HOTKEY_ID_INFHP);
                g_bInfHPHotkeyRegistered = FALSE;
            }

            g_vkInfHPHotkey = VK_F9;
            g_modifiersInfHP = MOD_CONTROL | MOD_SHIFT;

            if (RegisterHotKey(g_hWndMain, HOTKEY_ID_INFHP, g_modifiersInfHP, g_vkInfHPHotkey))
            {
                g_bInfHPHotkeyRegistered = TRUE;
                UpdateInfHPHotkeyDisplay();
                SaveAllHotkeysToConfig();
                //MessageBox(g_hWndMain, L"无限生命值快捷键已恢复为默认：Ctrl+Shift+F9", L"恢复默认", MB_OK | MB_ICONINFORMATION);
            }
            else
            {
                MessageBox(g_hWndMain, L"恢复默认快捷键失败，可能被其他程序占用。", L"错误", MB_OK | MB_ICONERROR);
            }
            return TRUE;
        }

        // 恢复棍式快捷键为默认
        else if (id == IDC_BTN_RESET_GUNSHI && event == BN_CLICKED)
        {
            if (g_bGunshiHotkeyRegistered)
            {
                UnregisterHotKey(g_hWndMain, HOTKEY_ID_GUNSHI);
                g_bGunshiHotkeyRegistered = FALSE;
            }

            g_vkGunshiHotkey = VK_F11;
            g_modifiersGunshi = MOD_CONTROL | MOD_SHIFT;

            if (RegisterHotKey(g_hWndMain, HOTKEY_ID_GUNSHI, g_modifiersGunshi, g_vkGunshiHotkey))
            {
                g_bGunshiHotkeyRegistered = TRUE;
                UpdateGunshiHotkeyDisplay();
                SaveAllHotkeysToConfig();
                //MessageBox(g_hWndMain, L"棍式快捷键已恢复为默认：Ctrl+Shift+F11", L"恢复默认", MB_OK | MB_ICONINFORMATION);
            }
            else
            {
                MessageBox(g_hWndMain, L"恢复默认快捷键失败，可能被其他程序占用。", L"错误", MB_OK | MB_ICONERROR);
            }
            return TRUE;
        }

        // 恢复新功能快捷键为默认
        else if (id == IDC_BTN_RESET_NEWFEATURE && event == BN_CLICKED)
        {
            if (g_bNewFeatureHotkeyRegistered)
            {
                UnregisterHotKey(g_hWndMain, HOTKEY_ID_NEW_FEATURE);
                g_bNewFeatureHotkeyRegistered = FALSE;
            }

            g_vkNewFeatureHotkey = VK_F7;
            g_modifiersNewFeature = MOD_CONTROL | MOD_SHIFT;

            if (RegisterHotKey(g_hWndMain, HOTKEY_ID_NEW_FEATURE, g_modifiersNewFeature, g_vkNewFeatureHotkey))
            {
                g_bNewFeatureHotkeyRegistered = TRUE;
                UpdateNewFeatureHotkeyDisplay();
                SaveAllHotkeysToConfig();
                //MessageBox(g_hWndMain, L"新功能快捷键已恢复为默认：Ctrl+Shift+F7", L"恢复默认", MB_OK | MB_ICONINFORMATION);
            }
            else
            {
                MessageBox(g_hWndMain, L"恢复默认快捷键失败，可能被其他程序占用。", L"错误", MB_OK | MB_ICONERROR);
            }
            return TRUE;
        }

        // _atkBase_开关按钮点击
        else if (id == IDC_ATK_BASE_KG && event == BN_CLICKED)
        {
            ToggleAtkBaseSwitch();
            return TRUE;
        }

        // _maxHP_开关按钮点击
        else if (id == IDC_MAXHP_KG && event == BN_CLICKED)
        {
            ToggleMaxHPSwitch();
            return TRUE;
        }

        // 四属性组开关按钮点击
        else if (id == IDC_SZGROUP_KG && event == BN_CLICKED)
        {
            ToggleSzGroupSwitch();
            return TRUE;
        }

        // _infHP_开关按钮点击
        else if (id == IDC_INFHP_KG && event == BN_CLICKED)
        {
            ToggleInfHPSwitch();
            return TRUE;
        }

        // _gunshi_按钮点击
        else if (id == IDC_GUNSHI_BTN && event == BN_CLICKED)
        {
            TriggerGunshi();
            return TRUE;
        }

        // 新功能按钮点击
        else if (id == IDC_NEW_FEATURE_BTN && event == BN_CLICKED)
        {
            TriggerNewFeature();
            return TRUE;
        }

        // ================ 新增的保存数值相关功能 ================

// 保存数值按钮点击
        else if (id == IDC_BTN_SAVE_VALUES && event == BN_CLICKED)
        {
            wchar_t saveName[256] = { 0 };
            if (g_hComboSaveName)
            {
                GetWindowText(g_hComboSaveName, saveName, 256);
            }

            // 检查名称是否为空
            if (wcslen(saveName) == 0)
            {
                MessageBox(g_hWndMain,
                    L"请输入一个名称（在组合框中输入）",
                    L"提示",
                    MB_OK | MB_ICONINFORMATION);
                return TRUE;
            }

            // ============ 新增：检查是否尝试保存到"默认" ============
            if (wcscmp(saveName, L"默认") == 0)
            {
                MessageBox(g_hWndMain,
                    L"不能保存到\"默认\"选项！\n请使用其他名称保存您的配置。",
                    L"提示",
                    MB_OK | MB_ICONINFORMATION);
                return TRUE;
            }
            // ============ 新增结束 ============

            // 检查名称是否已存在
            if (IsNameExistsInConfig(saveName))
            {
                // 名称已存在，提示是否覆盖
                wchar_t msg[512];
                wsprintf(msg, L"名称 \"%s\" 已存在，是否覆盖？", saveName);

                int result = MessageBox(g_hWndMain, msg, L"确认覆盖",
                    MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2);

                if (result == IDYES)
                {
                    // 覆盖保存
                    if (SaveCurrentValuesToConfig(saveName))
                    {
                        MessageBox(g_hWndMain,
                            L"覆盖保存成功！",
                            L"成功",
                            MB_OK | MB_ICONINFORMATION);

                        // 重新加载组合框（确保列表是最新的）
                        LoadSavedNamesToCombo();

                        // 选中当前保存的名称
                        if (g_hComboSaveName)
                        {
                            int index = (int)SendMessage(g_hComboSaveName, CB_FINDSTRINGEXACT, -1, (LPARAM)saveName);
                            if (index != CB_ERR)
                            {
                                SendMessage(g_hComboSaveName, CB_SETCURSEL, index, 0);
                            }
                        }
                    }
                    else
                    {
                        MessageBox(g_hWndMain,
                            L"保存失败，请检查配置文件权限！",
                            L"错误",
                            MB_OK | MB_ICONERROR);
                    }
                }
            }
            else
            {
                // 名称不存在，保存新名称
                if (SaveCurrentValuesToConfig(saveName))
                {
                    MessageBox(g_hWndMain,
                        L"保存成功！",
                        L"成功",
                        MB_OK | MB_ICONINFORMATION);

                    // 重新加载组合框（确保列表是最新的）
                    LoadSavedNamesToCombo();

                    // 选中当前保存的名称
                    if (g_hComboSaveName)
                    {
                        int index = (int)SendMessage(g_hComboSaveName, CB_FINDSTRINGEXACT, -1, (LPARAM)saveName);
                        if (index != CB_ERR)
                        {
                            SendMessage(g_hComboSaveName, CB_SETCURSEL, index, 0);
                        }
                    }
                }
                else
                {
                    MessageBox(g_hWndMain,
                        L"保存失败，请检查配置文件权限！",
                        L"错误",
                        MB_OK | MB_ICONERROR);
                }
            }
            return TRUE;
        }

        // 删除数值按钮点击
        else if (id == IDC_BTN_DELETE_VALUES && event == BN_CLICKED)
        {
            wchar_t saveName[256] = { 0 };
            if (g_hComboSaveName)
            {
                GetWindowText(g_hComboSaveName, saveName, 256);
            }

            // 检查名称是否为空
            if (wcslen(saveName) == 0)
            {
                MessageBox(g_hWndMain,
                    L"请先保存后再删除，囧。（在组合框中选一个删也行）",
                    L"提示",
                    MB_OK | MB_ICONINFORMATION);
                return TRUE;
            }

            // ============ 新增：检查是否尝试删除"默认" ============
            if (wcscmp(saveName, L"默认") == 0)
            {
                MessageBox(g_hWndMain,
                    L"不能删除\"默认\"选项！",
                    L"提示",
                    MB_OK | MB_ICONINFORMATION);
                return TRUE;
            }
            // ============ 新增结束 ============

            // 检查名称是否存在于配置中
            if (!IsNameExistsInConfig(saveName))
            {
                wchar_t msg[512];
                wsprintf(msg, L"库中没有名称为 \"%s\" 的配置，请保存后再删除！", saveName);

                MessageBox(g_hWndMain, msg, L"提示",
                    MB_OK | MB_ICONINFORMATION);
                return TRUE;
            }

            // 确认删除
            wchar_t msg[512];
            wsprintf(msg, L"确定要删除名称为 \"%s\" 的配置吗？", saveName);

            int result = MessageBox(g_hWndMain, msg, L"确认删除",
                MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2);

            if (result == IDYES)
            {
                // 删除配置
                if (DeleteValuesFromConfig(saveName))
                {
                    MessageBox(g_hWndMain,
                        L"删除成功！",
                        L"成功",
                        MB_OK | MB_ICONINFORMATION);

                    // 重新加载组合框
                    LoadSavedNamesToCombo();

                    // 清空组合框的编辑框，设置为"默认"
                    if (g_hComboSaveName)
                    {
                        SetWindowText(g_hComboSaveName, L"默认");

                        // 选中"默认"项
                        int defaultIndex = (int)SendMessage(g_hComboSaveName, CB_FINDSTRINGEXACT, -1, (LPARAM)L"默认");
                        if (defaultIndex != CB_ERR)
                        {
                            SendMessage(g_hComboSaveName, CB_SETCURSEL, defaultIndex, 0);
                        }

                        // 加载默认数值
                        LoadDefaultValues();
                    }
                }
                else
                {
                    MessageBox(g_hWndMain,
                        L"删除失败，请检查配置文件权限！",
                        L"错误",
                        MB_OK | MB_ICONERROR);
                }
            }
            return TRUE;
        }

        // 组合框选择改变事件（当用户从下拉列表中选择一个项目时）
        else if (id == IDC_COMBO_SAVE_NAME && event == CBN_SELCHANGE)
        {
            if (g_hComboSaveName)
            {
                // 获取当前选中的索引
                int index = (int)SendMessage(g_hComboSaveName, CB_GETCURSEL, 0, 0);
                if (index != CB_ERR)
                {
                    // 获取选中的文本
                    wchar_t selectedName[256] = { 0 };
                    SendMessage(g_hComboSaveName, CB_GETLBTEXT, index, (LPARAM)selectedName);

                    // 获取项目数据，判断是否是"默认"选项
                    LRESULT itemData = SendMessage(g_hComboSaveName, CB_GETITEMDATA, index, 0);

                    // 更新全局变量
                    wcscpy_s(g_szComboCurrentText, 256, selectedName);

                    // 加载对应的数值
                    if (wcscmp(selectedName, L"默认") == 0 || itemData == 0)
                    {
                        // 加载默认数值
                        LoadDefaultValues();
                    }
                    else
                    {
                        // 加载配置文件中保存的数值
                        LoadValuesFromConfig(selectedName);
                    }

                    // 设置组合框的编辑框文本为选中的名称
                    SetWindowText(g_hComboSaveName, selectedName);
                }
            }
            return TRUE;
        }

        // 组合框编辑改变事件（当用户在编辑框中输入文本时）
        else if (id == IDC_COMBO_SAVE_NAME && event == CBN_EDITCHANGE)
        {
            if (g_hComboSaveName)
            {
                // 获取当前编辑框中的文本
                wchar_t currentText[256] = { 0 };
                GetWindowText(g_hComboSaveName, currentText, 256);

                // 更新全局变量
                wcscpy_s(g_szComboCurrentText, 256, currentText);

                // ============ 新增：如果用户输入"默认"，自动加载默认数值 ============
                if (wcscmp(currentText, L"默认") == 0)
                {
                    // 尝试在下拉列表中找到"默认"项并选中
                    int index = (int)SendMessage(g_hComboSaveName, CB_FINDSTRINGEXACT, -1, (LPARAM)L"默认");
                    if (index != CB_ERR)
                    {
                        SendMessage(g_hComboSaveName, CB_SETCURSEL, index, 0);
                    }

                    // 加载默认数值
                    LoadDefaultValues();
                }
                // ============ 新增结束 ============
            }
            return TRUE;
        }
        break;
    }

    case WM_CLOSE:

        // 保存棍势组合框的当前状态
        SaveGunshiComboState();
        SaveCustomGunshiValues();

        // 保存血量组合框的当前状态
        SaveXueliangComboState();
        SaveCustomXueliangValues();

        // 保存六个新组合框的状态
        SaveAtkBaseComboState();
        SaveMaxHPComboState();
        SaveSzHanComboState();
        SaveSzHuoComboState();
        SaveSzDuComboState();
        SaveSzLeiComboState();

        // 保存自定义数值
        SaveCustomAtkBaseValues();
        SaveCustomMaxHPValues();
        SaveCustomSzHanValues();
        SaveCustomSzHuoValues();
        SaveCustomSzDuValues();
        SaveCustomSzLeiValues();

        // 将所有开关状态设置为关闭
        g_bAtkBaseSwitchOn = FALSE;
        g_bMaxHPSwitchOn = FALSE;
        g_bSzGroupSwitchOn = FALSE;
        g_bInfHPSwitchOn = FALSE;

        // 更新界面显示（如果需要）
        if (g_hCheckAtkBaseKG) SetWindowText(g_hCheckAtkBaseKG, L"已关闭");
        if (g_hCheckMaxHPKG) SetWindowText(g_hCheckMaxHPKG, L"已关闭");
        if (g_hCheckSzGroupKG) SetWindowText(g_hCheckSzGroupKG, L"已关闭");
        if (g_hCheckInfHPKG) SetWindowText(g_hCheckInfHPKG, L"已关闭");

        // 更新数字框只读状态
        UpdateSZControlState();
        UpdateMaxHPSZControlState();
        UpdateSzGroupSZControlState();

        // 保存配置和状态
        SaveAllHotkeysToConfig();
        SaveAllProgramState();

        // 保存当前组合框的状态（如果需要的话）
        SaveAllHotkeysToConfig();
        SaveAllProgramState();

        // 重命名所有文件为默认值（需求2）
        RenameAllFilesToDefault();

        EndDialog(hwndDlg, 0);
        return TRUE;

    case WM_ACTIVATE:
        if (LOWORD(wParam) != WA_INACTIVE)
        {
            RegisterAllHotkeys();
        }
        break;
    }
    return FALSE;
}

// 加载保存的名称到组合框
void LoadSavedNamesToCombo()
{
    if (!g_hComboSaveName) return;

    // 先保存当前的文本
    wchar_t currentText[256] = { 0 };
    GetWindowText(g_hComboSaveName, currentText, 256);

    // 清空组合框的下拉列表
    SendMessage(g_hComboSaveName, CB_RESETCONTENT, 0, 0);

    // ============ 添加"默认"选项 ============
    SendMessage(g_hComboSaveName, CB_ADDSTRING, 0, (LPARAM)L"默认");

    // 设置"默认"选项的数据为0（用于标识这是默认选项）
    int defaultIndex = (int)SendMessage(g_hComboSaveName, CB_FINDSTRINGEXACT, -1, (LPARAM)L"默认");
    if (defaultIndex != CB_ERR)
    {
        SendMessage(g_hComboSaveName, CB_SETITEMDATA, defaultIndex, 0);
    }
    // ============ 添加结束 ============

    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    // 读取所有保存的名称
    wchar_t sectionNames[4096] = { 0 };
    DWORD result = GetPrivateProfileSection(L"SavedValues", sectionNames, 4096, iniPath);

    if (result > 0)
    {
        wchar_t* p = sectionNames;
        while (*p)
        {
            // 每个键值对是"键=值"的形式，我们只需要键（名称）
            wchar_t key[256] = { 0 };
            wchar_t* equalPos = wcschr(p, L'=');

            if (equalPos)
            {
                // 复制键名（保存的名称）
                size_t keyLen = equalPos - p;
                wcsncpy_s(key, 256, p, keyLen);

                // 添加到组合框
                int index = (int)SendMessage(g_hComboSaveName, CB_ADDSTRING, 0, (LPARAM)key);

                // 设置用户保存的选项数据为1（用于标识这是用户保存的选项）
                if (index != CB_ERR)
                {
                    SendMessage(g_hComboSaveName, CB_SETITEMDATA, index, 1);
                }
            }

            p += wcslen(p) + 1;
        }
    }

    // 恢复之前的文本
    if (currentText[0] != L'\0')
    {
        SetWindowText(g_hComboSaveName, currentText);
    }
}

// 检查名称是否已存在
BOOL IsNameExistsInConfig(const wchar_t* name)
{
    // 检查是否是"默认"
    if (wcscmp(name, L"默认") == 0)
    {
        return TRUE;  // "默认"始终被认为是存在的
    }

    if (!name || wcslen(name) == 0) return FALSE;

    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    wchar_t existingValue[1024] = { 0 };
    GetPrivateProfileString(L"SavedValues", name, L"", existingValue, 1024, iniPath);

    return (wcslen(existingValue) > 0);
}

// 获取当前所有数值的字符串表示
void GetCurrentValuesString(wchar_t* buffer, int bufferSize)
{
    if (!buffer || bufferSize <= 0) return;

    buffer[0] = L'\0';

    // 读取所有数字框的值
    wchar_t atkBase[32] = { 0 };
    wchar_t maxHP[32] = { 0 };
    wchar_t szHan[32] = { 0 };
    wchar_t szHuo[32] = { 0 };
    wchar_t szDu[32] = { 0 };
    wchar_t szLei[32] = { 0 };
    wchar_t gunshi[32] = { 0 };

    if (g_hComboAtkBase) GetWindowText(g_hComboAtkBase, atkBase, 32);
    if (g_hComboMaxHP) GetWindowText(g_hComboMaxHP, maxHP, 32);
    if (g_hComboSzHan) GetWindowText(g_hComboSzHan, szHan, 32);
    if (g_hComboSzHuo) GetWindowText(g_hComboSzHuo, szHuo, 32);
    if (g_hComboSzDu) GetWindowText(g_hComboSzDu, szDu, 32);
    if (g_hComboSzLei) GetWindowText(g_hComboSzLei, szLei, 32);
    if (g_hComboGunshi) GetWindowText(g_hComboGunshi, gunshi, 32);

    // 格式：攻击力,最大生命值,寒属性,火属性,毒属性,雷属性,棍式
    _snwprintf_s(buffer, bufferSize, _TRUNCATE,
        L"%s,%s,%s,%s,%s,%s,%s",
        atkBase, maxHP, szHan, szHuo, szDu, szLei, gunshi);
}

// 从字符串设置数值到控件
void SetValuesFromString(const wchar_t* valueString)
{
    if (!valueString) return;

    // 解析逗号分隔的字符串
    wchar_t* context = NULL;
    wchar_t* token = wcstok_s((wchar_t*)valueString, L",", &context);
    int index = 0;

    while (token && index < 7)
    {
        switch (index)
        {
        case 0: // 攻击力
            if (g_hComboAtkBase) SetWindowText(g_hComboAtkBase, token);
            break;
        case 1: // 最大生命值
            if (g_hComboMaxHP) SetWindowText(g_hComboMaxHP, token);
            break;
        case 2: // 寒属性
            if (g_hComboSzHan) SetWindowText(g_hComboSzHan, token);
            break;
        case 3: // 火属性
            if (g_hComboSzHuo) SetWindowText(g_hComboSzHuo, token);
            break;
        case 4: // 毒属性
            if (g_hComboSzDu) SetWindowText(g_hComboSzDu, token);
            break;
        case 5: // 雷属性
            if (g_hComboSzLei) SetWindowText(g_hComboSzLei, token);
            break;
        case 6: // 棍式
            if (g_hComboGunshi) SetWindowText(g_hComboGunshi, token);
            break;
        }

        token = wcstok_s(NULL, L",", &context);
        index++;
    }
}

// 保存当前数值到配置
BOOL SaveCurrentValuesToConfig(const wchar_t* name)
{
    if (!name || wcslen(name) == 0) return FALSE;

    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    // 获取当前所有数值的字符串
    wchar_t valueString[1024] = { 0 };
    GetCurrentValuesString(valueString, 1024);

    // 保存到配置文件
    return WritePrivateProfileString(L"SavedValues", name, valueString, iniPath);
}

// 从配置加载数值
BOOL LoadValuesFromConfig(const wchar_t* name)
{
    if (!name || wcslen(name) == 0) return FALSE;

    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    wchar_t valueString[1024] = { 0 };
    GetPrivateProfileString(L"SavedValues", name, L"", valueString, 1024, iniPath);

    if (wcslen(valueString) == 0) return FALSE;

    SetValuesFromString(valueString);
    return TRUE;
}

// 从配置删除数值
BOOL DeleteValuesFromConfig(const wchar_t* name)
{
    if (!name || wcslen(name) == 0) return FALSE;

    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    // 写入空字符串来删除该键
    return WritePrivateProfileString(L"SavedValues", name, NULL, iniPath);
}

// ================ 帮助菜单相关函数实现 ================

// 显示使用说明对话框
void OnHelpUsage(HWND hwnd)
{
    HINSTANCE hInstance = (HINSTANCE)GetWindowLongPtr(hwnd, GWLP_HINSTANCE);
    DialogBox(hInstance, MAKEINTRESOURCE(IDD_USAGE_DIALOG), hwnd, UsageDialogProc);
}

// 显示关于对话框
void OnHelpAbout(HWND hwnd)
{
    HINSTANCE hInstance = (HINSTANCE)GetWindowLongPtr(hwnd, GWLP_HINSTANCE);
    DialogBox(hInstance, MAKEINTRESOURCE(IDD_ABOUT_DIALOG), hwnd, AboutDialogProc);
}

// 使用说明对话框处理函数
INT_PTR CALLBACK UsageDialogProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        // 居中显示（可选）
        RECT rcMain, rcDlg;
        GetWindowRect(g_hWndMain, &rcMain);
        GetWindowRect(hwndDlg, &rcDlg);
        int x = rcMain.left + (rcMain.right - rcMain.left - (rcDlg.right - rcDlg.left)) / 2;
        int y = rcMain.top + (rcMain.bottom - rcMain.top - (rcDlg.bottom - rcDlg.top)) / 2;

        SetWindowPos(hwndDlg, NULL, x, y, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_SHOWWINDOW);

        // 获取Edit Control控件句柄
        HWND hEdit = GetDlgItem(hwndDlg, IDC_USAGE_EDIT);

        if (hEdit)
        {
            // 设置要显示的文本 - 使用\r\n作为换行符
            const wchar_t* usageText =
                L"1、请把我放到CSharpLoader根目录中使用，否则风灵功能无效\r\n\r\n"
                L"2、功能支持自定义快捷键、保存读取自定义常用数值（包括全部与单项）、自动记忆上次关闭程序时使用的数值等。\r\n\r\n"
                L"3、注意：因为是数显MOD的外挂小程序，如果设为一样的快捷键会造成冲突（0.3版本已完善冲突检查，如果还能设说明是个Bug体质的人）\r\n\r\n"
                L"4、由于本程序是外挂形式，所以数值MOD有的功能它可能有，MOD没有的功能它一定不会有。\r\n\r\n"
                L"5、本程序的风灵功能只在游戏前台运行时有效，不要问为什么，问就是外挂Mod的小程序。\r\n\r\n"
                L"6、待补充（其实就是懒囧）……\r\n\r\n"
                L"7、……";

            // 设置文本
            SetWindowText(hEdit, usageText);

            // 设置字体（可选，使用对话框字体）
            HFONT hFont = (HFONT)SendMessage(hwndDlg, WM_GETFONT, 0, 0);
            if (hFont)
            {
                SendMessage(hEdit, WM_SETFONT, (WPARAM)hFont, TRUE);
            }

        }

        return TRUE;
    }

    case WM_COMMAND:
    {
        int id = LOWORD(wParam);
        // 按下确定按钮或ESC键关闭对话框
        if (id == IDOK || id == IDCANCEL)
        {
            EndDialog(hwndDlg, 0);
            return TRUE;
        }
        break;
    }

    case WM_CLOSE:
        EndDialog(hwndDlg, 0);
        return TRUE;
    }

    return FALSE;
}

// 关于对话框处理函数
INT_PTR CALLBACK AboutDialogProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        // 居中显示（可选）
        RECT rcMain, rcDlg;
        GetWindowRect(g_hWndMain, &rcMain);
        GetWindowRect(hwndDlg, &rcDlg);
        int x = rcMain.left + (rcMain.right - rcMain.left - (rcDlg.right - rcDlg.left)) / 2;
        int y = rcMain.top + (rcMain.bottom - rcMain.top - (rcDlg.bottom - rcDlg.top)) / 2;

        SetWindowPos(hwndDlg, NULL, x, y, 0, 0, SWP_NOZORDER | SWP_NOSIZE | SWP_SHOWWINDOW);


        // 获取Edit Control控件句柄
        HWND hEdit = GetDlgItem(hwndDlg, IDC_ABOUT_EDIT);
        if (hEdit)
        {
            // 设置要显示的文本
            const wchar_t* aboutText =
                L"本程序为基于黑神话悟空九禁速通委员会主席 宋迪 开发的数值显示MOD的外挂小程序\r\n"
                L"用于平替风灵月影的小风灵\r\n\r\n"
                L"黑神话悟空九禁速通佬 尖奕 制作\r\n"
                L"版本：V0.4.0\r\n"
                L"\r\n"
                L"版本更新日志：\r\n"
                L"1、增加设置血量的功能，比如试演时可设置100/360这样的“真”鸭血效果，而不是“虚”的360/2000。\r\n"
                L"注：设置棍势功能已绑定设置血量功能，减少试演时需要按两次快捷键的麻烦。\r\n"
                L"2、增加程序重复运行检查，不再出现忘记小风灵已运行再多运行一个无法操作的问题。";

            // 设置文本
            SetWindowText(hEdit, aboutText);

            // 设置字体（可选，使用对话框字体）
            HFONT hFont = (HFONT)SendMessage(hwndDlg, WM_GETFONT, 0, 0);
            if (hFont)
            {
                SendMessage(hEdit, WM_SETFONT, (WPARAM)hFont, TRUE);
            }

        }

        return TRUE;
    }

    case WM_COMMAND:
    {
        int id = LOWORD(wParam);
        // 按下确定按钮或ESC键关闭对话框
        if (id == IDOK || id == IDCANCEL)
        {
            EndDialog(hwndDlg, 0);
            return TRUE;
        }
        break;
    }

    case WM_CLOSE:
        EndDialog(hwndDlg, 0);
        return TRUE;
    }

    return FALSE;
}

// ================ 棍势组合框相关函数实现 ================

// 加载自定义棍势数值
void LoadCustomGunshiValues()
{
    g_customGunshiValues.clear();

    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    // 读取自定义棍势数值
    wchar_t customValues[1024] = { 0 };
    GetPrivateProfileString(L"GunshiCustom", L"Values", L"", customValues, 1024, iniPath);

    if (wcslen(customValues) > 0)
    {
        wchar_t* context = NULL;
        wchar_t* token = wcstok_s(customValues, L",", &context);

        while (token)
        {
            // 检查是否为有效数字
            if (_wtoi(token) > 0)
            {
                g_customGunshiValues.push_back(token);
            }
            token = wcstok_s(NULL, L",", &context);
        }
    }
}

// 保存自定义棍势数值到配置文件
void SaveCustomGunshiValues()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    if (g_customGunshiValues.empty())
    {
        WritePrivateProfileString(L"GunshiCustom", L"Values", L"", iniPath);
        return;
    }

    // 构建逗号分隔的字符串
    std::wstring valuesStr;
    for (size_t i = 0; i < g_customGunshiValues.size(); i++)
    {
        if (i > 0) valuesStr += L",";
        valuesStr += g_customGunshiValues[i];
    }

    WritePrivateProfileString(L"GunshiCustom", L"Values", valuesStr.c_str(), iniPath);
}

// 添加自定义棍势数值
void AddCustomGunshiValue(const wchar_t* value)
{
    if (!value || wcslen(value) == 0) return;

    int val = _wtoi(value);
    if (val <= 0) return;

    // 检查是否已经是默认值
    for (int i = 0; i < g_nDefaultGunshiOptions; i++)
    {
        if (val == g_defaultGunshiOptions[i].value)
        {
            MessageBox(g_hWndMain,
                L"该数值是默认值，不需要再保存",
                L"提示",
                MB_OK | MB_ICONINFORMATION);
            return;
        }
    }

    // 检查是否已存在
    std::wstring valueStr = value;
    for (const auto& existing : g_customGunshiValues)
    {
        if (existing == valueStr)
        {
            MessageBox(g_hWndMain,
                L"该数值已存在",
                L"提示",
                MB_OK | MB_ICONINFORMATION);
            return;
        }
    }

    // 保存当前组合框的文本
    wchar_t currentText[256] = { 0 };
    if (g_hComboGunshi)
    {
        GetWindowText(g_hComboGunshi, currentText, 256);
    }

    g_customGunshiValues.push_back(valueStr);
    SaveCustomGunshiValues();

    // 重新初始化组合框以更新列表
    InitGunshiComboBox();

    // 恢复原来的文本
    if (wcslen(currentText) > 0 && g_hComboGunshi)
    {
        SetWindowText(g_hComboGunshi, currentText);
    }
}

// 删除当前选中的自定义棍势数值
void DeleteSelectedCustomGunshiValue()
{
    if (!g_hComboGunshi) return;

    int curSel = (int)SendMessage(g_hComboGunshi, CB_GETCURSEL, 0, 0);
    if (curSel < g_nDefaultGunshiOptions)
    {
        // 选中的是默认选项，不能删除
        MessageBox(g_hWndMain,
            L"不能删除默认选项",
            L"提示",
            MB_OK | MB_ICONINFORMATION);
        return;
    }

    // 获取选中的文本
    wchar_t selectedText[256] = { 0 };
    SendMessage(g_hComboGunshi, CB_GETLBTEXT, curSel, (LPARAM)selectedText);

    // 从列表中删除
    std::wstring valueToDelete = selectedText;
    for (auto it = g_customGunshiValues.begin(); it != g_customGunshiValues.end(); ++it)
    {
        if (*it == valueToDelete)
        {
            g_customGunshiValues.erase(it);
            SaveCustomGunshiValues();
            break;
        }
    }

    // 重新初始化组合框
    InitGunshiComboBox();
}

// 初始化棍势组合框
void InitGunshiComboBox()
{
    if (!g_hComboGunshi) return;

    // 保存当前的文本
    wchar_t currentText[256] = { 0 };
    GetWindowText(g_hComboGunshi, currentText, 256);

    // 清空组合框
    SendMessage(g_hComboGunshi, CB_RESETCONTENT, 0, 0);

    // 添加默认选项
    for (int i = 0; i < g_nDefaultGunshiOptions; i++)
    {
        SendMessage(g_hComboGunshi, CB_ADDSTRING, 0, (LPARAM)g_defaultGunshiOptions[i].name);
    }

    // 添加自定义数值
    for (const auto& value : g_customGunshiValues)
    {
        SendMessage(g_hComboGunshi, CB_ADDSTRING, 0, (LPARAM)value.c_str());
    }

    // 尝试在下拉列表中选中当前文本
    if (wcslen(currentText) > 0)
    {
        // 查找当前文本在组合框中的位置
        int index = (int)SendMessage(g_hComboGunshi, CB_FINDSTRINGEXACT, -1, (LPARAM)currentText);
        if (index != CB_ERR)
        {
            SendMessage(g_hComboGunshi, CB_SETCURSEL, index, 0);
        }
        else
        {
            // 如果没有找到，保持文本不变，但不设置选中项
            SetWindowText(g_hComboGunshi, currentText);
        }
    }
    else
    {
        // 如果原来没有文本，设置为默认值
        SendMessage(g_hComboGunshi, CB_SETCURSEL, 0, 0);
    }

    // 防止文本全选
    PostMessage(g_hComboGunshi, CB_SETEDITSEL, 0, MAKELPARAM(32767, 32767));
}

// 保存棍势组合框状态
void SaveGunshiComboState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    if (g_hComboGunshi)
    {
        wchar_t currentText[256] = { 0 };
        GetWindowText(g_hComboGunshi, currentText, 256);
        WritePrivateProfileString(L"GunshiCombo", L"CurrentText", currentText, iniPath);
    }
}

// 加载棍势组合框状态
void LoadGunshiComboState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    if (g_hComboGunshi)
    {
        wchar_t savedText[256] = { 0 };
        GetPrivateProfileString(L"GunshiCombo", L"CurrentText", L"100", savedText, 256, iniPath);

        // 直接设置文本（确保是数值）
        SetWindowText(g_hComboGunshi, savedText);
    }
}

// 攻击力组合框相关函数
void InitAtkBaseComboBox()
{
    if (!g_hComboAtkBase) return;

    // 清空组合框
    SendMessage(g_hComboAtkBase, CB_RESETCONTENT, 0, 0);

    // 添加默认选项
    for (int i = 0; i < g_nDefaultAtkBaseOptions; i++)
    {
        SendMessage(g_hComboAtkBase, CB_ADDSTRING, 0, (LPARAM)g_defaultAtkBaseOptions[i].name);
    }

    // 添加自定义数值
    for (const auto& value : g_customAtkBaseValues)
    {
        SendMessage(g_hComboAtkBase, CB_ADDSTRING, 0, (LPARAM)value.c_str());
    }

    // 设置默认选择第一项
    SendMessage(g_hComboAtkBase, CB_SETCURSEL, 0, 0);

    // 设置编辑框文本为第一个选项的数值
    wchar_t numStr[32];
    wsprintf(numStr, L"%d", g_defaultAtkBaseOptions[0].value);
    SetWindowText(g_hComboAtkBase, numStr);
}

void SaveAtkBaseComboState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    if (g_hComboAtkBase)
    {
        wchar_t currentText[256] = { 0 };
        GetWindowText(g_hComboAtkBase, currentText, 256);
        WritePrivateProfileString(L"AtkBaseCombo", L"CurrentText", currentText, iniPath);
    }
}

void LoadAtkBaseComboState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    if (g_hComboAtkBase)
    {
        wchar_t savedText[256] = { 0 };
        GetPrivateProfileString(L"AtkBaseCombo", L"CurrentText", L"1", savedText, 256, iniPath);
        SetWindowText(g_hComboAtkBase, savedText);
    }
}

void LoadCustomAtkBaseValues()
{
    g_customAtkBaseValues.clear();

    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    wchar_t customValues[1024] = { 0 };
    GetPrivateProfileString(L"AtkBaseCustom", L"Values", L"", customValues, 1024, iniPath);

    if (wcslen(customValues) > 0)
    {
        wchar_t* context = NULL;
        wchar_t* token = wcstok_s(customValues, L",", &context);

        while (token)
        {
            if (_wtoi(token) > 0)
            {
                g_customAtkBaseValues.push_back(token);
            }
            token = wcstok_s(NULL, L",", &context);
        }
    }
}

void SaveCustomAtkBaseValues()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    if (g_customAtkBaseValues.empty())
    {
        WritePrivateProfileString(L"AtkBaseCustom", L"Values", L"", iniPath);
        return;
    }

    std::wstring valuesStr;
    for (size_t i = 0; i < g_customAtkBaseValues.size(); i++)
    {
        if (i > 0) valuesStr += L",";
        valuesStr += g_customAtkBaseValues[i];
    }

    WritePrivateProfileString(L"AtkBaseCustom", L"Values", valuesStr.c_str(), iniPath);
}

void AddCustomAtkBaseValue(const wchar_t* value)
{
    if (!value || wcslen(value) == 0) return;

    int val = _wtoi(value);
    if (val <= 0) return;

    // 检查是否已经是默认值
    for (int i = 0; i < g_nDefaultAtkBaseOptions; i++)
    {
        if (val == g_defaultAtkBaseOptions[i].value)
        {
            MessageBox(g_hWndMain,
                L"该数值是默认值，不需要再保存",
                L"提示",
                MB_OK | MB_ICONINFORMATION);
            return;
        }
    }

    // 检查是否已存在
    std::wstring valueStr = value;
    for (const auto& existing : g_customAtkBaseValues)
    {
        if (existing == valueStr)
        {
            MessageBox(g_hWndMain,
                L"该数值已存在",
                L"提示",
                MB_OK | MB_ICONINFORMATION);
            return;
        }
    }

    // 保存当前组合框的文本
    wchar_t currentText[256] = { 0 };
    if (g_hComboAtkBase)
    {
        GetWindowText(g_hComboAtkBase, currentText, 256);
    }

    g_customAtkBaseValues.push_back(valueStr);
    SaveCustomAtkBaseValues();

    // 重新初始化组合框以更新列表
    InitAtkBaseComboBox();

    // 恢复原来的文本
    if (wcslen(currentText) > 0 && g_hComboAtkBase)
    {
        SetWindowText(g_hComboAtkBase, currentText);
    }
}

void DeleteSelectedCustomAtkBaseValue()
{
    if (!g_hComboAtkBase) return;

    int curSel = (int)SendMessage(g_hComboAtkBase, CB_GETCURSEL, 0, 0);
    if (curSel < g_nDefaultAtkBaseOptions)
    {
        MessageBox(g_hWndMain,
            L"不能删除默认选项",
            L"提示",
            MB_OK | MB_ICONINFORMATION);
        return;
    }

    wchar_t selectedText[256] = { 0 };
    SendMessage(g_hComboAtkBase, CB_GETLBTEXT, curSel, (LPARAM)selectedText);

    std::wstring valueToDelete = selectedText;
    for (auto it = g_customAtkBaseValues.begin(); it != g_customAtkBaseValues.end(); ++it)
    {
        if (*it == valueToDelete)
        {
            g_customAtkBaseValues.erase(it);
            SaveCustomAtkBaseValues();
            break;
        }
    }

    InitAtkBaseComboBox();
    SaveAtkBaseComboState();
}

// 血上限组合框相关函数（与攻击力类似，只需修改名称）
void InitMaxHPComboBox()
{
    if (!g_hComboMaxHP) return;
    SendMessage(g_hComboMaxHP, CB_RESETCONTENT, 0, 0);
    for (int i = 0; i < g_nDefaultMaxHPOptions; i++)
    {
        SendMessage(g_hComboMaxHP, CB_ADDSTRING, 0, (LPARAM)g_defaultMaxHPOptions[i].name);
    }
    for (const auto& value : g_customMaxHPValues)
    {
        SendMessage(g_hComboMaxHP, CB_ADDSTRING, 0, (LPARAM)value.c_str());
    }
    SendMessage(g_hComboMaxHP, CB_SETCURSEL, 0, 0);
    wchar_t numStr[32];
    wsprintf(numStr, L"%d", g_defaultMaxHPOptions[0].value);
    SetWindowText(g_hComboMaxHP, numStr);
}

void SaveMaxHPComboState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    if (g_hComboMaxHP)
    {
        wchar_t currentText[256] = { 0 };
        GetWindowText(g_hComboMaxHP, currentText, 256);
        WritePrivateProfileString(L"MaxHPCombo", L"CurrentText", currentText, iniPath);
    }
}

void LoadMaxHPComboState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    if (g_hComboMaxHP)
    {
        wchar_t savedText[256] = { 0 };
        GetPrivateProfileString(L"MaxHPCombo", L"CurrentText", L"300", savedText, 256, iniPath);
        SetWindowText(g_hComboMaxHP, savedText);
    }
}

void LoadCustomMaxHPValues()
{
    g_customMaxHPValues.clear();
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    wchar_t customValues[1024] = { 0 };
    GetPrivateProfileString(L"MaxHPCustom", L"Values", L"", customValues, 1024, iniPath);
    if (wcslen(customValues) > 0)
    {
        wchar_t* context = NULL;
        wchar_t* token = wcstok_s(customValues, L",", &context);
        while (token)
        {
            if (_wtoi(token) > 0) g_customMaxHPValues.push_back(token);
            token = wcstok_s(NULL, L",", &context);
        }
    }
}

void SaveCustomMaxHPValues()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    if (g_customMaxHPValues.empty())
    {
        WritePrivateProfileString(L"MaxHPCustom", L"Values", L"", iniPath);
        return;
    }
    std::wstring valuesStr;
    for (size_t i = 0; i < g_customMaxHPValues.size(); i++)
    {
        if (i > 0) valuesStr += L",";
        valuesStr += g_customMaxHPValues[i];
    }
    WritePrivateProfileString(L"MaxHPCustom", L"Values", valuesStr.c_str(), iniPath);
}

void AddCustomMaxHPValue(const wchar_t* value)
{
    if (!value || wcslen(value) == 0) return;
    int val = _wtoi(value);
    if (val <= 0) return;
    for (int i = 0; i < g_nDefaultMaxHPOptions; i++)
    {
        if (val == g_defaultMaxHPOptions[i].value)
        {
            MessageBox(g_hWndMain, L"该数值是默认值，不需要再保存", L"提示", MB_OK | MB_ICONINFORMATION);
            return;
        }
    }
    std::wstring valueStr = value;
    for (const auto& existing : g_customMaxHPValues)
    {
        if (existing == valueStr)
        {
            MessageBox(g_hWndMain, L"该数值已存在", L"提示", MB_OK | MB_ICONINFORMATION);
            return;
        }
    }

    // 保存当前组合框的文本
    wchar_t currentText[256] = { 0 };
    if (g_hComboMaxHP)
    {
        GetWindowText(g_hComboMaxHP, currentText, 256);
    }

    g_customMaxHPValues.push_back(valueStr);
    SaveCustomMaxHPValues();

    // 重新初始化组合框以更新列表
    InitMaxHPComboBox();

    // 恢复原来的文本
    if (wcslen(currentText) > 0 && g_hComboMaxHP)
    {
        SetWindowText(g_hComboMaxHP, currentText);
    }
}

void DeleteSelectedCustomMaxHPValue()
{
    if (!g_hComboMaxHP) return;
    int curSel = (int)SendMessage(g_hComboMaxHP, CB_GETCURSEL, 0, 0);
    if (curSel < g_nDefaultMaxHPOptions)
    {
        MessageBox(g_hWndMain, L"不能删除默认选项", L"提示", MB_OK | MB_ICONINFORMATION);
        return;
    }
    wchar_t selectedText[256] = { 0 };
    SendMessage(g_hComboMaxHP, CB_GETLBTEXT, curSel, (LPARAM)selectedText);
    std::wstring valueToDelete = selectedText;
    for (auto it = g_customMaxHPValues.begin(); it != g_customMaxHPValues.end(); ++it)
    {
        if (*it == valueToDelete)
        {
            g_customMaxHPValues.erase(it);
            SaveCustomMaxHPValues();
            break;
        }
    }
    InitMaxHPComboBox();
    SaveMaxHPComboState();
}

// 寒属性组合框相关函数
void InitSzHanComboBox()
{
    if (!g_hComboSzHan) return;
    SendMessage(g_hComboSzHan, CB_RESETCONTENT, 0, 0);
    for (int i = 0; i < g_nDefaultSzHanOptions; i++)
    {
        SendMessage(g_hComboSzHan, CB_ADDSTRING, 0, (LPARAM)g_defaultSzHanOptions[i].name);
    }
    for (const auto& value : g_customSzHanValues)
    {
        SendMessage(g_hComboSzHan, CB_ADDSTRING, 0, (LPARAM)value.c_str());
    }
    SendMessage(g_hComboSzHan, CB_SETCURSEL, 0, 0);
    wchar_t numStr[32];
    wsprintf(numStr, L"%d", g_defaultSzHanOptions[0].value);
    SetWindowText(g_hComboSzHan, numStr);
}

void SaveSzHanComboState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    if (g_hComboSzHan)
    {
        wchar_t currentText[256] = { 0 };
        GetWindowText(g_hComboSzHan, currentText, 256);
        WritePrivateProfileString(L"SzHanCombo", L"CurrentText", currentText, iniPath);
    }
}

void LoadSzHanComboState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    if (g_hComboSzHan)
    {
        wchar_t savedText[256] = { 0 };
        GetPrivateProfileString(L"SzHanCombo", L"CurrentText", L"100", savedText, 256, iniPath);
        SetWindowText(g_hComboSzHan, savedText);
    }
}

void LoadCustomSzHanValues()
{
    g_customSzHanValues.clear();
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    wchar_t customValues[1024] = { 0 };
    GetPrivateProfileString(L"SzHanCustom", L"Values", L"", customValues, 1024, iniPath);
    if (wcslen(customValues) > 0)
    {
        wchar_t* context = NULL;
        wchar_t* token = wcstok_s(customValues, L",", &context);
        while (token)
        {
            if (_wtoi(token) > 0) g_customSzHanValues.push_back(token);
            token = wcstok_s(NULL, L",", &context);
        }
    }
}

void SaveCustomSzHanValues()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    if (g_customSzHanValues.empty())
    {
        WritePrivateProfileString(L"SzHanCustom", L"Values", L"", iniPath);
        return;
    }
    std::wstring valuesStr;
    for (size_t i = 0; i < g_customSzHanValues.size(); i++)
    {
        if (i > 0) valuesStr += L",";
        valuesStr += g_customSzHanValues[i];
    }
    WritePrivateProfileString(L"SzHanCustom", L"Values", valuesStr.c_str(), iniPath);
}

void AddCustomSzHanValue(const wchar_t* value)
{
    if (!value || wcslen(value) == 0) return;

    int val = _wtoi(value);
    if (val <= 0) return;

    // 检查是否已经是默认值
    for (int i = 0; i < g_nDefaultSzHanOptions; i++)
    {
        if (val == g_defaultSzHanOptions[i].value)
        {
            MessageBox(g_hWndMain,
                L"该数值是默认值，不需要再保存",
                L"提示",
                MB_OK | MB_ICONINFORMATION);
            return;
        }
    }

    // 检查是否已存在
    std::wstring valueStr = value;
    for (const auto& existing : g_customSzHanValues)
    {
        if (existing == valueStr)
        {
            MessageBox(g_hWndMain,
                L"该数值已存在",
                L"提示",
                MB_OK | MB_ICONINFORMATION);
            return;
        }
    }

    // 保存当前组合框的文本
    wchar_t currentText[256] = { 0 };
    if (g_hComboSzHan)
    {
        GetWindowText(g_hComboSzHan, currentText, 256);
    }

    g_customSzHanValues.push_back(valueStr);
    SaveCustomSzHanValues();

    // 重新初始化组合框以更新列表
    InitSzHanComboBox();

    // 恢复原来的文本
    if (wcslen(currentText) > 0 && g_hComboSzHan)
    {
        SetWindowText(g_hComboSzHan, currentText);
    }
}

void DeleteSelectedCustomSzHanValue()
{
    if (!g_hComboSzHan) return;
    int curSel = (int)SendMessage(g_hComboSzHan, CB_GETCURSEL, 0, 0);
    if (curSel < g_nDefaultSzHanOptions)
    {
        MessageBox(g_hWndMain, L"不能删除默认选项", L"提示", MB_OK | MB_ICONINFORMATION);
        return;
    }
    wchar_t selectedText[256] = { 0 };
    SendMessage(g_hComboSzHan, CB_GETLBTEXT, curSel, (LPARAM)selectedText);
    std::wstring valueToDelete = selectedText;
    for (auto it = g_customSzHanValues.begin(); it != g_customSzHanValues.end(); ++it)
    {
        if (*it == valueToDelete)
        {
            g_customSzHanValues.erase(it);
            SaveCustomSzHanValues();
            break;
        }
    }
    InitSzHanComboBox();
    SaveSzHanComboState();
}

// 火属性组合框相关函数
void InitSzHuoComboBox()
{
    if (!g_hComboSzHuo) return;
    SendMessage(g_hComboSzHuo, CB_RESETCONTENT, 0, 0);
    for (int i = 0; i < g_nDefaultSzHuoOptions; i++)
    {
        SendMessage(g_hComboSzHuo, CB_ADDSTRING, 0, (LPARAM)g_defaultSzHuoOptions[i].name);
    }
    for (const auto& value : g_customSzHuoValues)
    {
        SendMessage(g_hComboSzHuo, CB_ADDSTRING, 0, (LPARAM)value.c_str());
    }
    SendMessage(g_hComboSzHuo, CB_SETCURSEL, 0, 0);
    wchar_t numStr[32];
    wsprintf(numStr, L"%d", g_defaultSzHuoOptions[0].value);
    SetWindowText(g_hComboSzHuo, numStr);
}

void SaveSzHuoComboState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    if (g_hComboSzHuo)
    {
        wchar_t currentText[256] = { 0 };
        GetWindowText(g_hComboSzHuo, currentText, 256);
        WritePrivateProfileString(L"SzHuoCombo", L"CurrentText", currentText, iniPath);
    }
}

void LoadSzHuoComboState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    if (g_hComboSzHuo)
    {
        wchar_t savedText[256] = { 0 };
        GetPrivateProfileString(L"SzHuoCombo", L"CurrentText", L"100", savedText, 256, iniPath);
        SetWindowText(g_hComboSzHuo, savedText);
    }
}

void LoadCustomSzHuoValues()
{
    g_customSzHuoValues.clear();
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    wchar_t customValues[1024] = { 0 };
    GetPrivateProfileString(L"SzHuoCustom", L"Values", L"", customValues, 1024, iniPath);
    if (wcslen(customValues) > 0)
    {
        wchar_t* context = NULL;
        wchar_t* token = wcstok_s(customValues, L",", &context);
        while (token)
        {
            if (_wtoi(token) > 0) g_customSzHuoValues.push_back(token);
            token = wcstok_s(NULL, L",", &context);
        }
    }
}

void SaveCustomSzHuoValues()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    if (g_customSzHuoValues.empty())
    {
        WritePrivateProfileString(L"SzHuoCustom", L"Values", L"", iniPath);
        return;
    }
    std::wstring valuesStr;
    for (size_t i = 0; i < g_customSzHuoValues.size(); i++)
    {
        if (i > 0) valuesStr += L",";
        valuesStr += g_customSzHuoValues[i];
    }
    WritePrivateProfileString(L"SzHuoCustom", L"Values", valuesStr.c_str(), iniPath);
}

void AddCustomSzHuoValue(const wchar_t* value)
{
    if (!value || wcslen(value) == 0) return;

    int val = _wtoi(value);
    if (val <= 0) return;

    // 检查是否已经是默认值
    for (int i = 0; i < g_nDefaultSzHuoOptions; i++)
    {
        if (val == g_defaultSzHuoOptions[i].value)
        {
            MessageBox(g_hWndMain,
                L"该数值是默认值，不需要再保存",
                L"提示",
                MB_OK | MB_ICONINFORMATION);
            return;
        }
    }

    // 检查是否已存在
    std::wstring valueStr = value;
    for (const auto& existing : g_customSzHuoValues)
    {
        if (existing == valueStr)
        {
            MessageBox(g_hWndMain,
                L"该数值已存在",
                L"提示",
                MB_OK | MB_ICONINFORMATION);
            return;
        }
    }

    // 保存当前组合框的文本
    wchar_t currentText[256] = { 0 };
    if (g_hComboSzHuo)
    {
        GetWindowText(g_hComboSzHuo, currentText, 256);
    }

    g_customSzHuoValues.push_back(valueStr);
    SaveCustomSzHuoValues();

    // 重新初始化组合框以更新列表
    InitSzHuoComboBox();

    // 恢复原来的文本
    if (wcslen(currentText) > 0 && g_hComboSzHuo)
    {
        SetWindowText(g_hComboSzHuo, currentText);
    }
}

void DeleteSelectedCustomSzHuoValue()
{
    if (!g_hComboSzHuo) return;
    int curSel = (int)SendMessage(g_hComboSzHuo, CB_GETCURSEL, 0, 0);
    if (curSel < g_nDefaultSzHuoOptions)
    {
        MessageBox(g_hWndMain, L"不能删除默认选项", L"提示", MB_OK | MB_ICONINFORMATION);
        return;
    }
    wchar_t selectedText[256] = { 0 };
    SendMessage(g_hComboSzHuo, CB_GETLBTEXT, curSel, (LPARAM)selectedText);
    std::wstring valueToDelete = selectedText;
    for (auto it = g_customSzHuoValues.begin(); it != g_customSzHuoValues.end(); ++it)
    {
        if (*it == valueToDelete)
        {
            g_customSzHuoValues.erase(it);
            SaveCustomSzHuoValues();
            break;
        }
    }
    InitSzHuoComboBox();
    SaveSzHuoComboState();
}

// 毒属性组合框相关函数
void InitSzDuComboBox()
{
    if (!g_hComboSzDu) return;
    SendMessage(g_hComboSzDu, CB_RESETCONTENT, 0, 0);
    for (int i = 0; i < g_nDefaultSzDuOptions; i++)
    {
        SendMessage(g_hComboSzDu, CB_ADDSTRING, 0, (LPARAM)g_defaultSzDuOptions[i].name);
    }
    for (const auto& value : g_customSzDuValues)
    {
        SendMessage(g_hComboSzDu, CB_ADDSTRING, 0, (LPARAM)value.c_str());
    }
    SendMessage(g_hComboSzDu, CB_SETCURSEL, 0, 0);
    wchar_t numStr[32];
    wsprintf(numStr, L"%d", g_defaultSzDuOptions[0].value);
    SetWindowText(g_hComboSzDu, numStr);
}

void SaveSzDuComboState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    if (g_hComboSzDu)
    {
        wchar_t currentText[256] = { 0 };
        GetWindowText(g_hComboSzDu, currentText, 256);
        WritePrivateProfileString(L"SzDuCombo", L"CurrentText", currentText, iniPath);
    }
}

void LoadSzDuComboState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    if (g_hComboSzDu)
    {
        wchar_t savedText[256] = { 0 };
        GetPrivateProfileString(L"SzDuCombo", L"CurrentText", L"100", savedText, 256, iniPath);
        SetWindowText(g_hComboSzDu, savedText);
    }
}

void LoadCustomSzDuValues()
{
    g_customSzDuValues.clear();
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    wchar_t customValues[1024] = { 0 };
    GetPrivateProfileString(L"SzDuCustom", L"Values", L"", customValues, 1024, iniPath);
    if (wcslen(customValues) > 0)
    {
        wchar_t* context = NULL;
        wchar_t* token = wcstok_s(customValues, L",", &context);
        while (token)
        {
            if (_wtoi(token) > 0) g_customSzDuValues.push_back(token);
            token = wcstok_s(NULL, L",", &context);
        }
    }
}

void SaveCustomSzDuValues()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    if (g_customSzDuValues.empty())
    {
        WritePrivateProfileString(L"SzDuCustom", L"Values", L"", iniPath);
        return;
    }
    std::wstring valuesStr;
    for (size_t i = 0; i < g_customSzDuValues.size(); i++)
    {
        if (i > 0) valuesStr += L",";
        valuesStr += g_customSzDuValues[i];
    }
    WritePrivateProfileString(L"SzDuCustom", L"Values", valuesStr.c_str(), iniPath);
}

void AddCustomSzDuValue(const wchar_t* value)
{
    if (!value || wcslen(value) == 0) return;

    int val = _wtoi(value);
    if (val <= 0) return;

    // 检查是否已经是默认值
    for (int i = 0; i < g_nDefaultSzDuOptions; i++)
    {
        if (val == g_defaultSzDuOptions[i].value)
        {
            MessageBox(g_hWndMain,
                L"该数值是默认值，不需要再保存",
                L"提示",
                MB_OK | MB_ICONINFORMATION);
            return;
        }
    }

    // 检查是否已存在
    std::wstring valueStr = value;
    for (const auto& existing : g_customSzDuValues)
    {
        if (existing == valueStr)
        {
            MessageBox(g_hWndMain,
                L"该数值已存在",
                L"提示",
                MB_OK | MB_ICONINFORMATION);
            return;
        }
    }

    // 保存当前组合框的文本
    wchar_t currentText[256] = { 0 };
    if (g_hComboSzDu)
    {
        GetWindowText(g_hComboSzDu, currentText, 256);
    }

    g_customSzDuValues.push_back(valueStr);
    SaveCustomSzDuValues();

    // 重新初始化组合框以更新列表
    InitSzDuComboBox();

    // 恢复原来的文本
    if (wcslen(currentText) > 0 && g_hComboSzDu)
    {
        SetWindowText(g_hComboSzDu, currentText);
    }
}

void DeleteSelectedCustomSzDuValue()
{
    if (!g_hComboSzDu) return;
    int curSel = (int)SendMessage(g_hComboSzDu, CB_GETCURSEL, 0, 0);
    if (curSel < g_nDefaultSzDuOptions)
    {
        MessageBox(g_hWndMain, L"不能删除默认选项", L"提示", MB_OK | MB_ICONINFORMATION);
        return;
    }
    wchar_t selectedText[256] = { 0 };
    SendMessage(g_hComboSzDu, CB_GETLBTEXT, curSel, (LPARAM)selectedText);
    std::wstring valueToDelete = selectedText;
    for (auto it = g_customSzDuValues.begin(); it != g_customSzDuValues.end(); ++it)
    {
        if (*it == valueToDelete)
        {
            g_customSzDuValues.erase(it);
            SaveCustomSzDuValues();
            break;
        }
    }
    InitSzDuComboBox();
    SaveSzDuComboState();
}

// 雷属性组合框相关函数
void InitSzLeiComboBox()
{
    if (!g_hComboSzLei) return;
    SendMessage(g_hComboSzLei, CB_RESETCONTENT, 0, 0);
    for (int i = 0; i < g_nDefaultSzLeiOptions; i++)
    {
        SendMessage(g_hComboSzLei, CB_ADDSTRING, 0, (LPARAM)g_defaultSzLeiOptions[i].name);
    }
    for (const auto& value : g_customSzLeiValues)
    {
        SendMessage(g_hComboSzLei, CB_ADDSTRING, 0, (LPARAM)value.c_str());
    }
    SendMessage(g_hComboSzLei, CB_SETCURSEL, 0, 0);
    wchar_t numStr[32];
    wsprintf(numStr, L"%d", g_defaultSzLeiOptions[0].value);
    SetWindowText(g_hComboSzLei, numStr);
}

void SaveSzLeiComboState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    if (g_hComboSzLei)
    {
        wchar_t currentText[256] = { 0 };
        GetWindowText(g_hComboSzLei, currentText, 256);
        WritePrivateProfileString(L"SzLeiCombo", L"CurrentText", currentText, iniPath);
    }
}

void LoadSzLeiComboState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    if (g_hComboSzLei)
    {
        wchar_t savedText[256] = { 0 };
        GetPrivateProfileString(L"SzLeiCombo", L"CurrentText", L"100", savedText, 256, iniPath);
        SetWindowText(g_hComboSzLei, savedText);
    }
}

void LoadCustomSzLeiValues()
{
    g_customSzLeiValues.clear();
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    wchar_t customValues[1024] = { 0 };
    GetPrivateProfileString(L"SzLeiCustom", L"Values", L"", customValues, 1024, iniPath);
    if (wcslen(customValues) > 0)
    {
        wchar_t* context = NULL;
        wchar_t* token = wcstok_s(customValues, L",", &context);
        while (token)
        {
            if (_wtoi(token) > 0) g_customSzLeiValues.push_back(token);
            token = wcstok_s(NULL, L",", &context);
        }
    }
}

void SaveCustomSzLeiValues()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");
    if (g_customSzLeiValues.empty())
    {
        WritePrivateProfileString(L"SzLeiCustom", L"Values", L"", iniPath);
        return;
    }
    std::wstring valuesStr;
    for (size_t i = 0; i < g_customSzLeiValues.size(); i++)
    {
        if (i > 0) valuesStr += L",";
        valuesStr += g_customSzLeiValues[i];
    }
    WritePrivateProfileString(L"SzLeiCustom", L"Values", valuesStr.c_str(), iniPath);
}

void AddCustomSzLeiValue(const wchar_t* value)
{
    if (!value || wcslen(value) == 0) return;

    int val = _wtoi(value);
    if (val <= 0) return;

    // 检查是否已经是默认值
    for (int i = 0; i < g_nDefaultSzLeiOptions; i++)
    {
        if (val == g_defaultSzLeiOptions[i].value)
        {
            MessageBox(g_hWndMain,
                L"该数值是默认值，不需要再保存",
                L"提示",
                MB_OK | MB_ICONINFORMATION);
            return;
        }
    }

    // 检查是否已存在
    std::wstring valueStr = value;
    for (const auto& existing : g_customSzLeiValues)
    {
        if (existing == valueStr)
        {
            MessageBox(g_hWndMain,
                L"该数值已存在",
                L"提示",
                MB_OK | MB_ICONINFORMATION);
            return;
        }
    }

    // 保存当前组合框的文本
    wchar_t currentText[256] = { 0 };
    if (g_hComboSzLei)
    {
        GetWindowText(g_hComboSzLei, currentText, 256);
    }

    g_customSzLeiValues.push_back(valueStr);
    SaveCustomSzLeiValues();

    // 重新初始化组合框以更新列表
    InitSzLeiComboBox();

    // 恢复原来的文本
    if (wcslen(currentText) > 0 && g_hComboSzLei)
    {
        SetWindowText(g_hComboSzLei, currentText);
    }
}

void DeleteSelectedCustomSzLeiValue()
{
    if (!g_hComboSzLei) return;
    int curSel = (int)SendMessage(g_hComboSzLei, CB_GETCURSEL, 0, 0);
    if (curSel < g_nDefaultSzLeiOptions)
    {
        MessageBox(g_hWndMain, L"不能删除默认选项", L"提示", MB_OK | MB_ICONINFORMATION);
        return;
    }
    wchar_t selectedText[256] = { 0 };
    SendMessage(g_hComboSzLei, CB_GETLBTEXT, curSel, (LPARAM)selectedText);
    std::wstring valueToDelete = selectedText;
    for (auto it = g_customSzLeiValues.begin(); it != g_customSzLeiValues.end(); ++it)
    {
        if (*it == valueToDelete)
        {
            g_customSzLeiValues.erase(it);
            SaveCustomSzLeiValues();
            break;
        }
    }
    InitSzLeiComboBox();
    SaveSzLeiComboState();
}

// 加载默认数值到控件
void LoadDefaultValues()
{
    // 定义默认数值
    wchar_t defaultAtkBase[] = L"172";
    wchar_t defaultMaxHP[] = L"360";       // 或 "2000"，根据你的需求
    wchar_t defaultSzHan[] = L"129";
    wchar_t defaultSzHuo[] = L"129";
    wchar_t defaultSzDu[] = L"129";
    wchar_t defaultSzLei[] = L"129";
    wchar_t defaultGunshi[] = L"100";

    // 设置到各个控件
    if (g_hComboAtkBase) SetWindowText(g_hComboAtkBase, defaultAtkBase);
    if (g_hComboMaxHP) SetWindowText(g_hComboMaxHP, defaultMaxHP);
    if (g_hComboSzHan) SetWindowText(g_hComboSzHan, defaultSzHan);
    if (g_hComboSzHuo) SetWindowText(g_hComboSzHuo, defaultSzHuo);
    if (g_hComboSzDu) SetWindowText(g_hComboSzDu, defaultSzDu);
    if (g_hComboSzLei) SetWindowText(g_hComboSzLei, defaultSzLei);
    if (g_hComboGunshi) SetWindowText(g_hComboGunshi, defaultGunshi);

    // 更新开关状态为关闭
    if (g_hCheckAtkBaseKG)
    {
        Button_SetCheck(g_hCheckAtkBaseKG, BST_UNCHECKED);
        SetWindowText(g_hCheckAtkBaseKG, L"已关闭");
    }
    if (g_hCheckMaxHPKG)
    {
        Button_SetCheck(g_hCheckMaxHPKG, BST_UNCHECKED);
        SetWindowText(g_hCheckMaxHPKG, L"已关闭");
    }
    if (g_hCheckSzGroupKG)
    {
        Button_SetCheck(g_hCheckSzGroupKG, BST_UNCHECKED);
        SetWindowText(g_hCheckSzGroupKG, L"已关闭");
    }
    if (g_hCheckInfHPKG)
    {
        Button_SetCheck(g_hCheckInfHPKG, BST_UNCHECKED);
        SetWindowText(g_hCheckInfHPKG, L"已关闭");
    }

    // 更新只读状态
    UpdateSZControlState();
    UpdateMaxHPSZControlState();
    UpdateSzGroupSZControlState();
}

// 血量组合框初始化
void InitXueliangComboBox()
{
    if (!g_hComboXueliang) return;

    // 清空组合框
    SendMessage(g_hComboXueliang, CB_RESETCONTENT, 0, 0);

    // 添加默认选项
    for (int i = 0; i < g_nDefaultXueliangOptions; i++)
    {
        SendMessage(g_hComboXueliang, CB_ADDSTRING, 0, (LPARAM)g_defaultXueliangOptions[i].name);
    }

    // 添加自定义数值
    for (const auto& value : g_customXueliangValues)
    {
        SendMessage(g_hComboXueliang, CB_ADDSTRING, 0, (LPARAM)value.c_str());
    }
}

// 设置血量的主要功能
void SetXueliangFunction()
{
    // 检查是否正在设置快捷键，如果是则阻止执行
    if (g_bHotkeyProcessingBlocked || g_bHotkeyDialogActive)
    {
        return;
    }

    // 获取血量组合框的值
    wchar_t szXueliang[32] = { 0 };
    if (g_hComboXueliang)
    {
        GetWindowText(g_hComboXueliang, szXueliang, 32);
    }

    // 获取血上限组合框的值
    wchar_t szMaxHP[32] = { 0 };
    if (g_hComboMaxHP)
    {
        GetWindowText(g_hComboMaxHP, szMaxHP, 32);
    }

    int xueliang = _wtoi(szXueliang);
    int maxHP = _wtoi(szMaxHP);

    // 检查是否为空
    if (wcslen(szXueliang) == NULL)
    {
        MessageBox(g_hWndMain,
            L"请先输入血量数值！",
            L"提示",
            MB_OK | MB_ICONWARNING);
        return;
    }

    // 检查血量是否大于血上限
    if (xueliang > maxHP)
    {
        MessageBox(g_hWndMain,
            L"当前血量大于血上限，请重新输入！",
            L"提示",
            MB_OK | MB_ICONWARNING);
        return;
    }

    // 第一步：按照血量组合框中的数字重命名血上限文件
    wchar_t tempFileName1[100] = { 0 };
    wsprintf(tempFileName1, L"%d", xueliang);

    // 保存当前的血上限文件名
    wchar_t originalMaxHPFile[MAX_PATH];
    wcscpy_s(originalMaxHPFile, g_szMaxHPFileName);

    // 重命名为血量值
    if (RenameSingleFile(L"_maxHP_", tempFileName1, g_szMaxHPFileName))
    {
        // 执行一次血上限操作（会按Ctrl+F10）
        SimulateCtrlF10();
        Sleep(50);  // 稍作等待
    }

    // 第二步：按照血上限组合框中的数字重命名回血上限文件
    wchar_t tempFileName2[100] = { 0 };
    wsprintf(tempFileName2, L"%d", maxHP);

    if (RenameSingleFile(L"_maxHP_", tempFileName2, g_szMaxHPFileName))
    {
        // 再执行一次血上限操作
        SimulateCtrlF10();
    }

    // 完成后闪烁窗口提示
    FlashWindow(g_hWndMain, TRUE);
}

// 血量快捷键触发函数
void TriggerXueliangWithHotkey()
{
    // 检查是否正在设置快捷键，如果是则阻止执行
    if (g_bHotkeyProcessingBlocked || g_bHotkeyDialogActive)
    {
        return;
    }

    SetXueliangFunction();
    FlashWindow(g_hWndMain, TRUE);
}

// 更新血量快捷键显示
void UpdateXueliangHotkeyDisplay()
{
    if (g_hEditXueliangKJJ)
    {
        wchar_t hotkeyText[256] = { 0 };
        GetHotkeyDisplayName(g_modifiersXueliang, g_vkXueliangHotkey, hotkeyText, 256);
        SetWindowText(g_hEditXueliangKJJ, hotkeyText);
    }
}

// 加载自定义血量数值
void LoadCustomXueliangValues()
{
    g_customXueliangValues.clear();

    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    wchar_t customValues[1024] = { 0 };
    GetPrivateProfileString(L"XueliangCustom", L"Values", L"", customValues, 1024, iniPath);

    if (wcslen(customValues) > 0)
    {
        wchar_t* context = NULL;
        wchar_t* token = wcstok_s(customValues, L",", &context);

        while (token)
        {
            if (_wtoi(token) > 0)
            {
                g_customXueliangValues.push_back(token);
            }
            token = wcstok_s(NULL, L",", &context);
        }
    }
}

// 保存自定义血量数值
void SaveCustomXueliangValues()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    if (g_customXueliangValues.empty())
    {
        WritePrivateProfileString(L"XueliangCustom", L"Values", L"", iniPath);
        return;
    }

    std::wstring valuesStr;
    for (size_t i = 0; i < g_customXueliangValues.size(); i++)
    {
        if (i > 0) valuesStr += L",";
        valuesStr += g_customXueliangValues[i];
    }

    WritePrivateProfileString(L"XueliangCustom", L"Values", valuesStr.c_str(), iniPath);
}

// 添加自定义血量数值
void AddCustomXueliangValue(const wchar_t* value)
{
    if (!value || wcslen(value) == 0) return;

    int val = _wtoi(value);
    if (val <= 0) return;

    // 检查是否已经是默认值
    for (int i = 0; i < g_nDefaultXueliangOptions; i++)
    {
        if (val == g_defaultXueliangOptions[i].value)
        {
            MessageBox(g_hWndMain,
                L"该数值是默认值，不需要再保存",
                L"提示",
                MB_OK | MB_ICONINFORMATION);
            return;
        }
    }

    // 检查是否已存在
    std::wstring valueStr = value;
    for (const auto& existing : g_customXueliangValues)
    {
        if (existing == valueStr)
        {
            MessageBox(g_hWndMain,
                L"该数值已存在",
                L"提示",
                MB_OK | MB_ICONINFORMATION);
            return;
        }
    }

    // 保存当前组合框的文本
    wchar_t currentText[256] = { 0 };
    if (g_hComboXueliang)
    {
        GetWindowText(g_hComboXueliang, currentText, 256);
    }

    g_customXueliangValues.push_back(valueStr);
    SaveCustomXueliangValues();

    // 重新初始化组合框以更新列表
    InitXueliangComboBox();

    // 恢复原来的文本
    if (wcslen(currentText) > 0 && g_hComboXueliang)
    {
        SetWindowText(g_hComboXueliang, currentText);
    }
}

// 保存血量组合框状态
void SaveXueliangComboState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    if (g_hComboXueliang)
    {
        wchar_t currentText[256] = { 0 };
        GetWindowText(g_hComboXueliang, currentText, 256);
        WritePrivateProfileString(L"XueliangCombo", L"CurrentText", currentText, iniPath);
    }
}

// 加载血量组合框状态
void LoadXueliangComboState()
{
    wchar_t iniPath[MAX_PATH];
    wcscpy_s(iniPath, MAX_PATH, g_szExePath);
    wcscat_s(iniPath, MAX_PATH, L"b1-mini-trainer.ini");

    if (g_hComboXueliang)
    {
        wchar_t savedText[256] = { 0 };
        GetPrivateProfileString(L"XueliangCombo", L"CurrentText", L"169", savedText, 256, iniPath);
        SetWindowText(g_hComboXueliang, savedText);
    }
}

// 删除选中的自定义血量数值
void DeleteSelectedCustomXueliangValue()
{
    if (!g_hComboXueliang) return;

    int curSel = (int)SendMessage(g_hComboXueliang, CB_GETCURSEL, 0, 0);
    if (curSel < g_nDefaultXueliangOptions)
    {
        MessageBox(g_hWndMain, L"不能删除默认选项", L"提示", MB_OK | MB_ICONINFORMATION);
        return;
    }

    wchar_t selectedText[256] = { 0 };
    SendMessage(g_hComboXueliang, CB_GETLBTEXT, curSel, (LPARAM)selectedText);

    std::wstring valueToDelete = selectedText;
    for (auto it = g_customXueliangValues.begin(); it != g_customXueliangValues.end(); ++it)
    {
        if (*it == valueToDelete)
        {
            g_customXueliangValues.erase(it);
            SaveCustomXueliangValues();
            break;
        }
    }

    InitXueliangComboBox();
}

// 程序入口点
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
    LPSTR lpCmdLine, int nCmdShow)
{
    // ================ 新增：单实例检查 ================
    // 创建一个唯一命名的互斥体
    HANDLE hMutex = CreateMutex(NULL, TRUE, L"XiaoFengling_WM_Program_Instance");
    if (hMutex == NULL || GetLastError() == ERROR_ALREADY_EXISTS)
    {
        // 互斥体已存在，说明程序已经在运行
        if (hMutex)
        {
            CloseHandle(hMutex);
        }

        // 查找已运行的窗口
        HWND hExistingWnd = FindWindow(NULL, L"小风灵（作者：尖奕）");
        if (hExistingWnd)
        {
            // 恢复窗口（如果最小化）
            if (IsIconic(hExistingWnd))
            {
                ShowWindow(hExistingWnd, SW_RESTORE);
            }

            // 激活窗口
            SetForegroundWindow(hExistingWnd);
            SetActiveWindow(hExistingWnd);
            BringWindowToTop(hExistingWnd);
        }
        else
        {
            // 如果找不到窗口，显示提示信息
            MessageBox(NULL,
                L"小风灵程序已经正在运行，无需再多运行一个！",
                L"提示",
                MB_OK | MB_ICONINFORMATION);
        }

        return 0; // 退出当前实例
    }
    // ================ 单实例检查结束 ================

    // 创建颜色刷子
    g_hGrayBrush = CreateSolidBrush(RGB(200, 200, 200));
    g_hWhiteBrush = CreateSolidBrush(RGB(255, 255, 255));

    // 检查文件
    if (!CheckAndInitializeAllFiles())
    {
        MessageBox(NULL,
            L"缺少必要的文件！\n程序将退出。",
            L"错误",
            MB_ICONERROR | MB_OK);

        // 清理互斥体
        CloseHandle(hMutex);
        return 1;
    }

    // 显示主对话框
    DialogBox(hInstance,
        MAKEINTRESOURCE(IDD_DIALOG1),
        NULL,
        DialogProc);

    // 清理资源（已经在WM_DESTROY中处理了刷子）
    // 关闭互斥体
    if (hMutex)
    {
        CloseHandle(hMutex);
    }

    return 0;
}