#include "trainer.h"
#include "backend.h"
#include "hotkeys.h"
#include <algorithm>
#include <cwctype>

bool TrainerController::initialize()
{
    if (initialized) return true;
    bool firstRun = config.loadNumbers(numbers, profile);
    hotkeys.load();
    // 与入口的补文件不同，读到非首启配置后，第二次检查不能补建。
    if (!mod.checkFiles(firstRun)) {
        // 允许补齐文件后重试，不能再次追加本轮读入的常用值。
        for (auto& n : numbers) n.custom.clear();
        return false;
    }
    config.loadLast(numbers);
    if (firstRun) {
        selectProfile(L"默认");
    } else {
        // 恢复时匹配不到名称只回填“默认”，不能覆盖刚读出的最近数值。
        auto names = config.profileNames();
        auto found = std::find_if(names.begin(), names.end(), [this](const auto& s) {
            return std::equal(s.begin(), s.end(), profile.begin(), profile.end(),
                [](wchar_t a, wchar_t b) { return std::towlower(a) == std::towlower(b); });
        });
        if (!profile.empty() && found != names.end()) {
            config.loadSavedValues(profile, numbers);
            profile = *found;
        } else {
            profile = L"默认";
        }
    }
    initialized = true;
    return true;
}

void TrainerController::shutdown()
{
    for (Field field : {Staff, HP}) {
        config.saveText(numbers[field]);
        config.saveCustom(numbers[field]);
    }
    for (int i = Atk; i <= Thunder; ++i) config.saveText(numbers[i]);
    for (int i = Atk; i <= Thunder; ++i) config.saveCustom(numbers[i]);
    // 原版 WM_CLOSE 连写两轮，首轮失败时仍有第二次写入机会。
    for (int repeat = 0; repeat < 2; ++repeat) {
        hotkeys.save();
        config.saveProgram(numbers, profile);
    }
    mod.restoreFiles();
}

std::vector<std::wstring> TrainerController::choices(Field field) const
{
    if (field == Profile) return config.profileNames();
    const auto& n = numbers[field];
    std::vector<std::wstring> result;
    for (int value : n.presets) result.push_back(std::to_wstring(value));
    result.insert(result.end(), n.custom.begin(), n.custom.end());
    return result;
}

void TrainerController::changeInput(Field field, const std::wstring& value, bool selected)
{
    if (field == Profile) {
        if (selected || value == L"默认") selectProfile(value);
        else profile = value;
    } else {
        numbers[field].text = value;
        if (selected && field == Staff) config.saveText(numbers[Staff]);
    }
}

void TrainerController::selectProfile(const std::wstring& name)
{
    profile = name;
    if (name == L"默认") {
        for (int i = Atk; i <= Staff; ++i) numbers[i].text = numbers[i].initial;
    } else {
        config.loadSavedValues(profile, numbers);
    }
}

Feedback TrainerController::editProfile(bool remove, bool confirmed)
{
    if (profile.empty()) return {remove ? L"请先选择要删除的配置" : L"请输入一个名称（在组合框中输入）"};
    if (profile == L"默认") return {remove ? L"不能删除\"默认\"选项！" : L"不能保存到\"默认\"选项！\n请使用其他名称保存您的配置。"};
    bool exists = config.hasProfile(profile);
    if (remove && !exists) return {L"库中没有名称为 \"" + profile + L"\" 的配置，请保存后再删除！"};
    if (exists && !confirmed) {
        auto question = remove ? L"确定要删除名称为 \"" + profile + L"\" 的配置吗？" :
                                 L"名称 \"" + profile + L"\" 已存在，是否覆盖？";
        return {question, remove ? L"确认删除" : L"确认覆盖", Feedback::Confirm};
    }
    if (!config.writeProfile(profile, numbers, remove)) {
        return {remove ? L"删除失败，请检查配置文件权限！" : L"保存失败，请检查配置文件权限！", L"错误"};
    }
    if (remove) selectProfile(L"默认");
    return {remove ? L"删除成功！" : exists ? L"覆盖保存成功！" : L"保存成功！", L"成功", Feedback::Changed};
}

Feedback TrainerController::edit(Field field, bool remove, bool confirmed)
{
    if (field == Profile) return editProfile(remove, confirmed);
    auto& n = numbers[field];
    if (n.text.empty()) return {remove ? L"请选择或输入要删除的数值" : L"请输入要保存的数值"};
    wchar_t* end;
    long value = wcstol(n.text.c_str(), &end, 10);
    if (*end || end == n.text.c_str() || (field == HP && value <= 0))
        return {field == HP ? L"请输入有效的正数" : L"请输入有效的数字"};
    if (!remove && field != HP && (value < 0 || value > 108000)) return {L"请输入0-108000之间的数字"};
    for (int preset : n.presets) {
        // 原火属性选项显示 79，默认值检查使用 99。
        if (value == (field == Fire && preset == 79 ? 99 : preset))
            return {remove ? L"不能删除默认选项" : L"该数值是默认值，请从下拉列表中选择"};
    }
    auto it = std::find(n.custom.begin(), n.custom.end(), n.text);
    if (remove) {
        if (it == n.custom.end()) return {L"该数值不存在于自定义列表中"};
        if (!confirmed) return {L"确定要删除数值 " + n.text + L" 吗？", L"确认删除", Feedback::Confirm};
        n.custom.erase(it);
        n.text.clear();
        config.saveCustom(n);
    } else {
        if (it != n.custom.end()) return {L"该数值已存在"};
        // 旧版外层允许 0 并提示成功，内层只写入正数。
        if (value > 0) {
            n.custom.push_back(n.text);
            config.saveCustom(n);
        }
    }
    return {remove ? L"删除成功！" : L"保存成功！", L"提示", Feedback::Changed};
}

int TrainerController::normalized(int field)
{
    auto& text = numbers[field].text;
    int raw = std::wcstol(text.c_str(), nullptr, 10);
    int value = std::clamp(raw, 0, 108000);
    if (field != Staff || raw != value) text = std::to_wstring(value);
    return value;
}

const wchar_t* TrainerController::applyHealth(const std::function<void()>& flash)
{
    int current = std::wcstol(numbers[HP].text.c_str(), nullptr, 10);
    int limit = std::wcstol(numbers[MaxHP].text.c_str(), nullptr, 10);
    if (numbers[HP].text.empty()) return L"请先输入血量数值！";
    if (current > limit) return L"当前血量大于血上限，请重新输入！";
    mod.setHealth(current, limit);
    flash();
    return nullptr;
}

const wchar_t* TrainerController::execute(Action action, bool fromHotkey, const std::function<void()>& flash)
{
    const wchar_t* warning = nullptr;
    switch (action) {
    case Speed:
        mod.speed();
        flash();
        break;
    case Focus:
        if (mod.setStaff(normalized(Staff))) flash();
        // 即使棍势改名失败，热键路径仍设置血量。
        if (fromHotkey) warning = applyHealth(flash);
        break;
    case Health:
        warning = applyHealth(flash);
        break;
    case Attack:
    case MaxHealth:
    case Elements:
    case Infinite: {
        bool on = !enabled[action];
        std::array<int, 4> values{};
        if (on && action == Elements) {
            for (int i = Cold; i <= Thunder; ++i) values[i - Cold] = normalized(i);
        } else if (on && action != Infinite) {
            values[0] = normalized(action == Attack ? Atk : MaxHP);
        }
        if (mod.toggle(action, on, values)) {
            enabled[action] = on;
            config.saveState(action, on, numbers);
        }
        break;
    }
    case ActionCount:
        return nullptr;
    }
    if (fromHotkey) flash();
    return warning;
}
