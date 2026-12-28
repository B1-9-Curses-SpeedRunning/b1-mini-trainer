# 小风灵 v0.4.0 · Slint 客户端交付记录

2026-12-28，寝室台式机，Windows x64。本次将 [LarkSDK 客户端](client-release.md) 迁移到 Slint，沿用[单窗口原型](gui-framework-comparison.md)验证的可编辑下拉框和[精简构建](slint-minimal-build.md)的静态链接方案。完整包为 10.281 MiB，无随包 DLL。隔离回归的 19 项快照与原版一致，前台拼音选词和重启后配置回读通过。

本版用 Win32 对话框录入快捷键和确认操作。后续迁移到 Slint 弹窗的验证见 [Win32 精简与回归验收](slint-native-release.md)。

[构建、测试与打包](../README.md) · [体验说明](../scripts/体验说明.txt) · [大小与 SHA-256](evidence/slint-client/package.json)

本次交付目录为 `delivery/slint-client/`，内含 `b1-mini-trainer-x64/b1-mini-trainer.exe` 和 `b1-mini-trainer-x64.zip`。这些文件由本地打包生成。

**先退出其他版本，在单独的可写目录体验。** 程序在 EXE 旁创建八个标记文件并读写 `XiaoFenglingcf.ini`。原版没有游戏前台校验，只有录入快捷键时检查前台窗口。执行、开关和全局快捷键有误发到其他应用的风险。测试没有接入真实游戏或 MOD。

## 实际界面

Release 窗口最小客户区为 920 × 520 逻辑像素，支持调整大小和最大化。125% 使用系统实际缩放，其他三档通过进程变量 `SLINT_SCALE_FACTOR` 指定。每档均点击四页，检查选中状态和窗口尺寸。

**系统缩放 125% · 1150 × 650**

| 角色与战斗 | 四灾属性 |
| --- | --- |
| ![角色与战斗](assets/slint-page0-125.png) | ![四灾属性](assets/slint-page1-125.png) |

| 配置管理 | 使用说明 |
| --- | --- |
| ![配置管理](assets/slint-page2-125.png) | ![使用说明](assets/slint-page3-125.png) |

<details>
<summary>查看 100%、150%、200% 三档布局</summary>

| 页面 | 100% · 920 × 520 | 150% · 1380 × 780 | 200% · 1840 × 1040 |
| --- | --- | --- | --- |
| 角色与战斗 | ![角色与战斗 100%](assets/slint-page0-100.png) | ![角色与战斗 150%](assets/slint-page0-150.png) | ![角色与战斗 200%](assets/slint-page0-200.png) |
| 四灾属性 | ![四灾属性 100%](assets/slint-page1-100.png) | ![四灾属性 150%](assets/slint-page1-150.png) | ![四灾属性 200%](assets/slint-page1-200.png) |
| 配置管理 | ![配置管理 100%](assets/slint-page2-100.png) | ![配置管理 150%](assets/slint-page2-150.png) | ![配置管理 200%](assets/slint-page2-200.png) |
| 使用说明 | ![使用说明 100%](assets/slint-page3-100.png) | ![使用说明 150%](assets/slint-page3-150.png) | ![使用说明 200%](assets/slint-page3-200.png) |

</details>

<details>
<summary>查看常用值、开关、说明、快捷键和署名</summary>

| 常用值下拉选择 | 测试版开启状态 |
| --- | --- |
| ![常用值下拉选择](assets/slint-dropdown.png) | ![测试版开启状态](assets/slint-active.png) |

| 四灾共用开关 | 完整说明 |
| --- | --- |
| ![四灾共用开关](assets/slint-client-elements.png) | ![完整说明](assets/slint-usage.png) |

| Win32 快捷键录入 | 关于和官方署名 |
| --- | --- |
| ![Win32 快捷键录入](assets/win32-key.png) | ![关于和官方署名](assets/slint-about.png) |

</details>

## 构建与迁移

