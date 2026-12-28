# 小风灵 · b1-mini-trainer 最终专项验收

2026-12-28 · Windows x64 · 0.4.0 · 本机发布候选

**可交本人体验，暂不建议直接发布。** 七项功能的常规操作、历史快照和故障回归与最初 Win32 原版一致。补测确认一处会改变实际操作结果的差异。提示、错误、确认覆盖和确认删除打开时，原版仍能通过全局热键改变标记并发键，Slint 会忽略。另有冲突重试期间的注册时点差异。没有修复这些行为。未启动游戏或 MOD，尚无真实收键和联动结论。

直接运行 `D:\Workspace\b1-mini-trainer\delivery\final-validation\b1-mini-trainer-x64\b1-mini-trainer.exe`。仅体验界面时避开执行、开关和全局热键，正式版会向前台程序发送按键。升级前请退出程序，另存旧配置副本，保持编码并将副本命名为 `b1-mini-trainer.ini`。不要覆盖现有配置。

## 1. 基线和证据口径

- Git Commit 机器人审核了原有 39 个路径并交回执行。改名前按其分批方案本地提交 `d2ec354`、`041dcdd`、`c139150`、`5ac6205`。起点 `0cf2ec9`，提交后 master 干净，领先本地 origin/master 引用 9 个提交。此后本轮改名与报告留在工作区。未推送、未发布。
- 最初归档 `bb93e77` 与改名前 `5ac62052ecb7fd5f081bf6e814ab7c202b801c7b` 的 reference 主程序、ICO、RC 分别共用 Git 对象 `f5e40b1`、`f05676f`、`7506b75`。两次归档间只有 RC 文件名大小写和 resource.h 第 3 行注释变化。以此次改名后的 reference 为业务基准，另用 Git 中改名前的原版生成旧档和复跑主回归。上一阶段 slint-oop 仅作辅助对照。
- 本机 Windows 10.0.26200 x64、系统 DPI 120、简体中文环境、Python 3.11.15、xmake 3.1.3、VS 2019 v142。正式版 C++20、静态 CRT、Slint 1.19.1、Winit 和 Software Renderer。原版沿用 tests/reference.lua，临时将 GBK 源转 UTF-8 编译，另编译了一份未插桩原版，不将它交付为正式客户端。
- 证据根目录为 `delivery/final-validation/evidence/`。以下文件名均相对该目录。`reference-` 与 `candidate-` 分别表示原版和当前版。`old.json`、`new.json` 同序。`before.json` 记录初始状态及哈希，`after.json` 记录复核结果。`git/` 保存变更和归档核对材料。
- 两版共用单实例锁，串行运行。测试在 build 下独立中文目录真实读写 INI 和标记。主回归及故障样本使用 tests/trace.h，保留真实 MoveFile 结果，拦截 keybd_event。`_` 开头是成功改名的目标，`!` 为失败，`+/-` 表示虚拟键按下/释放。找不到源文件时不会调用 MoveFile，需结合标记快照。`times.txt` 为高精度毫秒时间戳，`gapsMs` 为相邻差，非游戏接收时间。
- 专项临时构建另用 `tools/life.h` 记录 API。除 force-ctrl 用例外读取真实修饰键状态。独立桌面测试控件消息，交互桌面用受前台检查保护的系统合成键复核。正式包副本只做 GUI、输入法、配置和窗口操作。未接触真实游戏目录或个人配置。

## 2. 命名调整清单

