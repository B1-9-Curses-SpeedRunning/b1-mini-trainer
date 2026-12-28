#include "trainer.h"
#include "hotkeys.h"
#include "help.h"
#include "view.h"
#include "resource.h"
#include "version.h"
#include "trainer-ui.h"
#include <commctrl.h>
#include <string_view>
#include <utility>
#include <vector>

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

slint::Image appIcon()
{
    constexpr int size = 48;
    slint::SharedPixelBuffer<slint::Rgba8Pixel> pixels(size, size);
    auto icon = static_cast<HICON>(LoadImage(GetModuleHandle(nullptr), MAKEINTRESOURCE(IDI_ICON1),
                                             IMAGE_ICON, size, size, 0));
    if (!icon) return {};
    ICONINFO info{};
    bool loaded = GetIconInfo(icon, &info);
    DestroyIcon(icon);
    if (!loaded) return {};

    // 按从上到下的行序读取 Windows BGRA 位图，再转换为 Slint RGBA。
    BITMAPINFO bitmap{};
    bitmap.bmiHeader = {sizeof(BITMAPINFOHEADER), size, -size, 1, 32, BI_RGB};
    HDC dc = GetDC(nullptr);
    int lines = dc && info.hbmColor
        ? GetDIBits(dc, info.hbmColor, 0, size, pixels.begin(), &bitmap, DIB_RGB_COLORS) : 0;
    if (dc) ReleaseDC(nullptr, dc);
    DeleteObject(info.hbmMask);
    if (info.hbmColor) DeleteObject(info.hbmColor);
    if (lines != size) return {};
    for (auto& pixel : pixels) std::swap(pixel.r, pixel.b);
    return slint::Image(pixels);
}

class SlintView {
    HWND window = nullptr;
    bool ready = false;
    slint::ComponentHandle<Trainer> ui = Trainer::create();
    HotkeyManager hotkeys;
    TrainerController trainer;
    const Client& client = ui->global<Client>();
    std::shared_ptr<slint::VectorModel<Text>> values = std::make_shared<slint::VectorModel<Text>>();
    std::shared_ptr<slint::VectorModel<Options>> lists = std::make_shared<slint::VectorModel<Options>>();
    std::shared_ptr<slint::VectorModel<int>> selected = std::make_shared<slint::VectorModel<int>>();
    std::shared_ptr<slint::VectorModel<Shortcut>> keys = std::make_shared<slint::VectorModel<Shortcut>>();

    void refreshList(int i)
    {
        auto list = std::make_shared<slint::VectorModel<Text>>();
        for (const auto& s : trainer.choices(Field(i))) list->push_back(utf8(s));
        lists->set_row_data(i, list);
    }

    void syncValues()
    {
        for (int i = Atk; i <= Profile; ++i) {
            auto value = utf8(trainer.text(Field(i)));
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
            Shortcut state{utf8(hotkeys.name(action)), hotkeys.registered(action), trainer.isEnabled(action)};
            if (keys->row_data(i) != state) keys->set_row_data(i, state);
        }
    }

