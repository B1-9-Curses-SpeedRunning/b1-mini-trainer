#include "trainer.h"
#include "trainer-ui.h"
#include <commctrl.h>
#include <string_view>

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
            wchar_t name[256]{};
            bool registered = hotkeyName(Action(i), name);
            Shortcut state{utf8(name), registered, isOn(Action(i))};
            if (keys->row_data(i) != state) keys->set_row_data(i, state);
        }
    }

    void perform(int i, bool hotkey)
    {
        if (recording) return;
        execute(Action(i), hotkey);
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
            auto value = wide(text);
            if (!picked && (value.size() > (i == Profile ? 255u : 10u) ||
                (i != Profile && value.find_first_not_of(L"0123456789") != std::wstring::npos)))
                return values->row_data(i).value();
            changeInput(Field(i), value, picked);
            syncValues();
            return text;
        });
        client.on_perform([](int i) { PostMessage(mainWindow, runAction, i, 0); });
        client.on_shortcut([](int i, bool reset) { PostMessage(mainWindow, setKey, i, reset); });
        client.on_favorite([](int i, bool remove) { PostMessage(mainWindow, setFavorite, i, remove); });
        ui->on_profile([](bool remove) { PostMessage(mainWindow, setProfile, 0, remove); });
    }

    // Native modal loops must start outside Winit's event dispatch.
    enum { runAction = WM_APP + 10, setKey, setFavorite, setProfile };
    static LRESULT CALLBACK bridge(HWND h, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR data)
    {
        auto& view = *reinterpret_cast<View*>(data);
        if (msg >= runAction && msg <= setProfile) {
            if (recording || !IsWindowEnabled(h)) return 0;
            if (msg == runAction && wp < ActionCount) view.perform(int(wp), false);
            if (msg == setKey && wp < ActionCount) {
                editHotkey(Action(wp), lp != 0);
                view.syncKeys();
            }
            if (msg == setFavorite && wp < Profile && editCustom(Field(wp), lp != 0)) {
                view.refreshList(int(wp));
                view.syncValues();
            }
            if (msg == setProfile && editProfile(lp != 0)) {
                view.refreshList(Profile);
                view.syncValues();
            }
            return 0;
        }
        if (msg == WM_HOTKEY && wp >= firstHotkey && wp < firstHotkey + ActionCount) {
            view.perform(int(wp - firstHotkey), true);
            return 0;
        }
        if (msg == WM_ACTIVATE && LOWORD(wp) != WA_INACTIVE && !recording) {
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
    _putenv_s("SLINT_BACKEND", "winit-software");
    View view;
    bool ready = false;
    // Winit creates the HWND when its event loop starts.
    slint::invoke_from_event_loop([&] {
        HWND h = view.ui->window().win32_hwnd();
        if (!h || !SetWindowSubclass(h, View::bridge, 1, reinterpret_cast<DWORD_PTR>(&view))) {
            MessageBox(h, L"无法接入全局快捷键。", L"小风灵", MB_ICONERROR);
            return slint::quit_event_loop();
        }
        if (!initialize(h)) return slint::quit_event_loop();
        view.bind();
        auto icon = LoadIcon(GetModuleHandle(nullptr), MAKEINTRESOURCE(IDI_ICON1));
        SendMessage(h, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(icon));
        SendMessage(h, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(icon));
        ready = true;
    });
    view.ui->run();
    if (!ready) return 1;
    RemoveWindowSubclass(mainWindow, View::bridge, 1);
    shutdownClient();
    return 0;
}