| 对象 | 实际变化与保留依据 |
|---|---|
| `reference/xiaofengling.rc`、`src/xiaofengling.rc` | 各自原目录改为 `b1-mini-trainer.rc`，均为纯重命名。原始 UTF-16 RC 和正式版 UTF-8 RC 分别逐字节相同，资源 ID、图标、版本、署名未改。正式二进制 .rsrc 与上一版逐字节相同。 |
| `XiaoFenglingcf.ini` | 运行时文件，仓库无实体。改为 EXE 同目录 `b1-mini-trainer.ini`。reference/main.cpp 53 条路径拼接及 1 条注释，src/config.h 的 ConfigStore 构造函数 1 处。保留 Profile API、Section、Key、默认值、写入轮次和编码处理。 |
| 构建 | reference/resource.h 第 3 行只改注释。tests/reference.lua 显式文件、tests/regression.py 的 RC 复制路径同步。根 xmake.lua 已用 src/*.rc，目标名已正确，原样保留。 |
| 测试 | tests/branches.py、compatibility.py、gui.py、ime.py、performance.py、regression.py 中合计 10 处 INI 路径。performance.py 增加 final 包映射，保留 oop 等历史包选择。未改已有断言和快照。 |
| 说明与打包 | README.md、scripts/体验说明.txt 同步运行路径和旧档操作。scripts/package-slint.py 默认输出改为 delivery/final-validation，继续拒绝覆盖。更新 .gitignore 注释，忽略规则不变。未发现需改的 C++ 变量、函数、宏或构建目标。 |
| 运行兼容标识 | src/main.cpp:26、reference/main.cpp:7619 的 `XiaoFengling_WM_Program_Instance` 必须继续跨版本互斥。查找标题 `小风灵（作者：尖奕）` 与实际 `小风灵v0.4.0` 保持原语义。中文产品名、版权、来源、标记前缀、消息 ID 与键码不动。 |
| 迁移说明 | README、体验说明和本报告保留旧名供对照，无运行时旧路径。只认新名，不探测、不迁移、不合并。 |
| 不改写的归档 | docs/client-release.md、larksdk-gui-feasibility.md、slint-client-release.md、slint-oop-baseline.md，docs/evidence/slint-native/{checks.txt,source.json}、slint-oop/checks.txt，合计 14 个命中行。旧交付、旧构建副本及本次原始证据按产生时的名称保留。 |

`names-before.txt`、`names-after.txt` 逐路径逐行列出结果。搜索覆盖 Git 跟踪及未忽略的新文件、路径、大小写和分隔符变体、Fengling 和独立 XFL，另解码 UTF-16 与 GBK。build、delivery 属于忽略的输出目录，不拿其中历史副本作为当前依赖。此次证据中旧样本生成脚本、旧名共存测试、迁移说明、编译日志和差异文件也会出现旧名。前后哈希清单覆盖上一交付目录全部 62 个文件，含运行后已有配置及标记。

核对 `git/changes.patch` 和 `git/stat.txt`。按字节仅允许上述两个旧文件名对应的替换，并核对所有源文件、资源、旧文档、thirdparty、rules 和 xmake.lua。reference 原始 SHA-256 如下，完整结果见 `verify.log`。

| 改名前文件 | SHA-256 |
|---|---|
| main.cpp | `c0d362639e50e339da2d6236c1ce969022c0ab9d9dbe23a1177ea87f26edc7b3` |
| resource.h | `d2a2b2a54280b6a6d0f7115d446aec9a145894d6b94a96500ab6794562480495` |
| logo.ico | `dbba1b8abbbd4ff7c6f6a5603455705acb52695552555de611ea61587318945f` |
| 原版 RC | `e609e7e8e2aed74cedbaa744cfab24e5e7adf395070ef464f6c72ea553d17d2d` |
| 正式版 RC | `26f700dbfe5588f8fca7fc008e0c96d475c1f9172d32a331ae72393debc7f0b6` |

## 3. 原版功能逐项对照

表中“相同”指本轮列明样本的事件、状态或写回结果相同。`*-branches.json` 中的 cases 含逐步数值、文件、过程 INI 和完整事件。`raw/` 保存本轮主回归和故障样本的两版原始流。

| 功能或测试场景 | reference 原版表现 | 当前版本表现 | 一致性结论 | 证据位置 |
|---|---|---|---|---|
| 攻击力 | _atkBase_ 在数值与 -1 间切换，成功发 Ctrl+F1。空、负、非数字及越界按 0 到 108000 归一 | 同顺序、结果和按松 | 实测一致 | old/new.json、*-branches.json |
| 最大生命 | _maxHP_ 成功发 Ctrl+F10。关闭受锁不切换，解锁后可重试 | 同原版 | 实测一致 | max locked off、max retry off |
| 四灾 | 寒火毒雷依序尝试，共用开关。缺火或毒受锁时保留部分改名，不发 Ctrl+F12 | 同原版 | 实测一致，存在部分成功 | old/new.json 的 partial、elements partial off |
| 无限血 | _infHP_ 在 1 和 0 间切换后发 Ctrl+F2。两向受锁均可重试 | 同原版 | 实测一致 | infinite locked/retry on/off |
| 棍势 | _gunshi_ 成功发 Ctrl+F11。按钮仅棍势，热键即使棍势改名失败仍设血量 | 同原版 | 实测一致 | staff locked button/hotkey、compatibility.json |
| 加速 | 仅 F5 按松，事件 +116、-116 | 同原版 | 实测一致 | raw/*-main-actions.txt、*-burst.json |
| 血量 | 空或超限提示，0 和等于上限可执行。先当前值再上限，各成功一步发一次 Ctrl+F10 | 同原版 | 实测一致 | health equal/zero、health first/second fails |
| 正常退出 | 恢复攻击、上限、四灾、无限血七个标记，保留棍势。双写热键和程序状态 | 同原版 | 实测一致 | raw/*-main-*、*-shortcuts-api.log |
| 命名配置与常用值 | 命名七值，支持取消、覆盖、切换、删除，血量和快捷键单记。八项可增删 | 相同，另实点七个业务控件匹配前 40 条事件 | 实测一致 | old/new.json、xmake-test.log、raw/candidate-buttons-* |
| 窗口与单实例 | 当前标题重复启动提示并退出，不恢复最小化首实例。首窗设为历史标题后可恢复 | 同样作为第二实例。Slint 自身重复启动、最小化和关闭通过 | 已测一致 | foreground.log、xmake-test.log、zip-gui.log |
| 界面、键盘和输入法 | 原生 Win32，未做同一套 Slint 像素和拼音用例 | 四页四档与上版 Slint 相同。Tab、Enter、Esc、方向、选区、输入法通过 | Slint 回归通过，未主张跨框架像素等价 | page*.png、zip-gui/、ime.log、selection.png |

## 4. 专项补测

### 4.1 开启期间的实际编辑

原版 reference/main.cpp:1100–1146 向 ComboBox 发送 EM_SETREADONLY。实测时先开启对应开关，找到内部 Edit，检查 ES_READONLY 并全选后投递 WM_CHAR。Slint 通过点击、End、退格和数字键输入。下拉实际打开后用上下键和回车，增删通过控件命令执行。另有八编辑器真实 Slint 点击测试。这里没有把 WM_SETTEXT 绕过输入校验当成手动输入证据。

| 功能或测试场景 | reference 原版表现 | 当前版本表现 | 一致性结论 | 证据位置 |
|---|---|---|---|---|
| 开启攻击和最大生命 | 内层均非只读，输入 831、832，下拉上移到 108000 再返回 | 输入与选择结果相同 | 实测一致 | edit.log、*-enabled.json |
| 开启四灾 | 内层均非只读，可输入 833–836。下拉上移到 129，再返回自定义值 | 四项均相同 | 实测一致 | 同上 |
| 增删、再触发 | 六项列表各增一再减一，删除清空文本。开启中编辑不即时改标记，关闭后可输入 921–926，改回 831–836 再开启时生效 | 同原版，含退出共 79 条事件 | 实测一致 | *-enabled-actions.txt、verify.log |

### 4.2 弹窗与快捷键

每次在隔离副本设置攻击力为 F15，先检查系统注册状态和前台进程，再合成 F15。普通提示通过尝试保存“默认”打开，错误通过只读 INI 保存新名称打开，覆盖和删除使用已保存名称并取消。独立桌面另向主窗投递 WM_HOTKEY，排除映射差异。两种测试均不向游戏转发按键。

| 功能或测试场景 | reference 原版表现 | 当前版本表现 | 一致性结论 | 证据位置 |
|---|---|---|---|---|
| 普通提示、写入错误 | F15 已注册，标记变成 _atkBase_172，随后 +17、+112、-112、-17。弹窗仍在 | 已注册，标记不变，事件为空 | **实测差异** | *-foreground.json 中 notice、error，*-regular.json |
| 确认覆盖、确认删除 | 取消前即可切换攻击并发键，取消不撤回业务操作 | 取消前不执行 | **实测差异** | overwrite、delete，foreground.log |
| 录入、Esc 取消、录入中关闭 | 录入释放原热键，业务事件为空。退出录入后可再次触发 | 同原版 | 实测一致 | record、after-cancel、after-close，popup-final.log |
| 外部占用新键，冲突框打开 | 旧 F15 此时可由别的进程注册，未执行业务 | 旧 F15 已回滚注册，仍屏蔽业务 | **注册时点不同** | conflict、*-system-api.log |
| 关闭冲突框，重新录入 | 恢复旧 F15 注册，仍屏蔽业务 | 再次注销，仍屏蔽业务 | **注册时点不同** | retry、*-shortcuts-api.log |
| 释放占用后重试、恢复默认 | Ctrl+Shift+F15 前三次注册失败，释放后成功，默认恢复 F8。设置成功提示中直接投递攻击消息可执行 | 重试、恢复成功，设置成功提示中投递消息无事件 | 业务恢复相同，成功提示有消息处理差异 | popup-final.log、*-regular.json 的 success、retry |
| 关闭提示后 | 各自下一次触发均执行，先前已开时下一次为关闭 | 下一次执行，先前未开时下一次为开启 | 均恢复，开关相位可能不同 | *-foreground.json 中 after-* |

原版 WM_HOTKEY 只检查 g_bHotkeyProcessingBlocked，录入时设置。SlintView::perform 在 dialog 非空时返回。用 `5ac6205` 的 Slint 重建记录版，在普通提示、覆盖和删除中同样忽略攻击消息，见 `history.log`。外部冲突时原版先提示后回滚，Slint 先回滚后提示，再进入录入。观察到原版在模态消息循环中处理业务，本组未出现弹窗丢失、递归打开第二个业务警告或崩溃。未穷举嵌套弹窗。冲突和重试窗口的 F15 经过系统输入，外部冲突组合的录入还使用了原钩子转发消息和 Slint 键盘消息。

### 4.3 时序、初始化和异常

| 功能或测试场景 | reference 原版表现 | 当前版本表现 | 一致性结论 | 证据位置 |
|---|---|---|---|---|
| 系统合成 Ctrl+Shift+F15，按住 1.2 秒 | 按住时只改名，释放后才记录 Ctrl+F1，首段 1272.119 ms | 同顺序，1275.205 ms | 实测一致 | foreground.log、*-hold-* |
| 修饰键等待达到预算 | 仅测试版固定返回 Ctrl 按下，执行 1000 轮 10 ms 等待，15852.942 ms 后开始发键 | 15859.288 ms 后同序发键 | 受控实测一致，未用实体键盘持续按住 | timeout.log、*-timeout-* |
| 快速连续触发 | 无间隔投递攻击三次，再上限、无限、加速、棍势、四灾。开关依次开关开，退出前 50 条，含退出 57 条 | 逐条和状态相同 | 消息级实测一致，不代表硬件自动重复 | *-burst.json、*-burst-times.txt |
| 激活、注销和资源 | 占用原键时取消，释放后到激活才重获。按 ID 连续注销三次，退出后七组合可重注册，5 次钩子安装释放配对 | 同样重获、注销及配对，RemoveWindowSubclass 返回 1 | 正常路径实测通过 | *-shortcuts-api.log、*-regular.json |
| 首次无档、空档、缺项 | FirstRun 读取前后各查 8 个前缀。无档及空档使用初值。非首启仅有攻击 83 时，上限 360，四灾和棍势 0 | 同原版 | 实测一致 | *-timeout-api.log、*-profiles.json、old/new.json |
| 原版旧档直接改名 | 原版第一次关闭产生的完整中文档含试验甲、八组常用值、七组热键、历史状态。读回 567/232/233/79/235/236/210/238。关闭后原字节不变 | 同原版 | 实测一致 | legacy-original.ini、*-rename-b1-mini-trainer.ini、verify.log |
| UTF-16、空字段、大小写 | 将上份样本转带 BOM 的 UTF-16 并设 F15，再改名，写回逐字节相同。独立旧档忽略空 token，匹配 AbC中文 与 aBc中文，最大生命 0 恢复 360 | 同原版，F15 注册成功 | 实测一致 | *-rename-wide-*、compatibility.json、raw/*-locked-* |
| 仅旧名、两名共存 | 仅旧档时按首次值 172 启动，退出新建新档。并存时取新档 83，旧档不改 | 同原版 | 实测一致，无自动迁移 | special.log、*-profiles.json |
| 非法值与越界 | 108123 和 bad 加载时可见，执行归一为 108000、0。无效键 309 和 0 回退。启动注册冲突时血量末键复位，修饰键保留 2 | 同原版 | 实测一致 | *-invalid-*、compatibility.json |
| 只读与写入失败 | 命名保存弹错误，退出写入返回失败，原字节保留 | 同原版 | 实测一致，未模拟盘满 | *-error-*、zip-gui.log |
| 同前缀、缺失、重名和锁 | 缺棍势仍联动血量。同前缀 42 与 91 时目标冲突，退出后残留 91。目标已存在和他进程持锁各失败一次，解锁重试成功 | 同原版，文件原内容保留 | 实测一致，不保证枚举顺序 | compatibility.json、raw/*-locked-actions.txt |
| 血量两步分别失败 | 第一步 !169 时仅 360 后发 Ctrl+F10。第二步 !360 时仅 169 后发，最后标记可能不是上限 | 同样两条分支 | 实测一致 | *-branches.json 的 health first/second fails |
| 业务后强退重启 | 攻击 91 残留，缺失标记补建。另在攻击开启且录入时强退，172 残留，重启可重新注册，正常关闭恢复 | 同原版 | 实测一致，无异常退出清理保证 | compatibility.json、history.log、*-killed-* |
| 重复初始化同一控制器 | 原版没有相同对象接口 | 加自定义 851 并开启后再次 initialize，候选数 5→6，文本 851→172，开关和 851 标记仍在。此时 shutdown 再开新对象读到 6 项 | **接口风险实测**，正式启动未走此路径 | core.log、tools/repeat.cpp |
| 默认配置与显示 | 开攻击后选默认，原复选框显示已关闭，内部仍开，下次操作关闭 | 显示仍开，下一次同样关闭 | 已知外观差异，业务相同 | *-history-default.png、history.log |
| 特殊预设 | 火 79 可加，99 受保护。攻击 0 提示成功，列表仍为 4 项 | 同原版 | 历史行为实测一致 | *-history-0/79/99.png、*-history-b1-mini-trainer.ini |

**静态检查通过**。两版保留 50 ms 通信等待、组合键内 10 ms 请求间隔、血量首步成功后追加等待与同步执行。入口先允许补建，第二轮按 FirstRun 决定。正常客户端只在 SlintView::start 初始化控制器一次。未引入生命周期机制。

**静态风险及未测边界**。配置保存中的常用值、快捷键、退出状态存在不检查返回值的路径。进程被终止不保证运行析构函数。未强制让系统 API 本身在卸钩或移除子类时失败，未本轮动态移走两轮检查之间的文件，未穷举任意损坏 INI、路径极限、权限组合、长时间运行、多个显示器或键盘布局。未接入真实游戏。

## 5. 回归、构建与复核方法

| 检查 | 本轮结果 | 证据 |
|---|---|---|
| 主回归 | 19 个顶层快照项，含 136 条按序事件。原版、当前版、docs/regression-baseline.json 与 slint-oop 两份存档均相等 | old.json、new.json、verify.log、raw/*-main-* |
| 补充分支 | 两版 22 次操作、124 条事件及全部 cases 与 slint-oop 同口径存档相等。20 个改名至 Ctrl 样本，中位数原版 59.236 ms，当前 58.160 ms。间隔断言均通过 | *-branches.json、xmake-test.log、verify.log |
| 故障 | 原版和当前版 compat 数据相等。独立锁定流各 14 条，旧档异常流各 23 条，原始事件逐字节相同 | compatibility.json、raw-all.log、raw/ |
| 构建 | 两模式 x64 强制重编通过，空构建通过。xmake test 的 incremental 和 client 均通过，覆盖入口、控件、SVG、单改控制器和再次空构建 | config-*.log、debug.log、release.log、incremental.log、xmake-test.log、core.log |
| 正式交付 | 专项后强制重编 Release，检查机器类型 8664、正式发键入口、无记录器、静态 CRT 和系统导入集合。与 slint-oop 资源段哈希相同。ZIP 逐文件比对通过，6 个文件，无 DLL、配置或标记 | final-release.log、release-check.log、headers.txt、imports.txt、package.log、上级 package.json |
| GUI 与输入法 | 解压后再跑 GUI，四页 × 100/125/150/200% 的 16 张 PNG 与 slint-oop 逐字节相同。125% 为系统 DPI，其余为进程缩放。正式包副本中文拼音两次选词得到“中文输入”，粘贴并选区替换后保存“中文输入中文8”，剪贴板 8 种格式逐字节恢复 | zip-gui.log、zip-gui/、candidate-ZHONGWEN.png、candidate-SHURU.png、ime.log、selection.png |

不同组有重叠，不相加计算覆盖率。重编前后的 EXE 哈希分别记录在 release-check.log。主业务对照来自隔离记录版，最终交付 EXE 另用无业务触发的正式包流程验证。交付二进制为 10,643,968 字节，SHA-256 `7f7adb67930ddc17b0d1710fdffab0f7c89df90e052c522db36f7958ed45315b`。便携 ZIP 为 5,662,963 字节，SHA-256 `50c3e130f3bbac980ed68cb0b0ccd2d1189e74c3a6df187f2e3199da77f813e5`。

### 复核路径

1. 在仓库根运行 `python delivery/final-validation/evidence/tools/verify.py` 可只读复查快照、计时样本、专项断言、截图、资源段和包清单。本机交付目录含全部证据，另有 evidence.zip。文档和源码单独检出不包含被忽略的交付目录。
2. 按 README 的 xmake 命令编译并运行 `xmake test`。先退出所有小风灵实例，各轮保持串行。原始输出在 build 下，请勿把已有交付目录当成测试目录。需要重新打包时选择新目录。
3. `tools/` 留存本轮临时脚本。专项复跑使用另一个本地副本，保留 Git 对象 5ac6205，在该副本创建空的 build/final 和 delivery/final-validation/evidence，复制工具到 build/final。按 `python tests/desktop.py --run build/final/run.py 记录名 build/final/脚本.py 参数` 运行。先执行 `probes.py prepare` 生成旧档、两份临时记录版及路径，再依次执行 `probes.py wait`、`special.py profiles burst editors`、`popups.py regular shortcut`、`core.py`、`history.py`。名称和目录以各日志首行及 tools/run.py 为准。API 日志的 write 行最后一位代表调用返回值，中文键名在窄字符日志可能截断，写回以原始 INI 为准。
4. foreground.py 与 ime_check.py 使用交互桌面，命令见 foreground.log 与 ime.log。仅在无人操作键鼠、没有游戏及其他实例、剪贴板可安全备份时运行。前者仅接受通过拦截检查的测试程序，后者用正式包副本。原版和当前版的旧标题匹配在交互桌面前台句柄均吻合，独立桌面日志中的 False 只说明该桌面没有获得用户前台。
5. 调试中 `special.log` 的旧消息框按钮 ID 假设失败，按既有测试方式关闭普通消息框后 `edit.log` 通过。`popups.log` 过早读取旧录入窗口，`popups2.log` 把 Retry 当作普通提示答复。改为等待旧窗口销毁并在 Slint Retry 按回车，`popup-final.log` 通过。保留初次日志，未修改已有断言。special.log 中在失败前已完成配置与连续触发的比较，另由 verify.py 复核。raw-all.log 将初次 raw.log 的同名窗口样本按临时目录分别归档。

## 6. 待人工确认的问题清单

优先级和发布影响为建议，不代替本人签认。下列业务行为均未修改。

| 编号及复现条件 | 原版 / 当前版和影响 | 优先级及发布影响 | 建议 |
|---|---|---|---|
| A1 开启普通、错误或确认框，再按攻击热键 | 原版改标记并发键，当前版忽略，下一次开关方向可能相反。设置成功提示的消息级观察相同 | P1，阻断无差异签认 | 本人决定保留弹窗屏蔽还是追随原版，决定前不放行 |
| A2 外部占用新键，确认录入再关闭冲突框 | 旧键在原版提示后恢复，当前在提示前恢复、重新录入时释放。两版均不执行，其他程序可抢占的时间不同 | P2，需确认接受 | 与 A1 一起确认注册策略 |
| A3 仅复制旧名，或保留两个文件 | 改名后的两版只加载新档，未改名时表现为首次运行。旧文件仍在 | P1，升级说明必需 | 提供手动复制改名说明，不自动覆盖或合并。确认是否需后续迁移 |
| A4 前台不是游戏时触发、或一直按修饰键 | 两版均向前台发键。同步等待可能超过名义 10 秒，达到预算后仍会继续 | P1，实机验收前不得认定安全联动 | 明示风险，实机检查焦点、收键和长按体验，另议是否改变时序 |
| A5 四灾缺项、血量一步失败、撞名、锁定或强退 | 两版可留部分结果、残留文件或未恢复数值，重启不会统一清理重复前缀 | P1，实机前确认恢复方法 | 独立备份，确认 MOD 对中间态和残留的反应。暂不加回滚 |
| A6 只读 INI，保存常用值、热键或退出 | 两版命名配置有错误提示，其余路径可能静默失败，重启丢改动 | P2，可写目录前提下可体验 | 明示可写目录，另议失败反馈 |
| A7 火 79 与 99、攻击 0、启动冲突、空字段 | 两版均可能出现默认项可重复、成功未入库、血量保留旧修饰键或空项跳过 | P2，历史兼容行为 | 保留旧格式和解释，另行确认修正意愿 |
| A8 开攻击再选默认 | 原版外观复位，当前显示真实开关，内部状态相同。开启中改值均待重开生效 | P2，已知界面差异 | 确认显示和编辑体验，不改开关逻辑 |
| A9 最小化再启动第二实例 | 两版当前标题均只提示，只有历史标题才恢复窗口 | P3，非新增阻断 | 维持互斥和标题匹配，扩展前另行确认 |
| A10 同一控制器初始化两次再退出 | 原版无此接口，当前可能重复常用值并持久化，界面数值和活动标记不符 | P3，常规启动未复现 | 继续一次初始化，若将来复用再定义重置契约 |
| A11 棍势热键、极端异常及真实联动 | 两版热键会继续设血量，按钮不会。未验证游戏端的效果、资源耗尽和长时运行 | P1，真实联动待签认 | 在本人受控环境验收，保留证据边界 |

## 7. 最终结论

1. 核心事件与状态回归一致，弹窗、注册时点及已知显示差异使“全部已测场景完全一致”不成立。
2. 本轮只改变获准的文件名称及引用，未发现另行引入的业务变化。确认框行为在改名前 Slint 已可复现。
3. 当前运行、构建、测试和打包命名已统一。必须共享的系统名称和历史档案已保留。
4. 已测原版真实格式档和 UTF-16 样本改名后兼容，无自动迁移保证，未验证所有个人档。
5. 架构、依赖、Slint 和 LarkSDK 源码、UI 风格、历史测试预期未改。未新增正式测试入口或运行时逻辑。
6. 可进入本人最终体验和发布评审。A1、A2 的行为取舍与真实联动尚待确认，不建议直接发布。
7. 请本人在备份后确认实际 MOD 路径、七项功能的标记识别与游戏收键、棍势按钮和热键差别、血量连续两次 Ctrl+F10、四灾顺序、快速切换及长按、前台焦点、退出恢复和重启。不要在无关应用前台触发。未代为安装、推送或发布。
