#include "trainer.h"

bool initialize()
{
    loadNumbers();
    initHotkeys();
    if (!checkFiles()) return false;
    loadProfile();
    registerInitialHotkeys();
    return true;
}

void shutdownClient()
{
    saveAll();
    restoreFiles();
    unregisterHotkeys();
}

std::vector<std::wstring> choices(Field field)
{
    if (field == Profile) return profileNames();
    const auto& n = numbers[field];
    std::vector<std::wstring> result;
    for (int value : n.presets) result.push_back(std::to_wstring(value));
    result.insert(result.end(), n.custom.begin(), n.custom.end());
    return result;
}

void changeInput(Field field, const std::wstring& value, bool selected)
{
    if (field == Profile) {
        if (selected || value == L"默认") selectProfile(value);
        else profile = value;
    } else {
        numbers[field].text = value;
        if (selected && field == Staff) saveText(Staff);
    }
}
