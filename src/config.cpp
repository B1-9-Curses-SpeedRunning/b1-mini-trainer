#include "trainer.h"
#include <algorithm>

Number numbers[Profile] = {
    {L"AtkBase",  L"172", L"LastNumber",    {1,172,217,108000}},
    {L"MaxHP",    L"360", L"LastNumber",    {300,360,2000,108000}},
    {L"SzHan",    L"129", L"LastNumberHan", {0,114,117,129}},
    {L"SzHuo",    L"129", L"LastNumberHuo", {0,79,117,129}},
    {L"SzDu",     L"129", L"LastNumberDu",  {0,49,96,129}},
    {L"SzLei",    L"129", L"LastNumberLei", {27,36,81,129}},
    {L"Gunshi",   L"100", L"LastNumber",    {100,210,330,480,880}},
    {L"Xueliang", L"169", nullptr,         {169,300,360,666}}
};
std::wstring ini;
std::wstring profile;
bool firstRun = true;

namespace {
constexpr const wchar_t* states[] = {L"AtkBaseState", L"MaxHPState", L"SzGroupState", L"InfHPState", L"GunshiState"};
constexpr Action owners[] = {Attack, MaxHealth, Elements, Elements, Elements, Elements, Focus};

std::wstring read(const std::wstring& section, const wchar_t* key, const wchar_t* fallback = L"", DWORD size = 1024)
{
    wchar_t value[1024];
    GetPrivateProfileString(section.c_str(), key, fallback, value, size, ini.c_str());
    return value;
}

bool write(const std::wstring& section, const wchar_t* key, const wchar_t* value)
{
    return WritePrivateProfileString(section.c_str(), key, value, ini.c_str());
}

void saveCustom(int i)
{
    const auto& n = numbers[i];
    std::wstring joined;
    for (const auto& value : n.custom) {
        if (!joined.empty()) joined += L',';
        joined += value;
    }
    write(std::wstring(n.section) + L"Custom", L"Values", joined.c_str());
}

void loadSavedValues()
{
    auto saved = read(L"SavedValues", profile.c_str());
    // wcstok_s 会跳过空字段，这是已有配置的解析规则。
    wchar_t* next = nullptr;
    wchar_t* token = wcstok_s(saved.data(), L",", &next);
    for (int i = Atk; i <= Staff && token; ++i) {
        numbers[i].text = token;
        token = wcstok_s(nullptr, L",", &next);
    }
}

bool inform(const std::wstring& message)
{
    MessageBox(mainWindow, message.c_str(), L"提示", MB_OK | MB_ICONINFORMATION);
    return false;
}
}

void loadNumbers()
{
    constexpr const wchar_t* fallback[] = {L"1",L"300",L"100",L"100",L"100",L"100",L"100",L"169"};
    for (int i = Atk; i <= HP; ++i) {
        auto& n = numbers[i];
        auto values = read(std::wstring(n.section) + L"Custom", L"Values");
        wchar_t* next = nullptr;
        for (auto token = wcstok_s(values.data(), L",", &next); token; token = wcstok_s(nullptr, L",", &next))
            if (_wtoi(token) > 0) n.custom.emplace_back(token);
        n.text = read(std::wstring(n.section) + L"Combo", L"CurrentText", fallback[i], 256);
    }
    firstRun = GetPrivateProfileInt(L"State", L"FirstRun", 1, ini.c_str()) == 1;
    profile = read(L"State", L"ComboCurrentText", L"", 256);
}

std::vector<std::wstring> profileNames()
{
    std::vector<std::wstring> names{L"默认"};
    wchar_t entries[4096]{};
    GetPrivateProfileSection(L"SavedValues", entries, 4096, ini.c_str());
    for (auto entry = entries; *entry; entry += wcslen(entry) + 1) {
        auto equal = wcschr(entry, L'=');
        if (equal && equal-entry < 256) names.emplace_back(entry, equal);
    }
    return names;
}

void selectProfile(const std::wstring& name)
{
    profile = name;
    if (name == L"默认") {
        for (int i = Atk; i <= Staff; ++i) numbers[i].text = numbers[i].initial;
    } else {
        loadSavedValues();
    }
}

void loadProfile()
{
    for (int i = Atk; i <= Staff; ++i) {
        auto& n = numbers[i];
        n.text = read(states[owners[i]], n.lastKey, i == MaxHP ? L"360" : L"0", 32);
    }
    auto& limit = numbers[MaxHP].text;
    if (limit.empty() || limit == L"0") {
        limit = L"360";
        write(states[MaxHealth], L"LastNumber", limit.c_str());
    }
    if (firstRun) {
        selectProfile(L"默认");
    } else {
        // 恢复时匹配不到名称只回填“默认”，不能覆盖刚读出的最近数值。
        auto names = profileNames();
        auto found = std::find_if(names.begin(), names.end(), [](const auto& s) {
            return !_wcsicmp(s.c_str(), profile.c_str());
        });
        if (!profile.empty() && found != names.end()) {
            loadSavedValues();
            profile = *found;
        } else {
            profile = L"默认";
        }
    }
    firstRun = false;
}

