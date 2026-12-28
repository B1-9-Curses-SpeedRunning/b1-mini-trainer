#pragma once
#include "client.h"
#include <array>
#include <filesystem>
#include <vector>

struct Number {
    const wchar_t* section;
    const wchar_t* initial;
    const wchar_t* lastKey;
    std::vector<int> presets;
    std::wstring text;
    std::vector<std::wstring> custom;
};

using Numbers = std::array<Number, Profile>;

class ConfigStore {
public:
    explicit ConfigStore(const std::filesystem::path& directory) : ini(directory / L"b1-mini-trainer.ini") {}

    bool loadNumbers(Numbers& numbers, std::wstring& profile) const;
    void loadLast(Numbers& numbers) const;
    void loadSavedValues(const std::wstring& profile, Numbers& numbers) const;
    std::vector<std::wstring> profileNames() const;
    bool hasProfile(const std::wstring& profile) const;
    bool writeProfile(const std::wstring& profile, const Numbers& numbers, bool remove) const;
    void saveText(const Number& n) const;
    void saveCustom(const Number& n) const;
    void saveState(Action action, bool on, const Numbers& numbers) const;
    void saveProgram(const Numbers& numbers, const std::wstring& profile) const;
    unsigned readInt(const wchar_t* section, const wchar_t* key, unsigned fallback) const;
    void writeInt(const wchar_t* section, const wchar_t* key, unsigned value) const;

private:
    const std::filesystem::path ini;
    std::wstring read(const std::wstring& section, const wchar_t* key,
                      const wchar_t* fallback = L"", unsigned size = 1024) const;
    bool write(const std::wstring& section, const wchar_t* key, const wchar_t* value) const;
};
