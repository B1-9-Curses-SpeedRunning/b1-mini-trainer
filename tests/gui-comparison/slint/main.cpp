#include <windows.h>
#include "panel.h"

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int)
{
#ifdef POC_FEMTOVG
    _putenv_s("SLINT_BACKEND", "winit-femtovg");
#else
    _putenv_s("SLINT_BACKEND", "winit-software");
#endif
    auto ui = Panel::create();
    using Text = slint::SharedString;
    auto items = std::make_shared<slint::VectorModel<Text>>(
        std::vector<Text>{"50", "100", "200"});
    ui->set_presets(items);
    ui->on_change([&](bool add) {
        const auto value = ui->get_value();
        if (value.empty())
            return ui->set_result("请先输入数值");
        size_t i = 0;
        while (i < items->row_count() && items->row_data(i) != value)
            ++i;
        if (add == (i < items->row_count()))
            return ui->set_result(add ? "该值已存在" : "未找到该值");
        if (add)
            items->push_back(value);
        else
            items->erase(i);
        ui->set_result(Text(add ? "已添加  " : "已删除  ") + value);
    });
    ui->on_read_state([&] {
        ui->set_result(Text(ui->get_active() ? "开启  ·  " : "关闭  ·  ")
                       + ui->get_note() + "  ·  " + ui->get_value());
    });
    ui->run();
    return 0;
}
