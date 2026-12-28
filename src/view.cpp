#include "trainer.h"
#include "win32.h"
#include "resource.h"
#include "trainer-ui.h"
#include <commctrl.h>
#include <string_view>

HWND mainWindow;

namespace {
using Text = slint::SharedString;
using Options = std::shared_ptr<slint::Model<Text>>;

Text utf8(std::wstring_view value)
{
    if (value.empty()) return {};
    int len = static_cast<int>(value.size());
    std::string out(WideCharToMultiByte(CP_UTF8, 0, value.data(), len, nullptr, 0, nullptr, nullptr), 0);
    WideCharToMultiByte(CP_UTF8, 0, value.data(), len, out.data(), int(out.size()), nullptr, nullptr);
    return Text(std::string_view(out));
}

std::wstring wide(std::string_view value)
{
    if (value.empty()) return {};
    int len = static_cast<int>(value.size());
    std::wstring out(MultiByteToWideChar(CP_UTF8, 0, value.data(), len, nullptr, 0), 0);
    MultiByteToWideChar(CP_UTF8, 0, value.data(), len, out.data(), int(out.size()));
    return out;
}

struct View {
    slint::ComponentHandle<Trainer> ui = Trainer::create();
    const Client& client = ui->global<Client>();
    std::shared_ptr<slint::VectorModel<Text>> values = std::make_shared<slint::VectorModel<Text>>();
    std::shared_ptr<slint::VectorModel<Options>> lists = std::make_shared<slint::VectorModel<Options>>();
    std::shared_ptr<slint::VectorModel<int>> selected = std::make_shared<slint::VectorModel<int>>();
    std::shared_ptr<slint::VectorModel<Shortcut>> keys = std::make_shared<slint::VectorModel<Shortcut>>();

    void refreshList(int i)
    {
        auto list = std::make_shared<slint::VectorModel<Text>>();
        for (const auto& s : choices(Field(i))) list->push_back(utf8(s));
        lists->set_row_data(i, list);
    }

    void syncValues()
    {
        for (int i = Atk; i <= Profile; ++i) {
            auto value = utf8(i == Profile ? profile : numbers[i].text);
            auto list = lists->row_data(i).value();
            int index = 0;
            while (index < int(list->row_count()) && list->row_data(index) != value) ++index;
            if (index == int(list->row_count())) index = -1;
            if (selected->row_data(i) != index) selected->set_row_data(i, index);
            if (values->row_data(i) != value) values->set_row_data(i, value);
        }
    }

    void syncKeys()
    {
        for (int i = 0; i < ActionCount; ++i) {
            auto action = Action(i);
            Shortcut state{utf8(hotkeyName(action)), hotkeyRegistered(action), enabled[i]};
            if (keys->row_data(i) != state) keys->set_row_data(i, state);
        }
    }

    enum Dialog { None, Notice, Confirm, Capture, Retry } dialog = None;
    slint::Timer preview;
    Action action{};
    Field field{};
    bool remove = false;

    void show(const Feedback& feedback, Dialog next = Notice)
    {
        dialog = next;
        ui->set_dialog_title(utf8(feedback.title));
        ui->set_message(utf8(feedback.message));
        ui->set_recording(next == Capture);
        ui->set_confirm(next == Confirm);
        ui->set_cancel_first(next == Confirm && field == Profile);
        ui->invoke_present();
    }

    void edit(Field target, bool erase, bool confirmed = false)
    {
        if (dialog != None) return;
        field = target;
        remove = erase;
        auto result = field == Profile ? editProfile(remove, confirmed) : editCustom(field, remove, confirmed);
        if (result.result == Feedback::Changed) {
            refreshList(field);
            syncValues();
        }
        show(result, result.result == Feedback::Confirm ? Confirm : Notice);
    }

    void record()
    {
        if (!beginCapture()) {
            activateHotkeys();
            syncKeys();
            return show({L"无法开始快捷键录入。", L"错误"});
        }
        preview.start(slint::TimerMode::Repeated, std::chrono::milliseconds(40), [this] {
            auto name = captureUpdate();
            if (!name.empty()) ui->set_message(utf8(name));
        });
        show({L"请按下新的快捷键组合…", L"设置快捷键"}, Capture);
    }

    void answer(bool ok)
    {
        auto previous = dialog;
        ui->invoke_dismiss();
        ui->set_dialog_title({});
        dialog = None;
        if (previous == Confirm && ok) edit(field, remove, true);
        if (previous == Retry) record();
        if (previous == Capture) {
            preview.stop();
            endCapture();
            if (ok) {
                auto result = confirmKey(action);
                if (result.result != Feedback::Changed) return show(result, Retry);
                show(result);
            }
            activateHotkeys();
            syncKeys();
        }
    }

