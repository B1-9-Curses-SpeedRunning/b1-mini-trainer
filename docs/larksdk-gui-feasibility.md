# 小风灵 GUI 重构可行性调研

2026-12-27 · Windows x64 Release · 历史调研

> 下面的建议和计划保留调研时的判断。后续先完成了 [LarkSDK 版](client-release.md)，再迁移至 [Slint](slint-client-release.md)。当前构建与测试见 [README](../README.md)。

## 结论

**建议下一阶段优先采用 LarkSDK GUI，保留 xmake、C++20 业务代码和 Win32 系统交互。** 先用 C++14 单独编译接触 SDK 头文件的界面代码，随应用静态链接三个 Lark 模块。这个组合已经在隔离目录编译、启动、显示中文并退出。应用仍然需要可随目录复制的资源文件和 MSVC 运行库。

判断分三层。

- **外观可行。** 四页侧栏、顶部配置区、紧凑的参数行、圆角输入框、选择器、紫色开关均有实机截图。SDK 现有组件负责布局、编辑、选择、状态和事件。应用需要少量自绘。整套效果无法仅靠替换调色板获得。
- **无须修改 SDK 核心即可完成本次验证。** 客户区通过公开接口实现。图中的自定义标题栏还用了 Win32 窗口样式，快捷键消息也需要 Win32 接口。可编辑组合框的完整行为、混合 DPI、无边框窗口交互仍需验证。
- **业务等价尚未验收。** 四幅参考图只确定视觉方向。图中未出现的默认键恢复、常用值增删、配置删除、帮助和关于等功能均保留。图中的值、文案、页面划分和控件位置不构成新业务规则。

| 本轮主要证据 | 结果 |
|---|---|
| 原版示例 | 三个示例均通过静态、动态编译，动态版逐一打开并截图，退出码均为 0 |
| 推荐组合 | 静态 UI 验证包 1.506 MiB，窗口可响应中位数 34.9 ms，画面关键位置可读中位数 97.4 ms，工作集 26.79 MiB |
| 主要集成障碍 | 按现有 C++20 + `/sdl` 直接包含 SDK 公开头会编译失败。独立 C++14 界面对象已绕开该问题，未改项目源码或关闭 `/sdl` |
| 主要回归风险 | 旧程序直接从 HWND 取值，热键与点击路径有差异，命名配置与全局状态分开保存，关闭时另有文件恢复步骤 |
| 原生备选 | 若现有可编辑组合框、输入法与键盘行为无法低成本保留，或必须仅依赖系统图形组件，优先考虑保留 Win32 原生输入控件并用 Direct2D / DirectWrite 绘制外观 |

### 证据范围

| 标识 | 源码基线 |
|---|---|
| 应用 | `D:\Workspace\b1-mini-trainer` · `9f0c484aceec7762967b6fd0552766c267be0447`。下文引用该提交的 `src/main.cpp`、资源脚本（现名 `src/xiaofengling.rc`）和 `xmake.lua`，例如用 `git show 9f0c484:src/main.cpp` 查看原版源码。`reference/` 未参与构建 |
| SDK | `D:\Workspace\lark5\larksdk-github` · `b1907aaa885b631974b5f6467e0f2b0a6f69e1f2`。下文 `GUI/`、`Core/`、`Util/` 分别指该仓库的 `src/lark-gui/`、`src/lark-core/`、`src/lark-util/`。`snippet/`、`test/` 和 CMake 文件相对于 SDK 根目录 |
| 验证范围 | 两个项目各取副本。只在临时目录构建，使用本机已有依赖，未运行原修改器或游戏，未读写真实 INI 和 MOD 文件。对照原目录核验了 590 个 SDK 文件和 5 个应用文件的哈希。应用仓库仅新增本报告及证据，SDK 仓库无改动 |

## 1. 四页实际运行效果

下图是临时程序的 **948 × 806 客户区**，按窗口句柄抓取，未使用参考图作为底图。字号与间距采用 96 DPI 固定尺寸。示例数据和“待连接”仅用于观察排版。画面中的“执行”只改变演示文字，“保存”只把输入的名称回填到顶部。没有配置落盘、真实连接检测或游戏操作。

![实机验证，角色与战斗页面](assets/larksdk-gui-page0.png)

| 四灾属性 | 配置管理 | 使用说明 |
|---|---|---|
| ![四灾属性](assets/larksdk-gui-page1.png) | ![配置管理](assets/larksdk-gui-page2.png) | ![使用说明](assets/larksdk-gui-page3.png) |

**交互检验。** 在全 C++20 兼容宏版本的静态包和动态包中，向样例进程自己的控件定向投递鼠标消息，依次切换四页，两份程序对应四页的 PNG 哈希逐页一致。选择 SDK 弹层第二项后文本变为 `129`，输入 `7` 后显示 `1297`。点击四灾共用开关后，四个文本框均只读，四个下拉按钮均禁用。向名称框发送 Unicode `WM_CHAR` 后回显“默认配置甲”。两次均通过自绘关闭按钮退出。详见[事件实录](evidence/larksdk-gui/events.txt)。

<details>
<summary>查看下拉选择、编辑、联动和中文回显</summary>

| 原生 SDK 弹层 | 输入 1297 并开启开关 |
| --- | --- |
| ![原生 SDK 弹层](assets/larksdk-gui-popup.png) | ![输入 1297 并开启开关](assets/larksdk-gui-after.png) |

