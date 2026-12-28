#include "trainer.h"

namespace {
const wchar_t* g_szAsciiArt[] = {
    L"OOOOOOOOOOOOOOOOOOOOOOOOOOOO@OO@@OOO@O/OOO@OOO/\\@O`[OOOOO@O@@OOOOOOOOOOOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOOOOO^O@@@O@OO@@O=\\OO/^\\ OOO\\O@OO@OOOOOOOOOOOOOOOOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOOOOOO\\,\\OOOOO@@@OOO^=.,/OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO\\O@O/OOOOO/OOoOOOOOoOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOOOOOoOOOO@OOO`\\OOO^\\O*=.=OO\\.\\OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO@OOO`=oO.,^*. =OOO`=OOOOO/O=OOOOOOOOOOOOOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOOOOoOOOOOOOOO\\=`...=O*. =o[O/^=OOOO/^*=OOOOOOOOOOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOOoOOOoOOOOO^OO^ . .*o^. ,...,`.\\OOO^...oOO/=\\OOOO,OOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOoOOOOooO\\\\oOOOOO^[`,o   .,O^ .` .,,. \\Oo^...=,.=^=OO`=OOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOoOooooooO^./OO\\O^*`OO^. .., ...  ,\\o.. . ,.....*..^.`=OOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOO=OOoooooOOOO^^.[OOO`*/O^.  ...  ...  .Oo    ............/OOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOO`OOoooOOOOOOOOo^.*/^``O/.        ,... ., .    .*.........OOoOOOOOOOOOOO",
    L"OOOOOOOOOOOOOooOOOooOOOOOOOOOo..,.`=O..       ...*.   =   . .*....... .=/oOOOOOOOOOOO",
    L"OOOOOOOOOOOOOooOOOOOOOOOOO\\oOo`...*O....        ...^  .   . ...=.... ...=OOO[OOOOOOOO",
    L"OOOOOOOOOOOoOooo^OOOOOOOOO,ooo*...`o.... .      *.    ..  .....=.... ...,O/.*OOOOOOOO",
    L"OOOOOOOOOOOOooooOOOOOOOOOO*ooo^=...` ..   .`    =.    =.   ..  .*..... .,`..OOOOOOOOO",
    L"OOOOOOOOOOOO=OOOOOOOOOOOOO``oo*,...   .   .*          . .  ,.  ,*..........=OOOOOOOOO",
    L"OOOOOOOOOOoOooOOOOOOOOOOOo^.Oo**... ...     =         `    ..  ...........,OOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOoOOO,[\\^.... ...      ..        ..   ` .. .........,OOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOoOOOO\\/=..., .*.       o.        .  .`... .........OOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOoOOOOoo/` ..  ^.       ..        . ....*. ....... =O/\\oOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOo\\.....  ,.            .      ...^.......... . ]=oOOOOOO",
    L"OOOOOOOOOOOoo/OOOOOOOOOOOOooOOO*..... ..    .               ..... ...... ..,,OO\\OOOOO",
    L"OOOOOOOOO/OOoO`\\\\],[OOOOOOO/\\\\/*.   ....    ..              ...,......... ...,OOOOOOO",
    L"OOOOOOOOOOOOOOo`..,o..],\\o\\`*.*.                             ...............=OOOOOOOO",
    L"OOOOOOOOOOOOOOO\\o^`*,,.`.,`......                               ,.........,oOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOO\\.,`..`.                                      ...,*/[=OoOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOOO/O`..... .                                .. .......=OOOOOOOOOO",
    L"OOOOOOOOOOO/[OOOOO/OOOOOOOOO]]....                     ... ..\\..       ../OOOOOOOOOOO",
    L"OOOOOOOOOOOOO*`...\\OOO@@@@@OOOOOOOOOo`  ..      ,/OOO`    .[..`.... .....OOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOO\\\\Ooo\\OOOOOOOOOooO@@@@@OO`  .\\\\OOOOO\\]]]/`.             /OOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOO[`..../^[\\OO[`[`oOOOOOO^.   ..*.=OOO/*.            .. ,,OOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOO`...*\\^....      .oOo,^.      ...                .,^=OOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOO/`.,*..        ..**,`.                           \\oOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOO`,*`...        ....,`*                           .=OOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOO`.  .`.    ...*oO=^.                          .]OOOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOOO`,..``]*.. ....OO**                   .        =OOOOOOOOOOOOOOOO",
    L"OOOOOOOOOOOOOOOOOOOo]]/\\.  ... .....O@@O\\   ...               ...  .]OOOOOOOOOOOOOOOO",
    L"OO^     [OOOOOOOOOOO^./\\/    ........,OO@^..                    .*. ,OOOOOOOOO/[OOOOO",
    L"O^   = OO`\\OOOOOOOOOo]/`  ,...,.........,[.               ...      .,OOOOOOO/    ,/OO",
    L"O\\O//\\/OOOo/OOOOOOOO`....*[..`.,*..**...                     .. ..`.\\OOOOOO`,o    OO@",
    L"OOOOooOOOOOOOOOOOOOOO^.....=`.O/,O\\O`,*.  .        .. ..      ..  ,OOOOOOO ,,     =OO",
    L"OOOOOOOOO\\ \\@OOOOOOOOOo`../...,,,OO@@OO]]]O]]]/[[[``\\. ,`.  .*.  .OOOOOO/       . =OO",
    L"O@@OOOOOO@@@O@@OOO\\\\,OO`o=..=^`,OOOOOOOOO]]]]]]... .. ../^.  ,=`  ,OOOO^ . /O\\  , =OO",
    L"O@@oOOOO@@@/ ,``[[`.` =OO`.*/Oo``.,oOo[,```**.. ....,`,*..  .,.OOO[\\,..`  O@@@^   =OO",
    L"@O@OOOO@@O/\\O]/O`]OO\\OOO\\OOoOO//../``^..      .  ....*.. .. ,]*OOO\\OOo^.= /OOO@   =OO",
    L"@O@OOOO@@@O\\OO]]./@@@@@OOOOOOo/O`/**`*..       . . . .,^\\ ..=OOOOO\\OOo`.o^=OOOO   OO@",
    L"@OOOOOO@@@@@O@O/OO@@@@@@OOOOO^O/O\\*`\\/ .     ,.. ..   =OO^../OoOO\\OOO\\.]o/OOOOO  =OO@",
    L"@OOOOOO@@@@@@@@O]O@@@@@@@OOOOOOOOO``/O^ ...   .. . .` ,\\O`..=[OOOO/O^..=O\\OOOOO  OOO@",
    L"@@OOOOO@@@@@@@@@@O@@@@@@@@O@O@@OOOoooO^.,.. .......=O]`.\\.  `,OOOo\\O/.=o\\OOOOOO =o\\@@",
    L"@@O=OOO@@@@@@@@@@@@@@@@@@@@OO@@@@OOOOOOoo\\..`=/*\\^=`,OOOO. .,\\[\\oOOO[\\`OOOOOOO/,O/=@@",
    L"@@@^=OO@@@@@@@@@@@@@@@@@@@@@@O@@@@@@OOOOOO*=O\\\\\\OO^  .[\\^/.\\oOOOOOO]o\\o@OOOOOO^/O^@@@",
    L"@@@^,OOOOO@@@@@@@@@O@O@@@@@@@@@O@@@@@@@OOoOOOOOOO*.    .,`,OoOOO/^`./^OOOOOOOOOOO^=O@",
    L"@@@@ \\OOOO@@OO@@@@@@@OOO@@@@@@@@@O@@@@@@@@@OOOO^.     `./ooOOOo^.///O@/\\OOOOOOOO^@OOO",
    L"@@@@^.OOOOOOOOO@@@@@@OO@OO@@@@@@@@O@@@@@@@OOOOO.    .,ooOooo/.,/^OO@/oO/OO/OOOO^=O@OO",
    L"O@@@@ \\OO@OO\\OO@@@@@@@@@@O@@@@O@@@@@@@@@OOO/oOo.  /,/.=oo`.]o/=OOO/\\\\.//[/\\OOOO OOOOO",
    L"o@@@O^ OOOOO//\\O@@OOOOO@@@@@@@@OOOO@@OOOO/^=`.`*\\`OO//`,/O\\OOO@O^=O`\\O/`]/O\\=OO=O@OOO"
};

const wchar_t* usageText =
    L"1、请把我放到CSharpLoader根目录中使用，否则风灵功能无效\r\n\r\n"
    L"2、功能支持自定义快捷键、保存读取自定义常用数值（包括全部与单项）、自动记忆上次关闭程序时使用的数值等。\r\n\r\n"
    L"3、注意：因为是数显MOD的外挂小程序，如果设为一样的快捷键会造成冲突（0.3版本已完善冲突检查，如果还能设说明是个Bug体质的人）\r\n\r\n"
    L"4、由于本程序是外挂形式，所以数值MOD有的功能它可能有，MOD没有的功能它一定不会有。\r\n\r\n"
    L"5、本程序的风灵功能只在游戏前台运行时有效，不要问为什么，问就是外挂Mod的小程序。\r\n\r\n"
    L"6、待补充（其实就是懒囧）……\r\n\r\n"
    L"7、……";

const wchar_t* aboutText =
    L"本程序为基于黑神话悟空九禁速通委员会主席 宋迪 开发的数值显示MOD的外挂小程序\r\n"
    L"用于平替风灵月影的小风灵\r\n\r\n"
    L"黑神话悟空九禁速通佬 尖奕 制作\r\n"
    L"版本：V0.4.0\r\n"
    L"\r\n"
    L"版本更新日志：\r\n"
    L"1、增加设置血量的功能，比如试演时可设置100/360这样的“真”鸭血效果，而不是“虚”的360/2000。\r\n"
    L"注：设置棍势功能已绑定设置血量功能，减少试演时需要按两次快捷键的麻烦。\r\n"
    L"2、增加程序重复运行检查，不再出现忘记小风灵已运行再多运行一个无法操作的问题。";


INT_PTR CALLBACK helpDialog(HWND dlg, UINT msg, WPARAM wp, LPARAM lp)
{
    static HFONT artFont;
    if (msg == WM_CTLCOLORDLG || msg == WM_CTLCOLORSTATIC) {
        SetTextColor(reinterpret_cast<HDC>(wp), RGB(36,38,61));
        SetBkColor(reinterpret_cast<HDC>(wp), RGB(255,255,255));
        return reinterpret_cast<INT_PTR>(GetStockObject(WHITE_BRUSH));
    }
    if (msg == WM_INITDIALOG) {
        if (lp) {
            HWND art = GetDlgItem(dlg, IDC_ASCII_ART_DISPLAY);
            RECT rect;
            GetClientRect(art, &rect);
            HDC dc = GetDC(art);
            for (int size = int(rect.bottom / std::size(g_szAsciiArt)); size > 0; --size) {
                artFont = CreateFont(size, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                    OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, NONANTIALIASED_QUALITY, FIXED_PITCH, L"Courier New");
                auto old = SelectObject(dc, artFont);
                TEXTMETRIC metrics{};
                GetTextMetrics(dc, &metrics);
                SelectObject(dc, old);
                if (86 * metrics.tmAveCharWidth <= rect.right && 57 * metrics.tmHeight <= rect.bottom) break;
                DeleteObject(artFont);
                artFont = nullptr;
            }
            ReleaseDC(art, dc);
            SendMessage(art, WM_SETFONT, reinterpret_cast<WPARAM>(artFont), TRUE);
            std::wstring lines;
            for (auto line : g_szAsciiArt) lines.append(line).append(L"\r\n");
            SetWindowText(art, lines.c_str());
        }
        HWND body = GetDlgItem(dlg, lp ? IDC_ABOUT_EDIT : IDC_USAGE_EDIT);
        SetWindowText(body, lp ? aboutText : usageText);
        SetFocus(body);
        SendMessage(body, EM_SETSEL, 0, 0);
        return FALSE;
    }
    if (msg == WM_CLOSE || (msg == WM_COMMAND && (LOWORD(wp) == IDOK || LOWORD(wp) == IDCANCEL))) {
        EndDialog(dlg, 0);
        return TRUE;
    }
    if (msg == WM_DESTROY && artFont) {
        DeleteObject(artFont);
        artFont = nullptr;
    }
    return FALSE;
}
}

void showHelp(bool about)
{
    DialogBoxParam(GetModuleHandle(nullptr), MAKEINTRESOURCE(about ? IDD_ABOUT_DIALOG : IDD_USAGE_DIALOG),
                   mainWindow, helpDialog, about);
}