bool editProfile(bool remove)
{
    if (profile.empty()) return inform(remove ? L"请先选择要删除的配置" : L"请输入一个名称（在组合框中输入）");
    if (profile == L"默认") return inform(remove ? L"不能删除\"默认\"选项！" : L"不能保存到\"默认\"选项！\n请使用其他名称保存您的配置。");
    bool exists = !read(L"SavedValues", profile.c_str()).empty();
    if (remove && !exists) return inform(L"库中没有名称为 \"" + profile + L"\" 的配置，请保存后再删除！");
    if (exists) {
        auto question = remove ? L"确定要删除名称为 \"" + profile + L"\" 的配置吗？" :
                                 L"名称 \"" + profile + L"\" 已存在，是否覆盖？";
        if (MessageBox(mainWindow, question.c_str(), remove ? L"确认删除" : L"确认覆盖",
                       MB_YESNO | MB_DEFBUTTON2 | (remove ? MB_ICONWARNING : MB_ICONQUESTION)) != IDYES)
            return false;
    }
    std::wstring joined;
    for (int i = Atk; i <= Staff; ++i) {
        if (i) joined += L',';
        joined += numbers[i].text.substr(0,31);
    }
    if (!write(L"SavedValues", profile.c_str(), remove ? nullptr : joined.c_str())) {
        MessageBox(mainWindow, remove ? L"删除失败，请检查配置文件权限！" : L"保存失败，请检查配置文件权限！",
                   L"错误", MB_OK | MB_ICONERROR);
        return false;
    }
    MessageBox(mainWindow, remove ? L"删除成功！" : exists ? L"覆盖保存成功！" : L"保存成功！",
               L"成功", MB_OK | MB_ICONINFORMATION);
    if (remove) selectProfile(L"默认");
    return true;
}

bool editCustom(Field field, bool remove)
{
    auto& n = numbers[field];
    if (n.text.empty()) return inform(remove ? L"请选择或输入要删除的数值" : L"请输入要保存的数值");
    wchar_t* end;
    long value = wcstol(n.text.c_str(), &end, 10);
    if (*end || end == n.text.c_str() || (field == HP && value <= 0))
        return inform(field == HP ? L"请输入有效的正数" : L"请输入有效的数字");
    if (!remove && field != HP && (value < 0 || value > 108000)) return inform(L"请输入0-108000之间的数字");
    for (int preset : n.presets) {
        // 原火属性选项显示 79，默认值检查使用 99。
        if (value == (field == Fire && preset == 79 ? 99 : preset))
            return inform(remove ? L"不能删除默认选项" : L"该数值是默认值，请从下拉列表中选择");
    }
    auto it = std::find(n.custom.begin(), n.custom.end(), n.text);
    if (remove) {
        if (it == n.custom.end()) return inform(L"该数值不存在于自定义列表中");
        if (MessageBox(mainWindow, (L"确定要删除数值 " + n.text + L" 吗？").c_str(), L"确认删除",
                       MB_YESNO | MB_ICONQUESTION) != IDYES) return false;
        n.custom.erase(it);
        n.text.clear();
        saveCustom(field);
    } else {
        if (it != n.custom.end()) return inform(L"该数值已存在");
        // 旧版外层允许 0 并提示成功，内层只写入正数。
        if (_wtoi(n.text.c_str()) > 0) {
            n.custom.push_back(n.text);
            saveCustom(field);
        }
    }
    inform(remove ? L"删除成功！" : L"保存成功！");
    return true;
}

void saveText(Field field)
{
    const auto& n = numbers[field];
    write(std::wstring(n.section) + L"Combo", L"CurrentText", n.text.c_str());
}

void saveState(Action action)
{
    if (action != Focus) write(states[action], L"SwitchOn", enabled[action] ? L"1" : L"0");
    for (int i = Atk; i <= Staff; ++i) {
        const auto& n = numbers[i];
        if (owners[i] == action && !n.text.empty()) write(states[action], n.lastKey, n.text.substr(0,31).c_str());
    }
}

void saveAll()
{
    for (Field field : {Staff, HP}) {
        saveText(field);
        saveCustom(field);
    }
    for (int i = Atk; i <= Thunder; ++i) saveText(static_cast<Field>(i));
    for (int i = Atk; i <= Thunder; ++i) saveCustom(i);
    std::fill_n(enabled, ActionCount, false);
    // 保留旧关闭路径中的两轮写入。
    for (int repeat = 0; repeat < 2; ++repeat) {
        saveHotkeys();
        for (auto key : {L"FirstRun", L"AtkBaseSwitch", L"MaxHPSwitch", L"SzGroupSwitch", L"InfHPSwitch"})
            write(L"State", key, L"0");
        write(L"State", L"ComboCurrentText", profile.c_str());
        for (auto action : {Attack, MaxHealth, Elements, Infinite, Focus}) saveState(action);
    }
}