    enum Dialog { None, Notice, Confirm, Capture, Retry } dialog = None;
    std::vector<Text> warnings;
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
        auto result = trainer.edit(field, remove, confirmed);
        if (result.result == Feedback::Changed) {
            refreshList(field);
            syncValues();
        }
        show(result, result.result == Feedback::Confirm ? Confirm : Notice);
    }

    void record(bool retry = false)
    {
        if (!hotkeys.beginCapture(retry)) {
            syncKeys();
            return show({L"无法开始快捷键录入。", L"错误"});
        }
        preview.start(slint::TimerMode::Repeated, std::chrono::milliseconds(40), [this] {
            auto name = hotkeys.captureUpdate();
            if (!name.empty()) ui->set_message(utf8(name));
        });
        show({L"请按下新的快捷键组合…", L"设置快捷键"}, Capture);
    }

    void answer(bool ok)
    {
        if (!warnings.empty()) {
            warnings.pop_back();
            ui->set_warning(warnings.empty() ? Text{} : warnings.back());
            return;
        }
        auto previous = dialog;
        ui->invoke_dismiss();
        ui->set_dialog_title({});
        dialog = None;
        if (previous == Confirm && ok) edit(field, remove, true);
        if (previous == Retry) record(true);
        if (previous == Capture) {
            preview.stop();
            hotkeys.endCapture();
            if (ok) {
                auto result = hotkeys.confirmKey(action);
                if (result.result != Feedback::Changed) return show(result, Retry);
                show(result);
            }
            hotkeys.registerAll();
            syncKeys();
        }
    }

    void perform(int i, bool hotkey)
    {
        if (dialog == Capture || dialog == Retry || (!hotkey && dialog != None)) return;
        if (auto warning = trainer.execute(Action(i), hotkey, [this] { FlashWindow(window, TRUE); })) {
            if (dialog == None) show({warning});
            else {
                // 原版允许多次弹出血量警告，逐层答复后才回到原确认框。
                warnings.push_back(utf8(warning));
                ui->set_warning(warnings.back());
            }
        }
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
            trainer.changeInput(Field(i), value, picked);
            syncValues();
            return text;
        });
        client.on_perform([this](int i) { perform(i, false); });
        client.on_shortcut([this](int i, bool reset) {
            if (dialog != None) return;
            action = Action(i);
            if (!reset) return record();
            if (!hotkeys.reset(action)) show({L"恢复默认快捷键失败，可能被其他程序占用。", L"错误"});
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
        auto& view = *reinterpret_cast<SlintView*>(data);
        // Slint KeyEvent has no virtual key, e.g. VK_NUMPAD1 and '1' both produce "1".
        if (view.dialog == Capture && wp != VK_RETURN && wp != VK_ESCAPE &&
            (msg == WM_KEYDOWN || msg == WM_SYSKEYDOWN || msg == WM_KEYUP || msg == WM_SYSKEYUP)) {
            view.hotkeys.captureKey(unsigned(wp), msg == WM_KEYUP || msg == WM_SYSKEYUP);
            return 0;
        }
#ifdef B1_RECORDER
#include "slint-test.h"
#endif
        constexpr auto firstHotkey = HotkeyManager::firstHotkey;
        if (view.ready && msg == WM_HOTKEY && wp >= firstHotkey && wp < firstHotkey + ActionCount) {
            view.perform(int(wp - firstHotkey), true);
            return 0;
        }
        if (view.ready && msg == WM_ACTIVATE && LOWORD(wp) != WA_INACTIVE && view.dialog != Capture && view.dialog != Retry) {
            view.hotkeys.registerAll();
            view.syncKeys();
        }
        if (msg == WM_NCDESTROY) {
            RemoveWindowSubclass(h, bridge, id);
            view.hotkeys.detach();
            view.window = nullptr;
        }
        return DefSubclassProc(h, msg, wp, lp);
    }

    void start()
    {
        auto h = ui->window().win32_hwnd();
        if (!h || !SetWindowSubclass(h, bridge, 1, reinterpret_cast<DWORD_PTR>(this))) {
            MessageBox(h, L"无法接入全局快捷键。", L"小风灵", MB_ICONERROR);
            return slint::quit_event_loop();
        }
        window = h;
        if (!trainer.initialize()) {
            MessageBox(h, L"无法找到或创建必要的文件！\n程序将退出。", L"错误", MB_ICONERROR);
            return slint::quit_event_loop();
        }
        hotkeys.attach(h);
        // Winit 0.30 只设置小图标，任务切换还需要大图标。
        auto icon = LoadIcon(GetModuleHandle(nullptr), MAKEINTRESOURCE(IDI_ICON1));
        SendMessage(h, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(icon));
        bind();
        ready = true;
    }

public:
    SlintView(const ConfigStore& config, const ModBackend& mod) : hotkeys(config), trainer(config, mod, hotkeys) {}

    ~SlintView()
    {
        if (window) RemoveWindowSubclass(window, bridge, 1);
    }

    int run()
    {
        ui->set_app_version(B1_VERSION);
        ui->set_app_icon(appIcon());
        // Winit 在事件循环启动后才创建 HWND。
        slint::invoke_from_event_loop([this] {
            try {
                start();
            } catch (...) {
                MessageBox(window, L"无法初始化小风灵界面。", L"小风灵", MB_ICONERROR);
                slint::quit_event_loop();
            }
        });
        ui->run();
        if (!ready) return 1;
        ready = false;
        trainer.shutdown();
        return 0;
    }
};
}

int runUi(const ConfigStore& config, const ModBackend& mod)
{
    slint::select_backend({.backend = "winit", .renderer = "software"});
    return SlintView(config, mod).run();
}
