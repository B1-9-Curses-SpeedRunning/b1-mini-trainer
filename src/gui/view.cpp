#include "lwindowapplication.h"
#include "lwindow.h"
#include "lwindowcontext.h"
#include "lstackedview.h"
#include "lflexlayout.h"
#include "lbutton.h"
#include "lcheckbox.h"
#include "labstractdrawcontext.h"
#include "client.h"
#include <commctrl.h>
#include <shellapi.h>
#include <algorithm>
#include <vector>

namespace {
constexpr int widthDip = 844, heightDip = 478, rail = 152, top = 76;
constexpr unsigned ink = 0x24263d, muted = 0x636981, purple = 0x6854cb, tint = 0xe7e3fb;
constexpr unsigned side = 0xf5f4fa, edge = 0xe5e5ef, paper = 0xffffff, panel = 0xf8f8fc;
constexpr const char* pages[] = {"角色与战斗", "四灾属性", "配置管理", "使用说明"};
constexpr const char* fields[] = {"攻击力", "血上限", "寒", "火", "毒", "雷", "棍势", "血量"};
constexpr Action rows[] = {Speed, Attack, Infinite, Health, MaxHealth, Focus};
constexpr int rowField[] = {-1, Atk, -1, HP, MaxHP, Staff};
constexpr const char* actionNames[] = {"攻击力", "血上限", "四灾", "无限血", "棍势", "加速", "血量"};
constexpr int editY[] = {175, 331, 212, 264, 316, 368, 383, 279, 21};
constexpr int navBase = 2000, focusName = 2004, openLink = 2005;
using DC = LAbstractDrawContext;

int dpi = 96;
int px(int dip) { return MulDiv(dip, dpi, 96); }
LFont ui(int size, bool bold = false)
{
    return LFont(bold ? "Microsoft YaHei:style=Bold" : "Microsoft YaHei", px(size));
}

void roundBox(DC* d, int x, int y, int w, int h, int r, unsigned color)
{
    d->setBrushColor(LColor(color));
    d->fillRect(x+r, y, w-2*r, h);
    d->fillRect(x, y+r, w, h-2*r);
    for (int cx : {x+r, x+w-r-1})
        for (int cy : {y+r, y+h-r-1}) d->fillCircle(cx, cy, r);
}

void label(DC* d, const LString& text, int x, int y, int w, int size = 14,
           unsigned color = ink, bool bold = false)
{
    d->setPenColor(LColor(color));
    d->drawText(LRect(px(x), px(y), px(w), px(26)), text, ui(size,bold),
                Lark::AlignLeft | Lark::AlignCenterV);
}

void line(DC* d, int y)
{
    d->setBrushColor(LColor(edge));
    d->fillRect(px(26), px(y), px(640), 1);
}

HWND mainHwnd, boxes[Profile+1];
LStackedView* stack;
LComponent* menu;
HFONT inputFont;
bool ready, syncing;
LComponent* keyboardFocus;

struct Shell : LComponent {
    using LComponent::LComponent;
    int page = 0;
    void paint(DC* d) override
    {
        LComponent::paint(d);
        d->setBrushColor(LColor(side));
        d->fillRect(0, 0, px(rail), height());
        d->setBrushColor(LColor(edge));
        d->fillRect(px(rail)-1, 0, 1, height());
        d->fillRect(px(rail), px(top)-1, width()-px(rail), 1);
        roundBox(d, px(19), px(22), px(34), px(34), px(9), purple);
        label(d, "风", 26, 25, 27, 20, paper, true);
        label(d, "小风灵", 63, 25, 80, 19, ink, true);
        label(d, "黑神话：悟空", 23, 66, 120, 14, muted);
        label(d, "v0.4.0", 23, 429, 65, 13, muted);
        label(d, pages[page], rail+26, 24, 180, 23, ink, true);
        label(d, "当前配置", 432, 24, 70, 14, muted);
    }
};
Shell* shell;

struct Parameters : LComponent {
    using LComponent::LComponent;
    int page = 0;
    void paint(DC* d) override
    {
        LComponent::paint(d);
        if (page == 0) {
            label(d, "功能", 26, 6, 70, 13, muted);
            label(d, "快捷键", 108, 6, 140, 13, muted);
            label(d, "数值", 352, 6, 80, 13, muted);
            label(d, "常用值", 472, 6, 90, 13, muted);
            label(d, "操作", 620, 6, 54, 13, muted);
            for (int i = 0; i < 6; ++i) {
                int y = 50+i*52;
                line(d, y-13);
                label(d, actionNames[rows[i]], 26, y, 80, 16, ink, true);
                if (rowField[i] < 0) label(d, "—", 353, y, 60, 14, muted);
            }
            line(d, 349);
            label(d, "点击快捷键可重新设置。棍势热键会同时设置血量，执行按钮只设置棍势。", 26, 361, 640, 13, muted);
        } else if (page == 1) {
            roundBox(d, px(26), px(20), px(640), px(66), px(10), panel);
            label(d, "四灾共用", 42, 40, 90, 16, ink, true);
            label(d, "总开关", 534, 40, 64, 14, muted);
            label(d, "属性", 26, 99, 80, 13, muted);
            label(d, "数值", 352, 99, 80, 13, muted);
            label(d, "常用值", 472, 99, 90, 13, muted);
            for (int i = 0; i < 4; ++i) {
                line(d, 127+i*52);
                label(d, fields[Cold+i], 26, 140+i*52, 140, 16, ink, true);
            }
            line(d, 335);
            label(d, "寒、火、毒、雷共用一组快捷键。开启时同时应用四项数值，关闭时一起还原。", 26, 354, 644, 13, muted);
        } else if (page == 2) {
            label(d, "当前参数", 26, 20, 150, 17, ink, true);
            label(d, "在顶部输入名称后保存，或从列表中选择已有配置。", 26, 53, 620, 14, muted);
            for (int i = Atk; i <= Staff; ++i) {
                int x = 26 + 329*(i%2), y = 103+46*(i/2);
                if (!(i%2)) line(d, y-10);
                label(d, fields[i], x, y, 100, 15);
                wchar_t value[32]{};
                GetWindowText(boxes[i], value, 32);
                label(d, LString(std::wstring(*value ? value : L"—")), x+116, y, 182, 16, purple, true);
            }
            line(d, 277);
            label(d, "命名配置保存上面七项数值。血量、快捷键和常用值单独记忆。", 26, 295, 637, 14, muted);
            label(d, "“默认”不能覆盖或删除。删除其他配置后，将载入默认数值。", 26, 330, 637, 14, muted);
        } else {
            label(d, "安装与使用", 26, 20, 400, 17, ink, true);
            label(d, "将程序和随附资源放到 CSharpLoader 根目录，配合数值显示 MOD 使用。", 26, 55, 640);
            label(d, "使用快捷键前请切回游戏。程序不会检查前台窗口，按键可能发给其他应用。", 26, 85, 640);
            line(d, 131);
            label(d, "快捷键与数值", 26, 149, 400, 17, ink, true);
            label(d, "点击键名开始录入，按回车确认、Esc 取消。点击“默认”恢复该项快捷键。", 26, 185, 640);
            label(d, "数值可直接输入或从下拉列表中选取。“添加”和“删除”管理当前行常用值。", 26, 215, 640);
            label(d, "退出时保存设置并还原标记文件，棍势保留最后一次执行的值。", 26, 245, 640);
            line(d, 289);
            label(d, "数值显示 MOD", 26, 321, 150, 15, ink, true);
        }
    }
};

enum Style { Plain, Navigation, Primary, Key, Quiet, Danger };
struct Button : LButton {
    using LButton::LButton;
    Style style = Plain;
    bool selected = false, available = true;
    void paint(DC* d) override
    {
        LComponent::paint(d);
        bool hover = isHovered() || keyboardFocus == this;
        int w = width(), h = height(), r = px(7);
        unsigned color = ink;
        if (style == Navigation) {
            color = selected ? 0x5039b5 : ink;
            if (selected || hover) roundBox(d, 0, 0, w, h, r, selected ? tint : 0xeceaf5);
            if (selected) roundBox(d, px(7), (h-px(18))/2, px(4), px(18), px(2)-1, purple);
        } else if (style == Primary) {
            roundBox(d, 0, 0, w, h, r, isActivated() ? 0x4936aa : hover ? 0x5641bd : purple);
            color = paper;
        } else if (style == Quiet) {
            if (hover) roundBox(d, 0, 0, w, h, r, tint);
            color = hover ? purple : muted;
        } else {
            roundBox(d, 0, 0, w, h, r, hover ? purple : edge);
            roundBox(d, 1, 1, w-2, h-2, r-1, hover ? tint : style == Key ? panel : paper);
            if (style == Danger || !available) color = 0xae415a;
        }
        bool nav = style == Navigation;
        int size = nav ? 16 : style == Quiet ? 13 : 14;
        if (style == Key && text().length() > 15 && width() < px(200)) size = 12;
        d->setPenColor(LColor(color));
        d->drawText(LRect(0,0,w,h), text(), ui(size, selected || style == Primary));
    }
};
Button* navigation[4];
Button* keyButtons[ActionCount];

struct Switch : LCheckBox {
    using LCheckBox::LCheckBox;
    void paint(DC* d) override
    {
        LComponent::paint(d);
        bool on = checkState() == Checked;
        int x = (width()-px(44))/2, y = (height()-px(24))/2;
        bool hover = isHovered() || keyboardFocus == this;
        roundBox(d, x, y, px(44), px(24), px(12)-1, on ? (hover ? 0x523bbb : purple) : (hover ? 0xaaa4cb : 0xc7c6d7));
        d->setBrushColor(LColor(paper));
        d->fillCircle(x+px(on ? 32 : 12), y+px(12), px(8));
    }
};
Switch* switches[ActionCount];

struct Placement {
    LComponent* component;
    int x, y, w, h;
};
std::vector<Placement> placements;
struct TabStop {
    LComponent* component;
    int id;
    int field;
};
std::vector<TabStop> stops;
int tabIndex = -1;

void layoutComponents()
{
    for (const auto& p : placements) p.component->setGeometry(px(p.x),px(p.y),px(p.w),px(p.h));
    menu->setLayout(LFlexLayout(LFlexLayout::Vertical, LFlexLayout::OnAxisTop, LFlexLayout::OffAxisFill, px(6)));
}

void syncView()
{
    syncing = true;
    for (int i = 0; i < ActionCount; ++i) {
        auto action = static_cast<Action>(i);
        wchar_t name[256]{};
        auto button = keyButtons[i];
        bool registered = hotkeyName(action, name);
        if (button->available != registered) {
            button->available = registered;
            button->repaint();
        }
        button->setText(LString(std::wstring(name)));
        if (switches[i]) switches[i]->setCheckState(isOn(action) ? LCheckBox::Checked : LCheckBox::Unchecked);
    }
    syncing = false;
    if (shell->page == 2) stack->currentPage()->repaint();
}

void showEditors()
{
    for (int i = Atk; i <= Profile; ++i) {
        bool show = i == Profile || shell->page == (i >= Cold && i <= Thunder ? 1 : 0);
        if (show) {
            auto edit = GetWindow(boxes[i], GW_CHILD);
            if (edit && GetFocus() != edit) SendMessage(edit,EM_SETSEL,0,0);
            SetWindowPos(boxes[i], HWND_TOP, 0, 0, 0, 0, SWP_NOACTIVATE|SWP_NOMOVE|SWP_NOSIZE|SWP_SHOWWINDOW);
            RedrawWindow(boxes[i], nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
        } else ShowWindow(boxes[i], SW_HIDE);
    }
}

void focusEditor(int field)
{
    COMBOBOXINFO info{sizeof(info)};
    GetComboBoxInfo(boxes[field], &info);
    SetFocus(info.hwndItem);
    SendMessage(info.hwndItem, EM_SETSEL, 0, -1);
}

void invoke(int id)
{
    if (!ready || syncing) return;
    if (keyboardFocus) {
        auto old = keyboardFocus;
        keyboardFocus = nullptr;
        old->repaint();
    }
    SetFocus(mainHwnd);
    if (id >= navBase && id < navBase+4) stack->setCurrentIndex(id-navBase);
    else if (id == focusName) focusEditor(Profile);
    else if (id == openLink) {
        if (reinterpret_cast<INT_PTR>(ShellExecute(mainHwnd, L"open", L"https://b1.davidingplus.cn/", nullptr, nullptr, SW_SHOWNORMAL)) <= 32)
            MessageBox(mainHwnd, L"无法打开 https://b1.davidingplus.cn/", L"小风灵", MB_ICONERROR);
    } else SendMessage(mainHwnd, WM_COMMAND, id, 0);
}

Button* button(LComponent* parent, const char* name, int x, int y, int w, int h, int id, Style style = Plain)
{
    auto b = new Button(name,parent);
    b->style = style;
    b->setCursor(Lark::HandPointCursor);
    placements.push_back({b,x,y,w,h});
    stops.push_back({b,id,-1});
    b->clickSignal.connect([id]{ invoke(id); });
    return b;
}

void actionRow(LComponent* page, Action action, int y, int field)
{
    int x = action == Elements ? 152 : 108;
    keyButtons[action] = button(page, "", x,y,155,32,settings[action],Key);
    auto reset = button(page,"默认",x+160,y,46,32,resets[action],Quiet);
    if (action == Elements) {
        reset->setColor(LPalette::GeneralBase,LColor(panel));
        keyButtons[action]->setColor(LPalette::GeneralBase,LColor(panel));
    }
    if (field >= 0) {
        stops.push_back({nullptr,0,field});
        button(page,"添加",470,y,46,32,adds[field]);
        button(page,"删除",520,y,46,32,removes[field],Quiet);
    }
    if (action <= Infinite) {
        auto s = switches[action] = new Switch("",page);
        s->setCursor(Lark::HandPointCursor);
        if (action == Elements) s->setColor(LPalette::GeneralBase,LColor(panel));
        placements.push_back({s,action == Elements ? 590 : 600,y,66,32});
        stops.push_back({s,commands[action],-1});
        s->stateChangeSignal.connect([action](LCheckBox::CheckState){ invoke(commands[action]); });
    } else {
        button(page,"执行",600,y,66,32,commands[action],Primary);
    }
}

void buildPages(LWindow& window)
{
    shell = new Shell(window.rootComponent());
    shell->setColor(LPalette::GeneralBase,LColor(paper));
    placements.push_back({shell,0,0,widthDip,heightDip});
    menu = new LComponent(shell);
    menu->setColor(LPalette::GeneralBase,LColor(side));
    placements.push_back({menu,12,119,128,194});
    stack = new LStackedView(shell);
    placements.push_back({stack,rail,top,widthDip-rail,heightDip-top});
    for (int i = 0; i < 4; ++i) {
        auto page = new Parameters(stack);
        page->page = i;
        stack->addPage(page);
        navigation[i] = button(menu,pages[i],0,0,128,44,navBase+i,Navigation);
        navigation[i]->selected = i == 0;
    }
    stack->pageChangeSignal.connect([](int index){
        shell->page = index;
        for (int i = 0; i < 4; ++i) navigation[i]->selected = i == index;
        shell->repaint();
        showEditors();
    });
    auto about = button(shell,"关于",82,426,53,32,ID_HELP_ABOUT,Quiet);
    about->setColor(LPalette::GeneralBase,LColor(side));
    stops.push_back({nullptr,0,Profile});
    button(shell,"保存",686,21,62,34,IDC_BTN_SAVE_VALUES,Primary);
    button(shell,"删除",756,21,62,34,IDC_BTN_DELETE_VALUES,Danger);
    for (int i = 0; i < 6; ++i) actionRow(stack->page(0), rows[i],47+i*52,rowField[i]);
    auto group = stack->page(1);
    actionRow(group,Elements,37,-1);
    for (int i = Cold; i <= Thunder; ++i) {
        stops.push_back({nullptr,0,i});
        int y = 136+52*(i-Cold);
        button(group,"添加",470,y,46,32,adds[i]);
        button(group,"删除",520,y,46,32,removes[i],Quiet);
    }
    button(stack->page(2),"输入配置名称",532,20,134,35,focusName,Primary);
    button(stack->page(3),"https://b1.davidingplus.cn/",162,317,224,34,openLink,Key);
    button(stack->page(3),"完整说明",460,317,102,34,ID_HELP_USAGE,Primary);
    button(stack->page(3),"关于",570,317,96,34,ID_HELP_ABOUT);
    layoutComponents();
}

void moveFocus(HWND from)
{
    for (int i = 0; i < int(stops.size()); ++i)
        if (stops[i].field >= 0 && boxes[stops[i].field] == from) tabIndex = i;
    if (keyboardFocus) {
        auto old = keyboardFocus;
        keyboardFocus = nullptr;
        old->repaint();
    }
    int step = GetKeyState(VK_SHIFT) < 0 ? -1 : 1;
    int count = int(stops.size());
    if (tabIndex < 0 && step < 0) tabIndex = 0;
    for (int i = 0; i < count; ++i) {
        tabIndex = (tabIndex + step + count) % count;
        auto& next = stops[tabIndex];
        if (next.field >= 0) {
            if (!IsWindowVisible(boxes[next.field])) continue;
            focusEditor(next.field);
        } else {
            if (!next.component->isVisible(true)) continue;
            SetFocus(mainHwnd);
            keyboardFocus = next.component;
            keyboardFocus->repaint();
        }
        break;
    }
}

LRESULT CALLBACK editProc(HWND h, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR)
{
    if (msg == WM_KEYDOWN && wp == VK_TAB) {
        SendMessage(GetParent(h), CB_SHOWDROPDOWN, FALSE, 0);
        moveFocus(GetParent(h));
        return 0;
    }
    if (msg == WM_CHAR && wp == VK_TAB) return 0;
    if (msg == WM_KEYDOWN && wp == 'A' && GetKeyState(VK_CONTROL) < 0) {
        SendMessage(h, EM_SETSEL, 0, -1);
        return 0;
    }
    if (msg == WM_CHAR && wp == 1) return 0;
    if (msg == WM_SETFOCUS || msg == WM_KILLFOCUS) {
        if (keyboardFocus) {
            auto old = keyboardFocus;
            keyboardFocus = nullptr;
            old->repaint();
        }
        if (msg == WM_KILLFOCUS && !SendMessage(GetParent(h),CB_GETDROPPEDSTATE,0,0))
            PostMessage(h, EM_SETSEL, 0, 0);
        InvalidateRect(GetParent(h), nullptr, FALSE);
    }
    if (msg == WM_NCDESTROY) RemoveWindowSubclass(h, editProc, id);
    return DefSubclassProc(h,msg,wp,lp);
}

LRESULT CALLBACK comboProc(HWND h, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR)
{
    if (msg == WM_CTLCOLOREDIT || msg == WM_CTLCOLORLISTBOX) {
        SetTextColor(reinterpret_cast<HDC>(wp),RGB(36,38,61));
        SetBkColor(reinterpret_cast<HDC>(wp),RGB(255,255,255));
        return reinterpret_cast<LRESULT>(GetStockObject(WHITE_BRUSH));
    }
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(h,&ps);
        RECT r;
        GetClientRect(h,&r);
        COMBOBOXINFO info{sizeof(info)};
        GetComboBoxInfo(h,&info);
        bool focus = GetFocus() == info.hwndItem;
        auto pen = CreatePen(PS_SOLID, 1, focus ? RGB(104,84,203) : RGB(216,216,232));
        auto oldPen = SelectObject(dc,pen);
        auto oldBrush = SelectObject(dc,GetStockObject(WHITE_BRUSH));
        FillRect(dc,&r,static_cast<HBRUSH>(GetStockObject(WHITE_BRUSH)));
        RoundRect(dc,0,0,r.right,r.bottom,px(13),px(13));
        int x = (info.rcButton.left + info.rcButton.right)/2-1, y = r.bottom/2;
        auto arrow = CreatePen(PS_SOLID,px(2),RGB(99,105,129));
        SelectObject(dc,arrow);
        MoveToEx(dc,x-px(4),y-px(2),nullptr);
        LineTo(dc,x,y+px(2));
        LineTo(dc,x+px(4),y-px(2));
        SelectObject(dc,oldPen);
        SelectObject(dc,oldBrush);
        DeleteObject(pen);
        DeleteObject(arrow);
        EndPaint(h,&ps);
        return 0;
    }
    if (msg == WM_SETTEXT || msg == CB_SETCURSEL) {
        auto result = DefSubclassProc(h,msg,wp,lp);
        HWND edit = GetWindow(h,GW_CHILD);
        if (edit && GetFocus() != edit) SendMessage(edit,EM_SETSEL,0,0);
        return result;
    }
    if (msg == WM_NCDESTROY) RemoveWindowSubclass(h, comboProc, id);
    return DefSubclassProc(h,msg,wp,lp);
}

bool createEditors()
{
    for (int i = Atk; i <= Profile; ++i) {
        HWND h = boxes[i] = CreateWindowEx(0,L"COMBOBOX",nullptr,
            WS_CHILD | WS_TABSTOP | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | WS_VSCROLL | CBS_DROPDOWN | CBS_AUTOHSCROLL,
            0,0,100,180,mainHwnd,reinterpret_cast<HMENU>(INT_PTR(editors[i])),GetModuleHandle(nullptr),nullptr);
        COMBOBOXINFO info{sizeof(info)};
        if (!h || !GetComboBoxInfo(h,&info) ||
            !SetWindowSubclass(h,comboProc,1,0) || !SetWindowSubclass(info.hwndItem,editProc,1,0)) return false;
        if (i != Profile) {
            auto edit = info.hwndItem;
            SetWindowLongPtr(edit,GWL_STYLE,GetWindowLongPtr(edit,GWL_STYLE) | ES_NUMBER);
        }
        SendMessage(h,CB_LIMITTEXT,i == Profile ? 255 : 10,0);
    }
    return true;
}

void layoutEditors()
{
    auto old = inputFont;
    inputFont = CreateFont(-px(15),0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,
                           OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Microsoft YaHei UI");
    for (int i = Atk; i <= Profile; ++i) {
        HWND h = boxes[i];
        // 原生组合框改字体或宽度会按前缀补全（例如 12 变成 129）。
        COMBOBOXINFO info{sizeof(info)};
        GetComboBoxInfo(h,&info);
        wchar_t text[256]{};
        GetWindowText(h,text,256);
        DWORD selection = DWORD(SendMessage(info.hwndItem,EM_GETSEL,0,0));
        SendMessage(h,WM_SETFONT,reinterpret_cast<WPARAM>(inputFont),FALSE);
        const int height = px(i == Profile ? 34 : 32);
        RECT bounds;
        GetWindowRect(h,&bounds);
        int y = px(editY[i]) + (height - (bounds.bottom-bounds.top))/2;
        SetWindowPos(h,HWND_TOP,px(i == Profile ? 505 : rail+352),y,
                     px(i == Profile ? 172 : 108),px(222),SWP_NOACTIVATE);
        SendMessage(info.hwndItem,EM_SETMARGINS,EC_LEFTMARGIN,px(5));
        SendMessage(h,CB_SETDROPPEDWIDTH,px(i == Profile ? 252 : 128),0);
        wchar_t updated[256]{};
        GetWindowText(h,updated,256);
        if (wcscmp(text,updated)) SetWindowText(h,text);
        if (GetFocus() == info.hwndItem)
            SendMessage(info.hwndItem,EM_SETSEL,LOWORD(selection),HIWORD(selection));
        else
            SendMessage(info.hwndItem,EM_SETSEL,0,0);
    }
    if (old) DeleteObject(old);
}

void resizeWindow(int requestedDpi, RECT* suggested)
{
    MONITORINFO monitor{sizeof(monitor)};
    auto screen = suggested ? MonitorFromRect(suggested,MONITOR_DEFAULTTONEAREST)
                            : MonitorFromWindow(mainHwnd,MONITOR_DEFAULTTONEAREST);
    GetMonitorInfo(screen,&monitor);
    const auto& area = monitor.rcWork;
    int availableW = area.right-area.left, availableH = area.bottom-area.top;
    RECT frame{};
    AdjustWindowRectExForDpi(&frame, GetWindowLong(mainHwnd,GWL_STYLE),FALSE,
                             GetWindowLong(mainHwnd,GWL_EXSTYLE),GetDpiForWindow(mainHwnd));
    int borderW = frame.right-frame.left, borderH = frame.bottom-frame.top;
    dpi = std::min({requestedDpi, (availableW-borderW)*96/widthDip, (availableH-borderH)*96/heightDip});
    int w = px(widthDip)+borderW, h = px(heightDip)+borderH;
    int x = suggested ? suggested->left : area.left+(availableW-w)/2;
    int y = suggested ? suggested->top : area.top+(availableH-h)/2;
    shell->blockPainting();
    SetWindowPos(mainHwnd,nullptr,std::max<int>(area.left,std::min<int>(x,area.right-w)),
                 std::max<int>(area.top,std::min<int>(y,area.bottom-h)),w,h,SWP_NOZORDER | SWP_FRAMECHANGED | SWP_NOACTIVATE);
    layoutComponents();
    layoutEditors();
    shell->unblockPainting();
    showEditors();
    InvalidateRect(mainHwnd,nullptr,FALSE);
}

LRESULT CALLBACK bridge(HWND h, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR)
{
    if (msg == WM_NCDESTROY) RemoveWindowSubclass(h,bridge,id);
    if (ready) {
        switch (msg) {
        case WM_COMMAND:
            if (handleCommand(LOWORD(wp),HIWORD(wp))) {
                syncView();
                return 0;
            }
            break;
        case WM_HOTKEY:
            if (wp >= firstHotkey && wp < firstHotkey+ActionCount) {
                handleHotkey(static_cast<Action>(wp-firstHotkey));
                syncView();
                return 0;
            }
            break;
        case WM_ACTIVATE:
            if (LOWORD(wp) != WA_INACTIVE) {
                activateHotkeys();
                syncView();
            }
            break;
        case WM_DPICHANGED:
            resizeWindow(HIWORD(wp),reinterpret_cast<RECT*>(lp));
            return 0;
        case WM_SYSKEYDOWN:
        case WM_SYSKEYUP:
            // SDK 默认吞掉系统按键，交还 Windows 处理 Alt+F4 和系统菜单。
            return DefWindowProc(h,msg,wp,lp);
        case WM_KEYDOWN:
            if (wp == VK_TAB) {
                moveFocus(nullptr);
                return 0;
            }
            if (keyboardFocus && (wp == VK_SPACE || wp == VK_RETURN)) {
                invoke(stops[tabIndex].id);
                return 0;
            }
            break;
        case WM_PAINT: {
            auto result = DefSubclassProc(h,msg,wp,lp);
            // SDK 整窗 BitBlt 后，仅补绘可见输入框，避免在空闲时轮询。
            for (auto box : boxes)
                if (IsWindowVisible(box)) RedrawWindow(box,nullptr,nullptr,RDW_INVALIDATE | RDW_ALLCHILDREN);
            return result;
        }
        case WM_CLOSE:
        case WM_DESTROY:
            ready = false;
            shutdownClient();
            break;
        }
    }
    return DefSubclassProc(h,msg,wp,lp);
}

struct Window : LWindow {
    using LWindow::LWindow;
    using LWindow::create;
};
}

int runUi()
{
    LWindowApplication app;
    dpi = GetDpiForSystem();
    Window window(px(widthDip),px(heightDip));
    window.setTitle("小风灵v0.4.0");
    buildPages(window);
    window.create();
    mainHwnd = static_cast<HWND>(window.windowContext()->windowHandle());
    if (!mainHwnd || !SetWindowSubclass(mainHwnd,bridge,1,0) || !createEditors()) {
        MessageBox(mainHwnd,L"无法创建窗口或输入控件。",L"小风灵",MB_ICONERROR);
        return 1;
    }
    auto style = GetWindowLongPtr(mainHwnd,GWL_STYLE) & ~(WS_THICKFRAME | WS_MAXIMIZEBOX);
    SetWindowLongPtr(mainHwnd,GWL_STYLE,style);
    auto icon = LoadIcon(GetModuleHandle(nullptr),MAKEINTRESOURCE(IDI_ICON1));
    SendMessage(mainHwnd,WM_SETICON,ICON_BIG,reinterpret_cast<LPARAM>(icon));
    SendMessage(mainHwnd,WM_SETICON,ICON_SMALL,reinterpret_cast<LPARAM>(icon));
    resizeWindow(GetDpiForWindow(mainHwnd),nullptr);
    if (!initialize(mainHwnd)) {
        DeleteObject(inputFont);
        return 1;
    }
    syncView();
    ready = true;
    window.show();
    showEditors();
    int rc = app.exec();
    if (ready) {
        ready = false;
        shutdownClient();
    }
    if (inputFont) DeleteObject(inputFont);
    return rc;
}