- [根工程](../xmake.lua) 只有一个正式目标，全程 C++20、MSVC x64、静态 CRT。实测 xmake 3.1.3、VS 2019 v142 14.29.30133、Windows SDK 10.0.22621.0、CMake 4.5.2、Rust 1.101.0。Release 为 /MT /O2，Debug 为 /MT /Od /Zi，两者复用同一静态库。[导入表](evidence/slint-client/imports.txt) 无 Lark、Slint 或 VC 可再发行 DLL。未用 UPX。
- [本地 package](../thirdparty/slint/xmake.lua) 固定 Slint 1.19.1、Corrosion 0.6.1、同版本 Windows AMD64 官方独立编译器，三份 SHA-256 随配方维护。优先复用现有 Rust、Cargo 和 CMake。xmake-repo 的 rust 包在本机未能识别 rustc，曾尝试安装 1.96.1 并因 RUSTUP_HOME 拼接错误失败。现直接探测已安装工具，缺失时才声明 Rust 包。未更改系统默认工具链。
- 本机 xmake 自带 curl 访问 GitHub 遇到 TLS 错误。实际首建复用已校验的源码归档和 Cargo 下载缓存，编译器由系统 curl 从 GitHub 发布页取得，三份归档交由 xmake 校验。无本地归档时配方使用上游 URL。网络受限时可在 `build/gui-comparison/` 放置 `slint-1.19.1.tar.gz`、`corrosion-0.6.1.tar.gz`、`slint-compiler-Windows-AMD64.tar.gz`。Windows tar 无法创建部分符号链接时 xmake 自动回退到 7-Zip。未在完全空白机器验证联网首次安装。
- 通过 `package.tools.cmake.install` 运行上游 api/cpp 构建。本机生成器为 Ninja，编译和链接使用 MSVC。Cargo 实际使用 `--locked --no-default-features --features=backend-winit,renderer-software,accessibility,std --crate-type=staticlib`。Release 优化为 s、fat LTO、一个 codegen unit、strip symbols，Rust 目标启用 +crt-static。关闭解释器、Skia、FemtoVG、托盘、测试与内建编译器构建。保留系统字体、输入法、剪贴板和 AccessKit。Cargo 运行库编译耗时约 80 秒。应用明确选择 winit-software。
- [生成规则](../rules/slint.lua) 在编译对象前生成单个头文件，使用 Fluent、edition 1.19 和 embed-files。读取编译器 depfile，按 Windows 盘符切分带空格的绝对路径。在有空格的项目副本以 8 路并行实测，入口、导入文件、带空格的嵌入 SVG 分别改变时，各重新生成一次并重编视图。仅触碰 controller.cpp 及两轮空构建均未运行 slint-compiler 或 Cargo。正式 Release 全量重编约 6.9 秒，空构建约 0.03 秒。
- 参考 CrossDesk dev 的 [包](https://github.com/kunkundi/crossdesk/blob/dev/deps/thirdparty/slint/xmake.lua)、[规则](https://github.com/kunkundi/crossdesk/blob/dev/apps/desktop/xmake/rules/slint.lua)、[依赖](https://github.com/kunkundi/crossdesk/blob/dev/apps/desktop/xmake/options.lua)和[目标](https://github.com/kunkundi/crossdesk/blob/dev/apps/desktop/xmake/targets.lua)的职责划分，按本项目静态验证参数独立实现。未复制 GPL 源码、移植远程桌面补丁或修改两个框架的源码。
- [Slint 界面](../src/trainer-ui.slint)与[组合控件](../src/controls.slint)处理页面、焦点和选区。保留标准 LineEdit 覆盖 ComboBox 文字区的方式。新增值时文字可能不变，选中索引须单独同步。[视图](../src/view.cpp)在 Winit 事件循环开始后取 HWND，连接 Slint 模型与[控制器](../src/controller.cpp)。实测在 Winit 点击回调中直接打开原生模态框会出现已激活却不可见的问题。现投递给本窗口，在 Win32 消息处理中打开，已验证提示、确认、录入和取消。
- 保留必要 Win32 代码用于互斥体、DPI 感知、图标、窗口消息、全局热键、录入钩子、确认框、UTF 转换、INI、文件和系统发键。移除旧界面手绘、原生组合框及子类、焦点遍历、手工 DPI 布局、说明及关于的原生对话框。Windows 资源见 [src/xiaofengling.rc](../src/xiaofengling.rc)。

## 回归证据

在仓库根目录执行 `xmake test`。源码目录调整后，使用独立 Windows 桌面复测，`incremental` 和 `client` 两组均通过，耗时 66.14 秒。前者检查 Slint 增量构建，后者串行执行下表前三项。截图和兼容性结果写入 `build/tests/`。下表的中文输入和后文的性能数据来自交付时的专项测试。

[运行摘录](evidence/slint-client/checks.txt) · [原版基线](regression-baseline.json) · [异常兼容样本](evidence/slint-client/compatibility.json)

| 覆盖范围 | 结果和方法 |
| --- | --- |
| 原版对照 | [回归脚本](../tests/regression.py) 从 9f0c484 与当前源码分别编译，19 项快照、136 条文件与按键事件完全一致，并与存档 JSON 核对。Win32 改名和 INI 在隔离目录真实执行，业务发键由测试头拦截。Slint 自身导入 SendInput，另核对应用对象文件，测试 EXE 不导入 keybd_event。测试适配只注入临时副本。 |
| 异常与交互 | [兼容脚本](../tests/compatibility.py) 对照 UTF-16 旧档、跳过空字段、注册失败回退、缺文件、重复前缀、强制终止再启动。录入时七条 WM_HOTKEY 均未产生动作。点击七个实际业务控件，前 40 条事件匹配。八个编辑框均实际输入、添加、下拉上下选择、确认删除。另测数字和长度约束、Tab 与回车、配置名称聚焦、保存、切换、重启、删除。 |
| 正式 EXE | [交互脚本](../tests/gui.py) 操作真实窗口，点击键名，向录入框投递按键消息。七组设置、重启、恢复默认、Esc、保留键和内部冲突、另一进程真实占用 Ctrl+Shift+F15 后原注册恢复均通过。最大化、最小化、重复启动、还原、移动、标题栏命中、关闭及 Alt+F4 消息通过。 |
| 中文输入 | [输入法脚本](../tests/ime.py) 在客户端持有焦点时合成系统键盘输入。连续两次空格选词得到“中文输入”，全选复制、粘贴和选区替换后回读“中文输入中文8”。保存并核对 INI，恢复文本剪贴板。 |

<details>
<summary>查看两次拼音选词、上屏与选区替换</summary>

| 拼音候选 zhongwen | 拼音候选 shuru |
| --- | --- |
| ![拼音候选 zhongwen](assets/slint-client-candidate-ZHONGWEN.png) | ![拼音候选 shuru](assets/slint-client-candidate-SHURU.png) |

| 两次选词后上屏 | 复制粘贴与选区替换 |
| --- | --- |
| ![两次选词后上屏](assets/slint-ime.png) | ![复制粘贴与选区替换](assets/slint-selection.png) |

</details>

保留原有联动和限制。棍势热键附带血量，按钮只改棍势。血量两次改名，四灾部分失败不回滚。命名配置顺序为攻击力、血上限、寒、火、毒、雷、棍势。血量另存，选默认不改血量。退出保存数值、关闭开关、还原七个标记，棍势保留。火属性显示 79 而预设校验用 99，部分 0 值提示保存但不持久化，均沿用历史语义。重复启动沿用互斥体和旧标题查找，实际为提示后退出第二实例。

## 性能与包体

交付时在同一台机器上重新解压四份 ZIP，大小和工作集均为 MiB。便携目录按首次启动前全部文件求和。两个正式客户端包含四页业务。两个 PoC 只演示控件，客户区也更小。

| 包与原始记录 | 客户区 px | EXE | 便携目录 | ZIP | DLL 数 | 响应 ms | 启动工作集 | 稳定工作集 | 空闲 CPU | 最小化 CPU |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| [LarkSDK 正式版](evidence/slint-client/lark.json) | 1055 × 598 | 1.808 | 2.490 | 1.198 | 3 | 65.38 | 47.11 | 47.11 | 0.0781% | 0.0781% |
| [Slint 原始 PoC](evidence/slint-client/original.json) | 600 × 325 | 0.626 | 29.625 | 13.780 | 4 | 39.36 | 37.42 | 37.58 | 0.2344% | 0% |
| [Slint 静态 PoC](evidence/slint-client/minimal.json) | 600 × 325 | 9.450 | 9.450 | 5.048 | 0 | 69.72 | 35.20 | 35.19 | 0% | 0% |
| [Slint 正式版](evidence/slint-client/client.json) | 1150 × 650 | 10.122 | 10.281 | 5.384 | 0 | 67.62 | 38.46 | 38.54 | 0.0781% | 0% |

当前[测量脚本](../tests/performance.py) 支持 `client`、`original` 和 `minimal`，分别对应 Slint 正式版、原始 PoC 和静态 PoC。LarkSDK 一行保留原始测量结果，含 `lark` 参数的旧脚本可用 `git show 4ade83c:tests/performance.py` 查看。

当时的 compare 模式在独立 Win32 桌面、120 DPI 下依次启动各包。每包使用单独的中文临时目录，工作目录在包外，PATH 仅含 System32。六次启动舍弃第一次，取后五次中位数。响应从创建进程前计至可见主窗口响应 WM_NULL，含 5 ms 轮询间隔，不能代表首帧绘制或冷启动。启动工作集在响应约 1 秒后读取。最后一次启动约 15 秒后，每隔半秒取工作集，共五次取中位数。曾因两个版本共用互斥体测到重复启动提示，已丢弃该组，增加主窗口校验并串行重测。

空闲和最小化各观察 20 秒，每 5 秒检查窗口。CPU 按进程用户态与内核态时间增量除以实际时长计算，单核满载为 100%。0% 表示窗口期内未测到增量。正式版空闲前后句柄从 414 降至 408，GDI 对象保持 49，最小化后两项均无增长。四包均能还原并正常退出。短测期间机器有其他构建活动，毫秒级差异仅供参考。此前静态 PoC 在日常桌面记录的 22.31 MiB 保留在[原报告](slint-minimal-build.md)，本表统一使用本轮实测。

正式版比精简静态 PoC 的 ZIP 增加约 0.34 MiB，稳定工作集比本轮 LarkSDK 正式版少约 8.57 MiB。便携目录加载的本地模块只有主程序。考虑完整交互和维护成本，至此停止体积优化。

## 署名与分发

按 [Slint Royalty-free 2.0 第 2(a) 条](https://slint.dev/legal/royalty-free/2.0/)，从一级侧栏打开[关于](#实际界面)可见官方 AboutSlint 控件。未增加启动画面，也未对外发布。

完整 ZIP 有六个文件，包括正式 EXE、体验说明和四份[许可及声明](../thirdparty/slint/notices/)。其中保留 Slint 许可原文、未修改的 Made With Slint 标志所用 CC BY-ND 4.0 声明、Inter 字体 OFL 及第三方声明。按静态构建生成的 Cargo 目标依赖记录（包缓存 share/slint/crates.txt）与同版官方 SDK 声明核对 209 个注册表依赖，补入本地依赖中的 46 份许可或通知文本，并列明 Fluent 图标和 Rust 标准库。清单可能包含被链接优化移除的项。

仓库根目录未发现项目独立许可证，本次未变更项目授权。公开发布前仍需确认项目及原有图标、文案的分发权限，并复核 CRT 和第三方声明。[测试日志和校验清单](evidence/slint-client/)独立于运行包。

## 留待体验

Debug 版已在本机启动、切页和关闭。Release 测试覆盖隔离目录内的窗口和文件操作，未启动游戏、连接真实 MOD、覆盖个人配置或验证实际游戏收键。未验证不同物理显示器间切换、其余三档系统原生 DPI、较小工作区、读屏器、长时间运行和完全空缓存联网构建。快捷键录入使用投递消息，未逐键验证实体键盘。外部链接未实际打开浏览器。当前阶段停在本地交付，等待本人体验与审核。
