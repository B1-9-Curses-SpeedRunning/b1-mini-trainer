# 小风灵 v0.4.0 · Win32 精简与回归验收

2026-12-28，Windows x64，C++20、xmake、Slint 1.19.1、Winit、Software Renderer、静态 CRT。未修改 Slint、增加依赖、推送或发布。体验前关闭其他版本，避免在游戏目录试用。执行、开关和热键会向前台应用发键。

[角色与战斗](slint-native/page0-125.png) · [四灾](slint-native/page1-125.png) · [配置](slint-native/page2-125.png) · [说明](slint-native/page3-125.png)  
[录入](slint-native/key.png) · [小键盘](slint-native/numpad.png) · [冲突](slint-native/real-conflict.png) · [提示](slint-native/notice.png) · [成功](slint-native/success.png) · [覆盖](slint-native/overwrite.png) · [删除](slint-native/delete.png) · [错误](slint-native/error.png)

## 改动及取舍

- 运行期对话框共用 Slint PopupWindow、FocusScope 和回调。保存前验证，确认后写入。配置删除和覆盖默认取消，常用值删除默认确认。点击遮罩不改变选择，关闭恢复焦点。移除旧资源对话框、无用 ID、画刷、GUI 焦点与定时器调用、全部 PostMessage 和业务 WM_APP 转发。5 处 MessageBox 仅用于单实例和初始化失败。
- 录入时暂停全局注册，退出、重试或失败时清理钩子，按原规则恢复注册。Slint KeyEvent 缺少 Windows 虚拟键码。保留窗口键消息和仅在录入且窗口位于前台时采集的低级钩子，Slint Timer 更新预览。实测外部占用 Ctrl+Shift+F15 时，合成输入未进入钩子，窗口只收到末键松开。仅在缺少末键时补录。该键沿用原版“键126”显示。
- Windows 侧保留互斥体、跨进程窗口激活、全局热键与消息接入、闪烁、模拟按键、EXE 路径、INI 和编码转换。FindFirstFile 等保留首个匹配顺序，CreateFile 保留 CREATE_NEW，MoveFile 保留不覆盖目标的语义。路径用 std::filesystem，休眠用 sleep_for，数值解析用 wcstol，逗号拆分跳过空项，匹配用 towlower。Slint 原生选择后端。
- 窗口 icon 嵌入原 ICO 的 48 像素帧。Winit 实测只设置小图标，保留一次 WM_SETICON 设置大图标。保留 EXE 图标，原资源无版本块，补上 0.4.0。Winit 自带 DPI 初始化，考虑启动前提示和实际系统缩放覆盖范围，保留原 DPI 设置。去掉显式 shell32 链接，框架仍导入系统 Shell。[导入表](slint-native/imports.txt)

| 源码统计 | 5c20cf5 | 本版 |
|---|---:|---:|
| Win32 函数种类 / 调用点 | 54 / 119 | 41 / 69 |
| 微软专有 CRT 种类 / 调用点 | 5 / 16 | 0 / 0 |
| 直接或间接引入 windows.h 的 .cpp | 7 | 5 |
| 公共业务头中包含 windows.h 的文件 | 1 | 0 |
| src 文本源码行数 | 1653 | 1642 |

[逐项明细](slint-native/source.json)按静态调用点计，不展开循环、宏或框架。行数包含头文件、Slint、资源脚本、注释和空行。直接写 #include <windows.h> 的文件由 client.h 一处变成 main.cpp、config.cpp 和内部 win32.h 三处。controller.cpp、help.cpp 已解除传递依赖。

## 如何判断一致

[回归日志](slint-native/checks.txt) · [reference 实测](slint-native/reference.json) · [新版实测](slint-native/candidate.json) · [异常样本](slint-native/compatibility.json)

1. 分别用 reference/ 和当前源码构建测试版，主回归和兼容性测试复用这两份程序，各用独立数据目录。对比两版结果后再核对存档。19 项结果完全一致，其中 actions 是 136 条有序事件。每条比较目标文件名、改名成功或失败、按键码和按下或释放。例如设置血量 169 时先改为 _maxHP_169，发 Ctrl+F10，再改回 _maxHP_360，重复同一组合。真实改名、读写隔离 INI，拦截业务发键。另比对标记集合、编辑值、列表数量、开关、配置和退出重启结果。
2. 七个界面控件实际点击与前 40 条事件一致。覆盖八个编辑器、常用值、数值边界、历史 UTF-16 配置、空字段、大小写、重复前缀、同名目标、锁定改名、异常退出、四灾部分失败和棍势热键联动。保留火属性 79/99、部分零值提示成功但不持久化等旧行为。
3. 七项热键设置、冲突、恢复、重启、录入中屏蔽七条热键消息、Tab/回车/Esc、遮罩、最小化、最大化、移动、重复启动和关闭通过。系统合成 Ctrl+Shift+F15 实际触发记录版，输出拦截。前台实测[拼音候选](slint-native/candidate-SHURU.png)、[两次上屏](slint-native/ime.png)、[复制粘贴和选区替换](slint-native/selection.png)，回读 INI，原剪贴板八种格式逐字节恢复。前台专项在补版本资源和收尾清理前进行。
4. Debug 全编、启动切页与对话框通过。Release 全编 7.125 秒，空构建 0.031 秒。xmake test 两组均通过，包含带空格路径、入口、导入和嵌入资源的增量重编。四页在系统 125% 和进程指定 100%、150%、200% 下验证尺寸、选页和图标。

## 同条件实测

[重建对照](slint-native/client.json) · [本版](slint-native/native.json) · [包体清单](slint-native/package.json)

本机最初没有旧交付目录。用未改动的 5c20cf5 重建对照包，EXE 与历史清单等长、哈希不同，单独保留在 delivery/slint-client。两包都从 ZIP 解压至中文临时目录，在同一独立桌面、120 DPI、仅 System32 的 PATH 下串行运行。启动六次，舍弃第一次，取后五次响应中位数。计至可见窗口响应 WM_NULL，含轮询。约 15 秒后取五次工作集中位数。空闲和最小化各测 20 秒，CPU 按单核计算。

| 发布包 | EXE MiB | 目录 MiB | ZIP MiB | DLL | 响应 ms | 稳定工作集 MiB | 空闲 CPU | 最小化 CPU |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 5c20cf5 | 10.122 | 10.281 | 5.384 | 0 | 63.52 | 38.58 | 0.0781% | 0.0000% |
| 本版 | 10.153 | 10.313 | 5.401 | 0 | 61.57 | 38.79 | 0.0781% | 0.0781% |

新版 EXE 增加 32 KiB，稳定工作集增加约 0.21 MiB。最小化的 CPU 差值相当于 20 秒内多计 15.625 ms。短测有调度和轮询误差，不能据此断言启动提速。

## 尚未验证

未连接真实游戏或 MOD，未确认游戏收键、实体键盘全部布局、跨显示器切换、其他系统原生 DPI、外部网页及长时间运行。热键不检查游戏前台。单实例沿用旧标题匹配，找不到原窗口时第二实例提示后退出。在源码包根目录运行 xmake test 可重现对照，无需 Git 历史。等待本人体验验收。