| 四灾共用开关 | 中文配置名回显 |
| --- | --- |
| ![四灾共用开关](assets/larksdk-gui-group.png) | ![中文配置名回显](assets/larksdk-gui-name.png) |

</details>

样例的“设置”“共用”“关于”和连接状态仅作排版展示，未实现真实热键录入、删除、帮助入口或连接逻辑。界面切换和输入验证见临时 `poc/probe.cpp:117–196`，四个样式组件见 `55–103`。本次验证了已提交的中文字符与系统字体显示。拼音输入法候选窗、组字、剪贴板、文本选区、Tab 顺序、读屏和键盘操作仍未验收。组合框中的示例数字不替代应用内置选项。

## 2. GUI 能力清单与目标映射

“已验证”表示本轮执行过对应路径。“源码确认”表示找到接口及实现，未覆盖全流程。“需扩展”指应用层仍需工作。成本按需要补的交互划分，低为已有组件组合，中为局部绘制和状态同步，高为跨原生窗口或输入行为的适配。

| 目标 | SDK 机制与源码位置 | 结论、工作与成本 |
|---|---|---|
| 单窗口与事件循环 | `GUI/lwindowapplication.cpp:28–67`，`GUI/window/lwindow.h:18–23`，`Core/event/cross-platform/win32/lwin32eventdispatcher.cpp:47–81` | 已验证。`LWindow` 是 `LTopWindow` 别名，`LWindowApplication::exec()` 进入现有消息循环，使用 `GetMessage / TranslateMessage / DispatchMessage`。只创建一个应用实例。低 |
| 左侧导航、右侧页面 | `GUI/component/lcomponent.cpp:383–405,803–846`，`lflexlayout.h:29–86`，`lstackedview.cpp:17–97` | 已验证。纵向 Flex 放导航按钮，`clickSignal` 调用 `setCurrentIndex`，`pageChangeSignal` 更新标题与选中态。旧页隐藏，新页显示，切页无须重建表单。低 |
| 参数行、分隔线、长列表 | `GUI/component/lcomponent.cpp:307–315`，`lcomponent.h:625–630`，`lscrollable.cpp:40–105`，`llistview.cpp:21–69` | 已验证定宽列和行内控件。组件最小高宽均为 10，1 像素线在父组件内绘制。需要滚动时可用 `LScrollable`，常用值管理可用支持增删和清空的 `LListView`。滚动与焦点联动待验。低至中 |
| 导航、设置、执行、保存 | `GUI/component/lbutton.cpp:106–148,150–203`，`lbutton.h:102–145` | 已验证派生 `LButton`，保留按下、悬停、释放与点击信号，覆盖 `paint` 画圆角和选中态。原按钮在释放且悬停时发出点击。中 |
| 数字与配置名输入 | `GUI/component/ltextfield.h:50–96,144–174`，`ltextfield.cpp:41–166,181–251` | 已验证 `LTextField` 定位、输入和回填。提供基本编辑、只读、光标、回车和变更信号。外层绘制圆角，内层保留 SDK 光标与输入。数字限制、长度、焦点外观和完整编辑体验需另验。中至高 |
| 常用值和顶部配置下拉 | `GUI/component/ldropdown.h:32–82,118–138`，`ldropdown.cpp:20–34,57–137`，`GUI/window/ldropdownpopup.cpp:37–54,96–110,196–239` | 已验证列表选择和文本回填。`LDropdown` 公开增插和选择信号，未公开编辑、清空、移除或直接设置当前项。弹层及选中指针私有，弹层自行创建调色板。动态列表与完整统一主题需扩展。中至高 |
| 复选框与滑动开关 | `GUI/component/lcheckbox.cpp:38–75`，`lcheckbox.h:53–126` | 已验证。复用 `LCheckBox` 二态、三态及变更通知，派生类画轨道和圆点。无现成同款开关，PoC 无动画。赋值也可能发信号，恢复状态时需避免触发业务。中 |
| 配置确认、帮助与关于 | `GUI/window/ldialog.h:83–110`，`lmessagebox.h:30–78`，`GUI/component/llabel.cpp:49–65,140–198` | 已验证标题、短文本和独立页面。确认框及模态机制有实现，可先沿用现有 Win32 确认框。长说明需处理换行、滚动和可复制网址。低至中 |
| 字体及中文 | `GUI/graphics/lfont.h:36–60`，`lfontdatabase.cpp:28–75`，`lfontglyphlist.cpp:20–47`，`GUI/cross-platform/win32/lwin32global.cpp:637–649` | Fontconfig 选择字体，FreeType 按字形渲染灰度位图。默认匹配 `:lang=zh-cn`，样例指定 Microsoft YaHei。常用中文已验证。未见该绘制路径自动逐字回退的保证。中 |
| 主题和绘制质量 | `GUI/component/lpalette.h:33–86`，`lcomponent.cpp:37–52,797–801`，`lcomponent.h:531–550,754`，`GUI/graphics/labstractdrawcontext.h:196–264,354–388` | 已验证逐组件颜色、字体、矩形、圆和文字。子组件创建时复制父调色板。默认控件存在硬编码颜色与矩形边框，统一主题需组件级绘制。中 |
| 窗口标题栏与 DPI | `GUI/window/labstractwindow.h:111–121,198`，`GUI/cross-platform/win32/lwin32windowcontext.cpp:312–357`，`lwin32global.cpp:345–389` | 默认 `WS_OVERLAPPEDWINDOW`。样例取得 HWND 后调整样式并绘制客户区标题栏。还需验证拖动、边缘缩放、双击最大化、系统菜单、贴靠、跨屏及任务栏。高 |

