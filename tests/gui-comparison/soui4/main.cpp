#include <winsock2.h>
#include <souistd.h>
#include <core/SHostDialog.h>
#include <control/SouiCtrls.h>
#include <helper/SDpiHelper.hpp>
#include <SouiFactory.h>
#define SCOM_MASK (scom_mask_render_gdi | scom_mask_imgdecoder_wic)
#include <commgr2.h>

using namespace SOUI;

class Panel : public SHostWnd, public SDpiHandler<Panel> {
public:
    Panel() : SHostWnd(L"layout:panel") {}

    BEGIN_MSG_MAP_EX(Panel)
        CHAIN_MSG_MAP(SHostWnd)
        CHAIN_MSG_MAP(SDpiHandler<Panel>)
    END_MSG_MAP()

    EVENT_MAP_BEGIN()
        EVENT_NAME_COMMAND(L"close", OnClose)
        EVENT_NAME_COMMAND(L"add", OnAdd)
        EVENT_NAME_COMMAND(L"remove", OnRemove)
        EVENT_NAME_COMMAND(L"read", OnRead)
    EVENT_MAP_END2(SHostWnd)

    void OnClose() { DestroyWindow(); }
    void OnAdd() { change(true); }
    void OnRemove() { change(false); }

    void OnRead()
    {
        SStringT result(FindChildByName(L"active")->IsChecked() ? L"开启  ·  " : L"关闭  ·  ");
        result += FindChildByName(L"note")->GetWindowText();
        result += L"  ·  ";
        result += FindChildByName(L"value")->GetWindowText();
        FindChildByName(L"result")->SetWindowText(result);
    }

    void change(bool add)
    {
        auto combo = FindChildByName2<SComboBox>(L"value");
        auto result = FindChildByName(L"result");
        const auto value = combo->GetWindowText();
        if (value.IsEmpty())
            return result->SetWindowText(L"请先输入数值");
        int i = 0;
        SStringT item;
        while (combo->GetItemText(i, TRUE, &item) && item != value)
            ++i;
        if (add == (i < combo->GetCount()))
            return result->SetWindowText(add ? L"该值已存在" : L"未找到该值");
        if (add)
            combo->InsertItem(-1, value, -1, 0);
        else
            combo->DeleteString(i);
        combo->SetWindowText(value);
        result->SetWindowText(SStringT(add ? L"已添加  " : L"已删除  ") + value);
    }
};

static int run(HINSTANCE instance)
{
    SComMgr2 components(L"imgdecoder-wic");
    SAutoRefPtr<IRenderFactory> renderer;
    SAutoRefPtr<IImgDecoderFactory> decoder;
    if (!components.CreateRender_GDI((IObjRef **)&renderer) ||
        !components.CreateImgDecoder((IObjRef **)&decoder))
        return 1;
    renderer->SetImgDecoderFactory(decoder);
    SApplication app(renderer, instance);
    SouiFactory factory;
    SAutoRefPtr<IResProvider> resources;
    resources.Attach(factory.CreateResProvider(RES_PE));
    if (!resources || !resources->Init((WPARAM)instance, 0))
        return 2;
    if (app.LoadSystemNamedResource(resources) != 0)
        return 5;
    app.AddResProvider(resources);
    Panel panel;
    if (!panel.CreateEx(nullptr, WS_POPUP, 0, 0, 0, 480, 292))
        return 3;
    panel.GetNative()->SendMessage(WM_INITDIALOG);
    panel.CenterWindow();
    panel.ShowWindow(SW_SHOWNORMAL);
    // SOUI 4.7 closes appMain windows with Quit(1).
    const int code = app.Run(panel.m_hWnd);
    return code == 1 ? 0 : code;
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int)
{
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (FAILED(OleInitialize(nullptr)))
        return 4;
    const int code = run(instance);
    OleUninitialize();
    return code;
}