    void perform(int i, bool hotkey)
    {
        if (dialog != None) return;
        if (auto warning = execute(Action(i), hotkey)) show({warning});
        syncValues();
        syncKeys();
    }

    void bind()
    {
        for (int i = Atk; i <= Profile; ++i) {
            values->push_back({});
            selected->push_back(-1);
            lists->push_back({});
            refreshList(i);
        }
        for (int i = 0; i < ActionCount; ++i) keys->push_back({});
        syncValues();
        syncKeys();
        client.set_values(values);
        client.set_choices(lists);
        client.set_selected(selected);
        client.set_keys(keys);
        ui->set_about(utf8(aboutText));
        ui->set_usage(utf8(usageText));
        ui->set_artwork(utf8(artwork()));

        client.on_edit([this](int i, Text text, bool picked) {
            if (dialog != None) return values->row_data(i).value();
            auto value = wide(text);
            if (!picked && (value.size() > (i == Profile ? 255u : 10u) ||
                (i != Profile && value.find_first_not_of(L"0123456789") != std::wstring::npos)))
                return values->row_data(i).value();
            changeInput(Field(i), value, picked);
            syncValues();
            return text;
        });
        client.on_perform([this](int i) { perform(i, false); });
        client.on_shortcut([this](int i, bool reset) {
            if (dialog != None) return;
            action = Action(i);
            if (!reset) return record();
            if (!resetHotkey(action)) show({L"恢复默认快捷键失败，可能被其他程序占用。", L"错误"});
            syncKeys();
        });
        client.on_favorite([this](int i, bool erase) { edit(Field(i), erase); });
        ui->on_profile([this](bool erase) { edit(Profile, erase); });
        ui->on_answer([this](bool ok) { answer(ok); });
        ui->window().on_close_requested([this] {
            if (dialog == None) return slint::CloseRequestResponse::HideWindow;
            answer(false);
            return slint::CloseRequestResponse::KeepWindowShown;
        });
    }

    static LRESULT CALLBACK bridge(HWND h, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR data)
    {
        auto& view = *reinterpret_cast<View*>(data);
        // Slint KeyEvent has no virtual key, e.g. VK_NUMPAD1 and '1' both produce "1".
        if (view.dialog == Capture && wp != VK_RETURN && wp != VK_ESCAPE &&
            (msg == WM_KEYDOWN || msg == WM_SYSKEYDOWN || msg == WM_KEYUP || msg == WM_SYSKEYUP)) {
            captureKey(unsigned(wp), msg == WM_KEYUP || msg == WM_SYSKEYUP);
            return 0;
        }
        if (msg == WM_HOTKEY && wp >= firstHotkey && wp < firstHotkey + ActionCount) {
            view.perform(int(wp - firstHotkey), true);
            return 0;
        }
        if (msg == WM_ACTIVATE && LOWORD(wp) != WA_INACTIVE && view.dialog != Capture && view.dialog != Retry) {
            activateHotkeys();
            view.syncKeys();
        }
        if (msg == WM_NCDESTROY) RemoveWindowSubclass(h, bridge, id);
        return DefSubclassProc(h, msg, wp, lp);
    }
};
}

int runUi()
{
    slint::select_backend({.backend = "winit", .renderer = "software"});
    View view;
    bool ready = false;
    // Winit creates the HWND when its event loop starts.
    slint::invoke_from_event_loop([&] {
        mainWindow = view.ui->window().win32_hwnd();
        auto h = mainWindow;
        if (!h || !SetWindowSubclass(h, View::bridge, 1, reinterpret_cast<DWORD_PTR>(&view))) {
            MessageBox(h, L"无法接入全局快捷键。", L"小风灵", MB_ICONERROR);
            return slint::quit_event_loop();
        }
        if (!initialize()) {
            RemoveWindowSubclass(h, View::bridge, 1);
            MessageBox(h, L"无法找到或创建必要的文件！\n程序将退出。", L"错误", MB_ICONERROR);
            return slint::quit_event_loop();
        }
        // Winit 0.30 sets only ICON_SMALL for Window.icon. Keep the task-switcher icon.
        auto icon = LoadIcon(GetModuleHandle(nullptr), MAKEINTRESOURCE(IDI_ICON1));
        SendMessage(h, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(icon));
        view.bind();
        ready = true;
    });
    view.ui->run();
    endCapture();
    if (!ready) return 1;
    RemoveWindowSubclass(mainWindow, View::bridge, 1);
    shutdownClient();
    return 0;
}
