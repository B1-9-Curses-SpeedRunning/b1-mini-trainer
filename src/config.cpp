#include "config.h"
#include <windows.h>

namespace {
constexpr const wchar_t* states[] = {L"AtkBaseState", L"MaxHPState", L"SzGroupState", L"InfHPState", L"GunshiState"};
constexpr Action owners[] = {Attack, MaxHealth, Elements, Elements, Elements, Elements, Focus};

// 历史 INI 按非空字段顺序填充，跳过开头、结尾和连续的逗号。
std::vector<std::wstring> splitValues(const std::wstring& values)
{
    std::vector<std::wstring> result;
    auto pos = values.find_first_not_of(L',');
    while (pos != std::wstring::npos) {
        auto end = values.find(L',', pos);
        result.push_back(values.substr(pos, end - pos));
        pos = values.find_first_not_of(L',', end);
    }
    return result;
}
}

unsigned ConfigStore::readInt(const wchar_t* section, const wchar_t* key, unsigned fallback) const
{
    return GetPrivateProfileInt(section, key, fallback, ini.c_str());
}

void ConfigStore::writeInt(const wchar_t* section, const wchar_t* key, unsigned value) const
{
    write(section, key, std::to_wstring(int(value)).c_str());
}

std::wstring ConfigStore::read(const std::wstring& section, const wchar_t* key, const wchar_t* fallback, unsigned size) const
{
    wchar_t value[1024];
    GetPrivateProfileString(section.c_str(), key, fallback, value, size, ini.c_str());
    return value;
}

bool ConfigStore::write(const std::wstring& section, const wchar_t* key, const wchar_t* value) const
{
    return WritePrivateProfileString(section.c_str(), key, value, ini.c_str());
}

void ConfigStore::saveCustom(const Number& n) const
{
    std::wstring joined;
    for (const auto& value : n.custom) {
        if (!joined.empty()) joined += L',';
        joined += value;
    }
    write(std::wstring(n.section) + L"Custom", L"Values", joined.c_str());
}

void ConfigStore::loadSavedValues(const std::wstring& profile, Numbers& numbers) const
{
    int field = Atk;
    for (auto& token : splitValues(read(L"SavedValues", profile.c_str()))) {
        numbers[field++].text = std::move(token);
        if (field > Staff) break;
    }
}

bool ConfigStore::loadNumbers(Numbers& numbers, std::wstring& profile) const
{
    constexpr const wchar_t* fallback[] = {L"1",L"300",L"100",L"100",L"100",L"100",L"100",L"169"};
    for (int i = Atk; i <= HP; ++i) {
        auto& n = numbers[i];
        auto values = read(std::wstring(n.section) + L"Custom", L"Values");
        for (auto& token : splitValues(values))
            if (std::wcstol(token.c_str(), nullptr, 10) > 0) n.custom.push_back(std::move(token));
        n.text = read(std::wstring(n.section) + L"Combo", L"CurrentText", fallback[i], 256);
    }
    bool firstRun = readInt(L"State", L"FirstRun", 1) == 1;
    profile = read(L"State", L"ComboCurrentText", L"", 256);
    return firstRun;
}

std::vector<std::wstring> ConfigStore::profileNames() const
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

void ConfigStore::loadLast(Numbers& numbers) const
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
}

bool ConfigStore::hasProfile(const std::wstring& profile) const
{
    return !read(L"SavedValues", profile.c_str()).empty();
}

bool ConfigStore::writeProfile(const std::wstring& profile, const Numbers& numbers, bool remove) const
{
    if (remove) return write(L"SavedValues", profile.c_str(), nullptr);
    std::wstring joined;
    for (int i = Atk; i <= Staff; ++i) {
        if (i) joined += L',';
        joined += numbers[i].text.substr(0,31);
    }
    return write(L"SavedValues", profile.c_str(), joined.c_str());
}

void ConfigStore::saveText(const Number& n) const
{
    write(std::wstring(n.section) + L"Combo", L"CurrentText", n.text.c_str());
}

void ConfigStore::saveState(Action action, bool on, const Numbers& numbers) const
{
    if (action != Focus) write(states[action], L"SwitchOn", on ? L"1" : L"0");
    for (int i = Atk; i <= Staff; ++i) {
        const auto& n = numbers[i];
        if (owners[i] == action && !n.text.empty()) write(states[action], n.lastKey, n.text.substr(0,31).c_str());
    }
}

void ConfigStore::saveProgram(const Numbers& numbers, const std::wstring& profile) const
{
    for (auto key : {L"FirstRun", L"AtkBaseSwitch", L"MaxHPSwitch", L"SzGroupSwitch", L"InfHPSwitch"})
        write(L"State", key, L"0");
    write(L"State", L"ComboCurrentText", profile.c_str());
    for (auto action : {Attack, MaxHealth, Elements, Infinite, Focus}) saveState(action, false, numbers);
}