### 2.1 复用的边界

1. **可编辑下拉框是最大差距。** 原资源用 `CBS_DROPDOWN`，用户可直接输入，也可保存和删除常用值。样例用文本框加独立下拉箭头，处理 `selectSignal` 的 `LActionItem*` 载荷。`ldropdown.cpp:28–31` 先发信号再改内部选中指针。生产路径要保留编辑中的文字和选中身份。先验证应用自己持有的 `LDropdownPopup::clear/insertItem` 或 `LListView::removeItem/clearItems`，避免访问私有字段。字体输入、复制粘贴或选择行为不达标时，可局部保留 [Win32 可编辑组合框](https://learn.microsoft.com/en-us/windows/win32/Controls/about-combo-boxes)。
2. **可以自绘，调色板有局限。** `LPalette::global()` 在 `lpalette.h` 有声明，本次共享库链接实报 `LNK2019`。使用 `setColor` 和父容器配色即可。默认 `LBasicDrawEngine::fillCircle` 使用扫描线算法（`GUI/graphics/lbasicdrawengine.cpp:130–161`）。样例用矩形与圆组合，细小边缘可见阶梯。顶部选择器和输入外壳可统一，展开的弹层仍是 SDK 默认样式。未启用 Cairo。
3. **局部重绘需要验证。** 同宽标题切换出现过文字重叠。`LLabel` 默认不填背景（`llabel.h:131–137,179`）。改用固定宽度、左对齐、`setDrawBackground()` 后连续切页正确，见[四页实测中的配置管理页](#1-四页实际运行效果)。SDK 无须改动。
4. **高 DPI 不能由截图推断。** 在此版本 Win32 后端未找到 `WM_DPICHANGED` 处理链。字号、行高、图标和交互区域均有像素尺寸。`LInteractArea` 还会创建 Win32 子窗口（`GUI/window/linteractarea.h:23–30`，`lwin32windowcontext.cpp:427–456`）。需在应用层按 DPI 统一换算字体、尺寸、弹层和命中区域，按 [Microsoft 的 WM_DPICHANGED 说明](https://learn.microsoft.com/en-us/windows/win32/hidpi/wm-dpichanged)验证建议窗口矩形。当前只有 96 DPI 证据。

<details>
<summary>查看修正前的标题重叠</summary>

![修正前的标题重叠](assets/larksdk-gui-heading-before.png)

</details>

## 3. 集成方式与最小依赖

### 3.1 保持 xmake 独立构建

原版 `xmake.lua` 第 5–15 行使用 `win.sdk.application`、C++20、UTF-8、异常、Unicode、`/sdl` 和 `MDd / MD`。SDK 顶层 `CMakeLists.txt:7–20,69–79,98–112` 声明 C++11、动态 CRT 和静态/共享选项，`conanfile.py:50–74` 为 MSVC 选择 C++14。本次生成的工程实际为 `stdcpp14 / MultiThreadedDLL / MaxSpeed`。详细编译参数、失败信息见[构建记录](evidence/larksdk-gui/build.txt)。

**推荐的最小改动**是 SDK 单独发布预编译开发包，应用通过 xmake 消费。界面代码编译为 `object` 目标，主目标保持 C++20。跨目标只传简单值或由调用方持有的文本缓冲，避免公开 SDK 头文件、容器或跨模块转移分配器所有权。验证程序只跨越一个 `int runUi()` 函数，尚未覆盖真实业务类型。下面是经验证的静态接入要点，路径相对于隔离样例，保留原工程其余选项。

```lua
local sdk = "../static/build/install"
target("gui-obj")
    set_kind("object")
    set_languages("c++14")
    add_includedirs(sdk .. "/include", sdk .. "/include/lark-util",
                    sdk .. "/include/lark-core", sdk .. "/include/lark-gui")
    add_files("view.cpp")

target("split-static")
    add_rules("win.sdk.application")
    set_languages("c++20")
    add_files("entry.cpp")
    add_deps("gui-obj")
    add_linkdirs(sdk .. "/lib", "../static/build/lib/Release")
    add_links("larkgui", "larkcore", "larkutil", "fontconfig", "freetype",
              "libpng16_static", "libexpatMD", "zlib", "bz2",
              "brotlidec", "brotlicommon")
    add_syslinks("pathcch", "shlwapi")
```

两个目标共用 `MD`、`/EHsc`、`/utf-8`、`/sdl`、`UNICODE`、`_UNICODE`、`_WINDOWS` 和 `NOMINMAX`。正式接入时沿用现有应用目标名。避免 `src/*.cpp` 把界面文件又编入主目标，例如放在独立子目录。静态分支将上面实际用到的第三方库随 SDK 开发包一起提供，应用端即可只读本地头文件和库。动态分支仅链接同名的三份 SDK 导入库，运行时把 DLL 放在 EXE 旁。无需迁移项目构建系统或在每次 xmake 构建时执行 Conan、CMake。

| 组合 | 实际结果 | 判断 |
|---|---|---|
| 原始 C++20 + `/sdl` 直接包含 SDK 头 | `Util/lpaddedvector.h:1109,1168` 使用 `std::allocator::destroy`，实报 C2039。`1315` 也使用旧 `construct` | 当前版本无法按原参数直接接入 |
| 只加 `_HAS_DEPRECATED_ALLOCATOR_MEMBERS=1` | 成员恢复，`/sdl` 下旧接口弃用诊断变为 C4996 | 仍不可用 |
| 再加 `_SILENCE_CXX17_OLD_ALLOCATOR_MEMBERS_DEPRECATION_WARNING` | 保留 `/sdl`，全 C++20 静态和动态验证均通过 | 两个宏只在本机 MSVC STL 版本验证，工具链升级存在风险 |
| C++20 入口 + C++14 界面对象 | 不加上述两个宏，静态和动态均编译、运行并完成取样 | 推荐。仅限制直接包含 SDK 的源文件，应用其余部分继续 C++20 |

固定同架构、工具集、迭代器调试级别、异常设置和 CRT。Release 用 `/MD`，Debug 使用匹配的 `/MDd` 包，不混用导入库与静态库。以安装目录生成的 `include/lsdklibtype.h` 为准，源码树同名头受 `LCD_BUILD_SHARED` 控制，混用会选错导入导出语义（`config-win32.cmake:131–155`、`GUI/lguimacros.h:17–25`）。跨版本仍应遵守 [MSVC 二进制兼容限制](https://learn.microsoft.com/en-us/cpp/porting/binary-compat-2015-2017?view=msvc-170)。本次未验证 x86、Debug、其他工具集或 `/MT`。

### 3.2 依赖、目录与分发

| 层次 | 本机实际需要的内容 |
|---|---|
| SDK | `larkgui → larkcore + larkutil`，`larkcore → larkutil`。Windows 核心链接 Pathcch、Shlwapi 等系统库。见 `config-win32.cmake:82–112` |
| 外部依赖 | 直接依赖 Fontconfig 2.15.0、FreeType 2.13.3、libpng 1.6.44。缓存还解析到 Expat 2.6.3、zlib 1.3.1、bzip2 1.0.8、Brotli 1.1.0。实际可用的链接集合见上方。关闭 Cairo、OpenGL 和 SDK 内建 GTest 目标，测试验证单独使用本地 GTest |
| 开发包 | 安装树的 `include/`、三个模块头目录、`lib/`。`conanfile.py:78–100` 另把依赖复制到构建树，静态接入必须带齐相应传递库，单发安装树的三个 .lib 不完整 |
| 两版公共运行文件 | `lark.config` 写入无 BOM 的 `SdkPath=`，`fonts/fonts.conf` 来自 `fonts.conf.win32.in`，`assets/glyphicons-16.png` 与 `assets/lark-logo.png`。本次共 10,996 字节。这是已跑通的精简集合，其他尺寸图标按使用情况添加 |
| 只在动态版分发 | `larkgui.dll` 1,714,176 B、`larkcore.dll` 139,776 B、`larkutil.dll` 178,176 B，共 2,032,128 B。两个版本均未观察到独立 Fontconfig、FreeType 或 PNG DLL 导入 |
| 系统运行库 | 两版均依赖 `MSVCP140.dll`、`VCRUNTIME140.dll`、`VCRUNTIME140_1.dll` 和 UCRT。目标机需具备相容运行库。原版程序也导入这些运行库。见 [dumpbin 输出](evidence/larksdk-gui/imports.txt) |

`Core/lapplication.cpp:165–198` 会查找配置文件，`GUI/lwindowapplication.cpp:119–135` 在 SDK 路径为空时从 EXE 旁找 `assets`。`GUI/graphics/lglyphiconinterface.cpp:57–69` 按图标尺寸取文件，`GUI/window/ldrawablewindow.cpp:46–51` 在存在时加载默认图标。CMake 示例把构建目录绝对路径写进 `lark.config`（`snippet/CMakeLists.txt:27–40`），不应照搬到便携包。

**便携结论。** 从独立目录启动、工作目录指向包外、子进程 PATH 缩到系统目录、移除 `FONTCONFIG_PATH` 和 `FONTCONFIG_FILE` 后能运行。另将全 C++20 两个包放入中文路径各启动一次，均读到关键像素并正常退出。仍依赖本机字体、运行库与可写目录，未验证干净系统或完全单文件分发。应用继续以 EXE 所在的 CSharpLoader 根目录为数据位置，不因资源目录改变 INI 和标记文件位置。对外分发前需检查 SDK 及随包依赖的授权与声明，`conanfile.py:12–16` 标为 Cytech License，本次没有完成许可审查。

## 4. 实测结果与可复核性

**环境。** 2026-12-27，Windows build 26200.6584，AMD Ryzen 7 9700X，VS 2019 Build Tools v142，MSVC 19.29.30159，CMake 4.5.2，Conan 2.6.0，xmake 3.1.3。全部指标为本机 x64 Release。原应用在临时目录按原 `xmake.lua` 重编得到 392,704 B，包含原图标和对话框资源。未用它作为运行性能基线。

### 4.1 原版示例和测试

| SDK 示例，路径均为 `snippet/<名称>/main.cpp` | 动态版 EXE | 静态版 EXE | 动态版单次响应 | 可见结果 |
|---|---:|---:|---:|---|
| DropDownTest | 18,944 B | 1,517,056 B | 32.7 ms | ![默认选择框与箭头](assets/larksdk-gui-DropDownTest.png) |
| TextFieldTest | 11,776 B | 1,513,472 B | 35.6 ms | ![中英文初始文本](assets/larksdk-gui-TextFieldTest.png) |
| CheckBoxTest | 24,064 B | 1,517,056 B | 38.1 ms | ![选中、三态、禁用和按钮](assets/larksdk-gui-CheckBoxTest.png) |

示例各跑一次，见[原始结果](evidence/larksdk-gui/snippets.csv)。`snippet/StackedViewTest/main.cpp:8–9,38–42` 引用了当前源树缺失的 `ltextarea.h`、`ldatetimeedit.h`，未把该旧例作为可用证明。切页改用当前 `LStackedView` 实测。`snippet/AsyncLogCloudStorageClient/clientcard.cpp:9–18` 与 `uploadcard.cpp:21–27` 已有 Flex、按钮配色和卡片绘制用法。

从 `test/lark-gui/` 取七个原测试文件，单独链接本地 GoogleTest，筛出无需手工关闭窗口的 25 项。`timedwindow.h:5–9` 中 `TimedWindow` 当前是普通窗口别名，未运行整套交互测试。

- **逐项独立进程执行通过 24/25。** 覆盖按钮 7、复选框 3、下拉计数 1、布局 6、层叠页 5、文本框 2。字体 1 项失败。`lfont_test.cpp:15` 期望 `setSize(-1)` 抛异常，`GUI/graphics/lfont.h:60` 直接赋值。调用方应保证正字号。详见[逐项记录](evidence/larksdk-gui/tests.csv)及[失败原文](evidence/larksdk-gui/build.txt)。
- **在一个进程内顺序运行只通过 7/25。** 除字体外，17 项因重复注册顶层窗口类返回 1410。`GUI/cross-platform/win32/lwin32displayinterface.cpp:23–59` 构造时注册三种窗口类，本版源码未找到对应的 `UnregisterClass`。应用保持一个 `LWindowApplication`，切页不重启应用对象。详见[同进程 XML](evidence/larksdk-gui/single-process.xml)。
- `ldropdown_test.cpp:27–40` 验证增加项和计数，后面的当前项等测试被注释。`ltextswitch_test.cpp` 的测试也处于注释状态，不能据文件名推定已有开关或完整编辑式下拉框。

### 4.2 四页 PoC 的体积、启动和内存

| 应用编译方式 | SDK 链接 | EXE 字节 | 未压缩运行包 | 窗口响应 | 关键画面可读（范围） | 工作集 | 私有字节 |
|---|---|---:|---:|---:|---:|---:|---:|
| **C++20 入口 + C++14 界面** | **静态** | **1,567,744** | **1.506 MiB** | **34.9 ms** | **97.4 ms（93.5–129.1）** | **26.79 MiB** | **12.06 MiB** |
| C++20 入口 + C++14 界面 | 动态 | 50,176 | 1.996 MiB | 85.0 ms | 87.7 ms（83.5–126.1） | 27.37 MiB | 12.16 MiB |
| C++20 加兼容宏 | 静态 | 1,567,232 | 1.505 MiB | 44.3 ms | 115.9 ms（99.4–130.1） | 28.85 MiB | 12.20 MiB |
| C++20 加兼容宏 | 动态 | 49,152 | 1.995 MiB | 43.5 ms | 114.2 ms（101.1–217.9） | 29.41 MiB | 12.31 MiB |

**口径。** 每种编译方式按动态、静态顺序交替各运行 6 次，丢弃第 0 次，表中为余下 5 次中位数和画面时间最小至最大值。用外部 Stopwatch 从 `Process.Start` 前计时，轮询主窗口并用 `WM_NULL` 检查响应，再通过客户区读取保存按钮及末行分隔线两处预期颜色，约每 2 ms 轮询。1 秒后读取 `WorkingSet64` 和 `PrivateMemorySize64`，最后关闭。包含进程启动、调度、轮询及取色开销，无法代表冷启动或显示器真正首帧。工作集与私有字节是不同口径，不相加。

[逐次数据](evidence/larksdk-gui/timings.csv)含全部 24 次启动和中文路径的两次补测。[文件清单与哈希](evidence/larksdk-gui/files.csv)中 `mixed` 为分开编译，`measure` 为全 C++20，`original` 为原项目。包体不含调试文件、编译期库、系统运行库与原应用业务及图标。控制台被隐藏时观察到 `SetConsoleOutputCP(CP_UTF8)` 警告（`Core/cross-platform/win32/lwin32interface.cpp:33–35`），未阻碍本轮显示和退出。

静态推荐包比同组合动态包少 514,560 B 和三个 DLL。启动区间重叠、样本少，不能认定某种链接方式性能更好。`GUI/window/ltopwindow.cpp:116–119` 按屏幕尺寸创建绘制表面，`GUI/cross-platform/win32/lwin32windowcontext.cpp:303–304` 用 `SetDIBits / BitBlt` 输出。内存与重绘成本还受屏幕和窗口数量影响，未测 4K、长时间运行或连续重绘。

### 4.3 构建复核路径

只在独立源码副本执行。SDK 顶层 `CMakeLists.txt:297–300` 在禁用测试时会处理源码树 `build/Taskfile_tests.yml`，单指定外部构建目录不足以隔离。副本包含 `src`、`assets`、根目录 CMake 与 Conan 文件、字体模板、`snippet/CMakeLists.txt` 和三个示例，仅在副本的三个示例目录创建 `.buildme`。以下为静态构建参数，动态版将输出目录替换为 `shared`，`shared=True` 且 `BUILD_SHARED_LIBS=ON`。

```powershell
conan install sdk -of static -nr -s build_type=Release -o '&:shared=False' -o '&:with_cairo=False' -o '&:with_opengl=False' -o '&:with_gtest=False'
cmake -S sdk -B static/build -G 'Visual Studio 16 2019' -A x64 -T v142 '-DCMAKE_TOOLCHAIN_FILE=generators/conan_toolchain.cmake' '-DPACKAGE_VERSION=1.0.0' -Dwith_cairo=OFF -Dwith_opengl=OFF -Dwith_gtest=OFF -DCMAKE_POLICY_DEFAULT_CMP0091=NEW -DCMAKE_CONFIGURATION_TYPES=Release -DBUILD_SHARED_LIBS=OFF -DCCACHE_EXECUTABLE=OFF
cmake --build static/build --config Release --target DropDownTest TextFieldTest CheckBoxTest --parallel 3
cmake --install static/build --config Release
```

`-nr` 只使用现有 Conan 缓存。在临时样例目录使用 `xmake f -p windows -a x64 -m release --vs=2019`、`xmake -rv`。[样例和测量脚本](evidence/larksdk-gui/archive/)已归档。`poc/` 为四页交互样例，`mix/` 为分开编译的静态版本，`checks/` 为分开编译的动态版本及专项测试，`capture.ps1` 为测量工具。归档不含临时构建树、SDK 和二进制产物。

## 5. 保留现有业务的迁移风险

### 5.1 旧程序实际做什么

`main.cpp:7614–7684` 用命名互斥体保证单实例，在 EXE 目录检查文件，再用 `DialogBox` 进入主对话框。`DialogProc` 占第 2832–5694 行，持有控件句柄、解析命令、读写配置并管理关闭。`ToggleAtkBaseSwitch` 就包含读取文本、约束数值、改文件名、更新开关和保存状态（1172–1218）。**只替换资源或把全部按钮连接到现有无参函数，仍然会依赖被移除的 HWND。**

旧程序通过 **EXE 旁的文件名和模拟按键** 与 MOD 协作。下表将用户注册的全局快捷键与发给 MOD 的操作分开记录。默认热键均加 `Ctrl+Shift`，来源为 `main.cpp:14–19,119–200,2276–2325,3497–3528`。

| 操作 | 热键 ID / 默认末键 | 现有行为与必须检验的差异 | main.cpp |
|---|---|---|---|
| 加速 | 1006 / F7 | 单次执行 F5，无持续开关 | 1078–1097、1376–1386、5356–5360 |
| 攻击力 | 1001 / F8 | 开启时约束到 0–108000，更新 `_atkBase_`，关闭还原 -1。成功后触发 Ctrl+F1 | 809–816、1172–1218 |
| 无限血 | 1004 / F9 | `_infHP_` 在 1 与 0 间切换，成功后触发 Ctrl+F2 | 906–914、1300–1328 |
| 血量 | 1007 / 9 | 校验空值和不超过血上限。先按血量、后按输入的上限两次改 `_maxHP_`，分别按成功情况触发 Ctrl+F10。第一步成功后另等 50 ms。没有独立血量文件 | 4093–4097、7349–7435 |
| 血上限 | 1002 / F10 | 与血量共用文件，开时约束到 0–108000，关时 -1，成功后触发 Ctrl+F10 | 820–829、1220–1266 |
| 棍势 | 1005 / F11 | 按钮仅执行棍势，更新 `_gunshi_` 并触发 Ctrl+F11。**热键还会调用血量设置，即使前一步没有成功返回值供判断** | 917–950、1330–1336、1363–1373、5349–5354 |
| 四灾 | 1003 / F12 | 寒、火、毒、雷四值，**一个热键、一个总开关**。分别改 `_szHan_`、`_szHuo_`、`_szDu_`、`_szLei_`。关闭还原 -1，全部成功才触发 Ctrl+F12。部分已改的文件没有自动回滚 | 831–903、1268–1298、5335–5340 |

因此可以复用按钮与热键共同的底层动作，同时保留来源相关的附加动作、执行顺序和窗口闪烁。`main.cpp:953–1097` 的模拟输入同步等待修饰键松开，单次轮询累计上限 10 秒，另有固定等待。直接放进 Lark 回调仍然阻塞界面。应先记录行为和耗时。调整时序、改成并发或合并动作都需要单独评估。

### 5.2 快捷键、前台与生命周期

| 风险 | 当前依据和处理建议 |
|---|---|
| **高 · 系统热键接收** | `RegisterAllHotkeys / UnregisterAllHotkeys`（1991–2223）绑定 `g_hWndMain`，激活时重新注册（5686–5690），销毁时注销（3644–3652）。SDK 顶层窗口过程未专门处理 `WM_HOTKEY`。用 `windowContext()->windowHandle()` 取得真实 HWND（`GUI/cross-platform/lwindowcontext.h:105`、`GUI/cross-platform/win32/lwin32windowcontext.h:50–56`），同线程 [SetWindowSubclass](https://learn.microsoft.com/en-us/windows/desktop/api/commctrl/nf-commctrl-setwindowsubclass) 只接所需消息，其他消息交回默认链。PoC 向自己的窗口投递合成 `WM_HOTKEY` 并收到，未注册或按下真实全局热键 |
| **高 · 录入与冲突** | `HotkeyInputDlgProc`（1389–1983）暂停并清理热键消息，阻止业务触发，使用低级键盘钩子、计时器、Esc/Enter、MOD 保留键及七项互斥检查，失败时有恢复旧值的分支。首轮保留原录入对话框及 Win32 注册逻辑，维护父窗口、取消路径、键名显示和七组恢复默认入口（4048–4090、5049–5315）。原钩子按“设置快捷键”标题寻窗，改标题也会影响行为 |
| **高 · 游戏前台** | 帮助文字第 5947 行说明前台使用。唯一 `GetForegroundWindow()`（1941）检查录入框焦点。`WM_HOTKEY` 仅检查阻止标志，模拟键盘输入前未见游戏进程、窗口或连接状态校验。样例“待连接”是占位。不要依据图片添加前台拦截或宣称已经检测游戏。原路径在其他窗口处于前台时存在误投按键风险，应单独决定是否变更 |
| **高 · 关闭与还原** | `WM_CLOSE`（5629–5684）先保存八组当前文本与常用值，清四个开关，再保存热键及状态并恢复标记文件。`RenameAllFilesToDefault`（2655–2778）恢复攻击、上限、四灾和无限血，**明确不恢复棍势**。返回值在关闭处未检查，且状态保存重复执行。需覆盖标题栏、Alt+F4、程序主动关闭等路径，在组件销毁前完成现有保存与恢复，避免初始化失败也覆盖旧配置 |
| **中 · 退出时机与单实例** | SDK Win32 在 `WM_DESTROY` 发送关闭事件（`GUI/cross-platform/win32/lwin32global.cpp:328–332`），`LDrawableWindow::close()` 也可直接发出关闭事件（`GUI/window/ldrawablewindow.cpp:99–102`），`ltopwindow.cpp:75–105` 处理子对话框及退出。不能只拦一种关闭方式。原 `WinMain`（7619–7653）依赖互斥体和按标题找窗口，资源标题与查找字符串不同，第二实例的唤醒需实测 |

[Microsoft 的 RegisterHotKey 文档](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-registerhotkey)区分 HWND 消息与线程消息，并提示 F12 为调试器保留。现有四灾默认键包含 F12，登记为兼容风险，保留原默认值及注册失败回退测试。`main.cpp:3468–3487` 的失败重试中，血量末键复位后写入的是上限修饰键变量。此类旧行为另列核对，不能随换肤自行修正。

### 5.3 配置和常用值不能按示例重新定义

| 原有契约 | 对应源码和验收重点 |
|---|---|
| 路径与首次启动 | `main.cpp:305–306,653–745,3242–3256,7660–7677`。`GetModuleFileName` 定位 EXE 目录，按前缀查找八个文件。`WinMain` 首次检查早于读取 INI 的 `FirstRun`，窗口初始化会再查。要覆盖无 INI、缺文件、同前缀多文件、只读目录与重启 |
| 全局快捷键和状态 | `XiaoFenglingcf.ini` 的七组 `*Hotkey` 分别保存 `Key / Modifiers`。`State` 保存首次标识及当前配置名。启动强制四个开关关闭，单项 `*State` 还保存部分最近数值。见 2225–2383、2386–2551。不得把快捷键变成按配置切换 |
| 命名配置 | `SavedValues` 的逗号序列固定为**攻击力、血上限、寒、火、毒、雷、棍势**七项。血量另存，快捷键不在序列中。保留“默认”名称保护、空名拒绝、覆写确认、删除确认、删除后回默认、选中加载和输入“默认”联动。见 5365–5624、5697–5902。已有 `wcstok_s` 对空字段的处理也应纳入兼容样本 |
| 恢复顺序 | 先恢复组合框文本，再由部分 `LastNumber` 和首启默认值或命名配置覆盖。见 2899–3055、3242–3446。血上限空或 0 有回填 360 分支。`LoadDefaultValues`（7279–7325）写 172、360、四个 129 和 100，没有设置血量，`XueliangCombo` 缺省读 169（7570–7580）。图中 100、500、1000 均不定义新默认值 |
| 八项常用值 | 保留各自的默认项、手输、选择、添加、删除确认、重复检查和重启恢复。数值编辑限制与保存校验分散在 2899–3139、3663–5035。`*Custom/Values` 为独立列表，`*Combo/CurrentText` 为编辑文字（6057–7277、7449–7612）。棍势有独立选中处理。禁止用一份固定下拉数据替代全部字段 |
| 已有不一致 | 火属性表将显示串 `79` 配为值 `99`（270–274），列表展示用 `name`，默认值检查用 `value`（4592–4598、6790–6806、6883）。部分入口允许 0，但自定义值写入或加载会过滤非正数（4586–4589、6848、6873–6883）。应先复现选择、判重、保存、再读行为，不能在样式重构中顺带统一 |
| 其他入口 | 保留帮助、关于、MOD 网址、原说明和识别信息（3143–3190、5038–5044、5907–6052，`xiaofengling.rc` 帮助菜单）。参考图没有显示的快捷键文本、恢复默认、八项常用值管理和删除配置，正式界面仍需提供可发现的入口 |

### 5.4 最少需要拆开的部分

1. 将现有控件的取值和回填留在 UI 边界。原来的数字校验、文件名处理、按键调用、INI 节名和数据顺序继续共用。不要让新页面和隐藏的 Win32 表单各自保存一份状态。
2. 每次业务动作先读取界面值，按当前入口执行，再根据结果同步可编辑性和显示。`LCheckBox::setCheckState`、`LTextField::setText` 修改时可能发信号，初始化、加载配置、失败回填需要避免二次执行。四灾部分成功、血量两步失败需分别核对文件与界面。
3. Win32 继续负责单实例、主 HWND、热键录入和注册。只保留一个主循环，关闭前按既有顺序保存数据、恢复文件并注销资源。此阶段不引入新配置格式、插件体系或第二套事件循环。

## 6. 两条路线比较

原生路线按保留 Win32 的编辑框、可编辑组合框和系统消息，Direct2D / DirectWrite 负责外观评估。参考 [Direct2D 概览](https://learn.microsoft.com/en-us/windows/win32/direct2d/direct2d-overview)、[圆角矩形接口](https://learn.microsoft.com/en-us/windows/win32/api/d2d1/nf-d2d1-id2d1rendertarget-fillroundedrectangle%28constd2d1_rounded_rect__id2d1brush%29)及 [DirectWrite 说明](https://learn.microsoft.com/en-us/windows/win32/directwrite/introducing-directwrite)。原生路线未另做同界面实现，表中涉及的工期与维护难度均是工程判断。

| 维度 | LarkSDK GUI | Win32 + Direct2D / DirectWrite |
|---|---|---|
| 实现难度 | 四页和控件已经跑通。复杂点是可编辑组合框、DPI、自定义标题栏 | 绘制圆角、文字有直接 API。保留旧控件时仍需协调背景、弹层、焦点和自绘区域。页面容器、滚动和状态同步要自行组织 |
| 复用 | 可复用 Flex、页面栈、控件输入、信号、弹层及对话框 | 可直接保留更多 HWND 操作、输入法、系统快捷键和旧对话框。新导航和开关仍需开发 |
| 依赖与交付 | 三个 SDK 模块及字体、PNG 依赖，精简包实测约 1.51–2.00 MiB。静态便于复制，动态更易替换 SDK | D2D、DWrite 由 Windows 提供，无需上述 SDK 依赖。现有 392,704 B EXE 只作原版参照，不能代替重绘版体积 |
| 开发与维护 | 应用只维护少数样式类及 Win32 接口。需跟踪 SDK 头文件、事件生命周期和预编译包 | 旧业务适配量较低。长期需维护自绘控件状态、DPI、资源重建、无障碍和页面布局 |
| 性能与稳定性 | 小型固定界面已实测。内存绘制、屏幕尺寸缓冲、同进程重复注册和负字号测试有明确边界 | 系统提供硬件加速及文字排版。没有本项目的对应实测，无法声称更快、更省内存或更稳定 |
| 扩展性 | 增加参数行与页面可复用现有组合。界面具备跨平台复用潜力，业务仍依赖 Windows | 对 Win32 热键、输入法和系统窗口行为更直接。跨平台复用有限 |

**取舍。** 当前要求优先复用已有 GUI，且静态包可独立启动，支持先选 LarkSDK。若对可编辑下拉的兼容必须重写整套编辑器，或者跨 DPI 与原生窗口行为只能靠大范围修改 SDK，原生方案的复用优势会更大。届时先比较局部保留 Win32 控件的成本，再决定是否整体改选。无需为此预先开发两套 UI。

## 7. 下一阶段计划（未启动）

| 顺序 | 人工审核通过后建议做的工作 | 验收依据 |
|---|---|---|
| 1 | 固定原程序行为样本，单独列出现有疑点 | 使用隔离 INI 与标记文件副本，覆盖七个热键、八组输入、四个开关、三项执行动作、配置和退出。记录触发顺序、文件名和重启值。未确认的差异沿用原行为 |
| 2 | 验证一个完整参数行和一个配置名输入框 | 真实输入法、选择与粘贴、数字限制、常用值增删、默认保护、失败回填、键盘导航。覆盖 100% / 125% / 150% / 200%、跨屏、任务栏和小屏滚动，检查下拉是否被遮挡。评估是否需要局部原生输入控件 |
| 3 | 若前两步通过，再接入原窗口生命周期和业务 | 保留单实例、快捷键显示与默认恢复、录入冲突与取消、前后台行为、棍势热键附加动作和血量双步骤。分别核验四灾部分失败、配置覆盖与删除、关闭恢复、重复启动。未授权前不连接真实游戏 |
| 4 | 便携包和回归验收 | 干净环境验证安装包依赖、中文目录、标准权限、升级时保留旧 INI 与标记文件。测最终 Release 包体、可见时间、工作集和长时运行。正式版本与当前样例分别记录 |

**审核范围**为技术路线、功能保留清单和后续验证顺序。四张参考图与本次截图均为视觉样例，未冻结正式设计。本轮到此暂停。
