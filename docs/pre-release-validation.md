# 小风灵 0.4.0 发布前修复与桌面验收

2026-12-28 · Windows 10.0.26200 x64 · 系统 DPI 120 · VS 2019 · C++20 · Slint 1.19.1

本轮处理上次清单 A1、A2、A10。桌面结果仅覆盖下列样本，游戏收键、MOD 联动和个人体验待本人验收。没有在游戏目录安装、操作个人配置、提交、推送或发布。

## 1. 起点和验证方式

- 现场 HEAD 为 `81e575117eeec4910ab78843a82b7d3d71dfe5d0`，master 与本地 origin/master 引用一致，初始 `git status --short` 为空。旧报告提及的未提交改名和验收在当前仓库已由 `1744b98`、`3e58d8e`、`81e5751` 保存。此次差异见 `changes.patch`，另新增本报告。未改 reference、INI 格式、依赖、图标、打包脚本或历史快照。
- 证据路径默认相对于 `delivery/pre-release/evidence/`。初始清单见 `initial.json`。已核对 docs/final-validation.md 和交付版报告哈希相同，并复查原始问题清单、foreground.log、注册日志、core.log。修复前重新编译两版并运行，存于 `before/`。本轮 `reference-` 代表 Win32 原版，`candidate-` 代表 Slint。临时副本中的原版 GBK 源仅转码编译。
- 两版共用单实例锁，依次在隔离目录启动。交互桌面在核对进程、前台窗口和修饰键后，用 Windows 系统合成输入触发真实 RegisterHotKey 与 WM_HOTKEY。另一进程实际尝试注册旧键，判断系统占用。没有用直接投递 WM_HOTKEY 代替这项验证。系统合成输入未覆盖实体键盘驱动或游戏端。
- 业务记录版使用 tests/trace.h 拦截发出的 keybd_event，实际改名并记录按松顺序、时间，life.h 记录系统调用。独立桌面另测直接消息、界面、INI 与文件故障。交付 EXE 的交互验证使用解压副本，不带记录器，不向游戏执行功能。

## 2. 原版行为、根因和修复

### A1　弹窗期间的全局热键

原版 `reference/main.cpp` 1457–1471、1956–1968、3497–3528 在录入时注销并屏蔽热键，退出时恢复。普通 MessageBox 的模态循环仍可向主窗分发 WM_HOTKEY。Slint 的 `SlintView::bridge` 已接收该消息，但 `perform` 对所有弹窗都直接返回，造成开关相位相反。

`src/view.cpp` 的 `perform` 仅允许全局热键穿过普通提示和确认。录入与重试仍阻止所有业务调用，普通按钮仍受模态限制。沿用原来的同步执行和 `syncValues/syncKeys`，没有补发或第二条业务分发路径。没有关闭原弹窗、切换前台窗口或引入新的消息循环。

| 场景 | 原版 | 修复前 Slint | 修复后 Slint |
|---|---|---|---|
| 保存默认值提示、只读配置错误、覆盖确认、删除确认 | F15 开启攻击，弹窗仍在 | 已注册但无事件 | 每次均开启，弹窗仍在 |
| 关闭提示或取消确认，再按 F15 | 关闭攻击 | 此时才开启攻击 | 关闭攻击 |
| 录入和冲突重试 | 无业务事件 | 无业务事件 | 无业务事件 |
| 成功换键后的提示 | 新键生效 | 消息级验证无响应 | 系统 F16 开启，提示关闭后 F16 关闭 |

每次开启均为 `_atkBase_172, +17, +112, -112, -17`，关闭首项改为 `_atkBase_-1`。对照 `before/foreground.log`、`foreground-final.log`、`*-foreground.json`、`before/popups.log`、`popup-verified.log` 和 `retry-final.log`。两版逐步比较弹窗存续、标记和事件，已测路径没有重复触发、丢事件、死锁或取消后状态回滚。

**嵌套警告。** 原版 1363–1373、7374–7393、7425–7436 中，血量和棍势热键可再弹血量警告。原版实测两次 F16 产生两个独立提示。只覆盖原消息会丢失确认上下文。Slint 在 `SlintView::perform/answer` 逐层存取警告，`src/trainer-ui.slint` 的 Trainer 和 `src/controls.slint` 的 Prompt 沿用同一布局，临时显示警告并保留确认选择。只在警告状态变化时更新弹窗内按钮的键盘焦点，避免“取消”隐藏后回车无效，也避免影响后续成功提示。

`nested-verified.log` 和 `*-nested-*.png` 记录删除确认中连续两次 F16、警告中 F15 执行一次、逐层返回、默认取消保留配置和主动删除。原版警告关闭后前台曾回到禁用的主窗，测试按原生句柄检查剩余提示、默认 ID 7，并显式发送否或是。Slint 用实际方向键、Esc、Enter，关闭成功提示后也能回主窗。两版的业务结果和提示层数一致，未认定原生焦点流转或每次按键完全相同。

### A2　外部冲突、重新录入与恢复

原版 1512–1653 先检查无效、MOD 保留键与功能间冲突。1707–1855 对实际换键先注销旧项、清残留、尝试注册三次，失败时等提示关闭才尝试恢复原组合。提示是否还在会影响其他程序能否取得旧键。旧 Slint 在 `HotkeyManager::confirmKey` 返回前恢复，`beginCapture` 重开录入时又全部注销。

| 阶段 | 原版和修复后 | 修复前 Slint |
|---|---|---|
| 首次进入录入 | 释放原组合，屏蔽业务 | 相同 |
| 外部占用 F16，三次注册均失败，冲突提示仍开 | 其他程序能取得旧 F15 | 旧 F15 已被收回 |
| 关闭提示，重新录入 | 仅尝试恢复该 F15，仍屏蔽业务 | F15 再次被释放 |
| Esc 或关闭录入 | 重注册全部，旧组合可用时恢复 | 正常取消可恢复 |
| 对方释放 F16 后改键成功 | F15 可被占用，F16 触发 | 换键可成功，成功提示中仍吞热键 |

`src/hotkeys.h/.cpp` 的 `restoreOnRetry` 仅在系统注册失败后记录动作，`src/view.cpp` 的 `record/answer` 区分首次录入与重试。重试不再无条件注销，下一次换键前先释放已恢复项，避免同 ID 残留或用旧成功标记误判。结束录入清掉待处理热键。成功或取消仍走既有全部注册流程。若旧键也被别人占用，不能抢回，释放后由窗口重新激活恢复。

本轮还复现了连续冲突中的误报。先按已恢复的 F15，再按仍被占用的 F16，窗口可能依次只收到两次松键。旧 `captureKey` 在末键非空时丢弃第二次松键，确认时沿用 F15 并显示成功。见 `retry-key.log`、`retry-key-api.log`。现在按虚拟键记录本次录入收到的按下，只补记未配对的松键。已有按下的键交错松开不覆盖后录入的键。

`retry-final.log` 与 `*-retries-api.log` 中两版各两轮、每轮连续两次冲突，外部占用导致各 12 次失败，6 次装钩和卸钩配对。第一轮取消，第二轮释放后注册成功。逐项检查成功注册与注销，退出无未配对项，旧新两键均可重新注册。原版录入确认及取消使用原钩子转发消息，避免系统回车同时落入下一提示，F15/F16 经系统输入。Slint 本组均用系统键。**就已测注册时点和业务结果而言，A2 达到功能等价。** 没有要求两版内部调用次数相同。

### A10　同一控制器重复初始化

原版没有相同的对象接口。正式入口 `SlintView::start` 只初始化一次，随后才 `attach` 和 `bind`。旧 `TrainerController::initialize` 每次重读文本和热键，`ConfigStore::loadNumbers` 会追加常用值，开关和活动标记却未重置，关闭后重复项还会落盘。

`src/trainer.h` 和 `src/controller.cpp` 在首次成功后记录完成状态。同一实例再调用直接返回成功，保留当前输入、常用值、热键和开关。文件检查失败只清除此轮读入的内存常用值，允许补齐后重试。初始化不承担显式重置，选择默认配置、关闭恢复和重开新实例仍各走原路径，不新增重置接口。

`before/core.log` 复现 5→6 项、851→172、开关仍开、标记仍为 851，新对象读回 6 项。`core.log` 中连续十次重入仍为 5 项、851、已开启，关闭后新对象 5 项且关闭。故意缺文件失败两次、补齐后初始化两次也只读到 5 项。

`repeat-view.log` 在已完成 attach 和 bind 的记录版窗口再初始化十次，比较八项输入及配置名、列表计数、标记、INI 字节、事件和 API 日志。七个注册均保留，未新增被记录的 API 调用。随后一次热键和一次控件命令各产生一组操作，退出后七键可重新注册。绑定逻辑位于控制器之外，结合调用路径和分发结果检查，未直接统计 Slint 内部回调对象。

## 3. 专项和原有回归

`xmake test` 实际执行两项，incremental 和 client 均通过，失败 0，耗时 70.594 秒。旧快照与分支断言保留。新增 `tests/compatibility.py::modal_hotkeys`、`tests/slint-test.h` 的记录版专用 WM_APP+4，以及 `tests/gui.py::interactions` 内的冲突占用、连续松键和交错松键检查。前一阶段记录的 A1、A2 差异现在以原版结果为判据，原预期和修复前证据仍可复查。

| 验证范围 | 本轮执行结果 | 证据 |
|---|---|---|
| 七项业务、标记和快照 | 攻击力、最大生命、四灾、无限血、棍势、加速和血量。19 个顶层项、136 条事件与原版、docs/regression-baseline.json 和 slint-oop 归档一致。实点七个业务控件匹配前 40 条事件 | xmake-test.log、old.json、new.json、raw/ |
| 边界、故障与时序 | 两版 22 次操作、124 条事件一致，间隔断言通过。锁定 14 条和异常旧档 23 条原始事件分别相等。覆盖缺失、重复前缀、目标已存在、锁定重试、部分改名、血量分步失败、只读和异常退出 | *-branches.json、compatibility.json、raw.log、raw/ |
| 八编辑器及开启中编辑 | 八项输入、下拉、增删、长度和数字过滤通过。开启攻击、上限和四灾时，六项输入 831–836，增删选择未即时改变标记，重新开启生效。两版含退出 79 条事件一致 | xmake-test.log、special.log、*-enabled.json |
| 配置兼容 | 从 5ac6205 编译改名前原版生成旧档。旧中文档和 UTF-16 样本复制改名后写回字节不变。仅旧名、两名共存、空档、缺项及非法值的结果一致 | probes-final.log、legacy-original.ini、*-profiles.json、verify.log |
| 热键与导航 | 七键录入、重启、复位、保留键和功能间冲突、激活恢复、Alt、数字区、Tab、方向键、Enter、Esc、关闭录入均通过 | xmake-test.log、popup-verified.log、*-shortcuts-api.log |
| 连发和修饰键 | 八次连续消息，退出前 50 条、含退出 57 条事件与历史归档一致。系统 Ctrl+Shift+F15 保持 1.2 秒，按住时只改名，首段原版 1264.098 ms、Slint 1269.396 ms。仅记录版固定 Ctrl 按下，1000 次轮询后分别约 15.84、15.85 秒继续发键 | *-burst.json、foreground-final.log、timeout.log |
| 强退和重启 | 攻击 91 强退残留，重启补建缺失项。攻击 172 开启且录入中强退，重启可注册、正常关闭恢复。原版历史特殊值和默认配置显示差别保留 | compatibility.json、history.log、*-killed-* |

**异常记录与复跑。** `burst-first/` 中原版 57 个计时点但动作文件仅 56 行，缺 +123。原测试在写入期间每 5 ms 读文件，记录器分别独占打开两个文件，打开失败未记录错误码。改为等待后再读、加验 50 个退出前事件与时间戳数量，双版最终文件均为 57 行且与历史归档逐字节相同。初次缺行与并发读写相符，未证明具体系统错误。未改变业务时序和预期。

其余中间日志一并保留。首次前台采样因瞬时文件占用重试读取。原版嵌套窗口测试由当前前台句柄改成跟踪各层句柄，原版录入回车改用钩子转发。Slint 中途曾出现隐藏按钮导致警告无法关闭、普通确认完成后成功提示失去键盘响应、连续松键误报成功，均在最终记录版重新验证。判定以 `nested-verified.log`、`retry-final.log`、`foreground-final.log`、`popup-verified.log` 和 `verify.log` 为准。

## 4. 构建与交付复验

xmake 3.1.3，Windows x64，沿用 MT 和静态 Slint、Winit、Software Renderer。按 `xmake f -y -p windows -a x64 -m <模式> --vs=2019 -o build/slint` 配置，分别 `xmake -r -y`，回归后再强制重编 Release。首次沙箱无法写入 xmake 检测缓存，使用现有工具链和可写缓存后通过。见 config-*.log、debug.log、release.log、binaries-tested.json、final-release.log。

| 文件 | 字节 | SHA-256 |
|---|---:|---|
| build/slint/windows/x64/debug/b1-mini-trainer.exe | 18,191,360 | `7602497fdb1197f700d8fd51bc739483fcd12feeda0277265d7a64535e2be70a` |
| 运行 xmake test 时的 Release | 10,647,552 | `185856f26cda18c3f7883c7c2afa0ce83e0588507aa60b8e3ed2437b5f83a39c` |
| 最终重编并交付的 Release EXE | 10,647,552 | `c3ee1c80ce93d01254c3ca5b935feb59e02c0924c2cd9755c7f6d625380ad73d` |
| 便携 ZIP | 5,664,351 | `08f7cb1ddf925b616d0e8c7dce0c7039557561fb05f0ae6b4680fa95f1e7000b` |

- 正式包经 `scripts/package-slint.py delivery/pre-release` 生成。PE 机器类型 8664，导入集合与原静态方案相同，存在正式发键入口，不含记录器动作文件标识。ZIP 六个文件逐一比对，包括 EXE、体验说明和四份许可或声明，无 DLL、INI 或运行标记。解压 EXE 与最终重编产物逐字节一致。见 headers.txt、imports.txt、package.log、release-check.log 和上级 package.json。
- 与上一交付的原始 .rsrc 哈希不同，首次核验见 verify-raw-rsrc.log。资源段 RVA 从 0x9e3000 变为 0x9e4000，原始差异仅六个资源数据地址各一字节。解析 PE 资源目录后，四个图标、图标组、版本资源的 ID、语言、大小和各项 SHA-256 相同。仅将六处数据地址换算为段内偏移，整个资源段逐字节相同。详见 verify.log。
- 最终解压副本通过启动、窗口移动、最小化、单实例、重启、七键设置与恢复、只读提示及关闭。四页 × 100%、125%、150%、200% 共 16 张 PNG 与上一交付及本轮回归逐字节一致，125% 为系统 DPI，其余是进程缩放。见 zip-gui.log 和 zip-gui/。
- 交付 EXE 副本用中文输入法实际选词两次，得到“中文输入”，复制、粘贴并选区替换后保存“中文输入中文8”。四种剪贴板格式全部按字节恢复。见 ime.log、candidate-ZHONGWEN.png、candidate-SHURU.png、selection.png。
- `verify.log` 复核上阶段 delivery/final-validation 的 344 个文件与 reference 未变。可在仓库根执行 `python -X utf8 delivery/pre-release/evidence/tools/verify.py` 只读复核，需保留本机两期交付目录和历史归档。evidence.zip 含日志、原始样本、截图、补测工具和本轮源码测试差异。重跑专项时使用独立副本，见 tools/run.py、suite.py 和各日志首行。前台脚本仅用于无人操作、无游戏和其他实例的受控桌面。

## 5. 保留问题和本人实机清单

**正式客户端会向当前前台程序发键，弹窗打开时也可能触发。** 未改历史发送等待、前台判断、文件约定、命名配置和自动恢复策略。旧清单其余项继续保留。旧档需手动复制改名，部分配置写入失败可能静默。四灾部分成功、血量分步失败、同前缀重复和强退可能残留标记。开启中选默认配置的显示差异、火 79/99、攻击 0、启动冲突回退和历史标题行为均未扩展修改。

1. 退出其他实例，备份现有程序、配置和标记，确认 MOD 使用的目录和权限。先在独立可写目录检查个人旧配置副本、八个编辑器、中文输入和重启。
2. 在本人控制的游戏前台逐项检查攻击、最大生命、四灾、无限血、棍势、加速、血量的标记识别和真实收键。特别核对棍势按钮与热键差别、血量两次 Ctrl+F10 和四灾顺序。
3. 复核四类弹窗中触发与关闭后的开关方向，确认和取消、嵌套警告、连续冲突、Esc 取消、最终换键和重启。检查快速切换、长按修饰键、游戏焦点变化及响应体验。
4. 检查正常退出恢复、异常后重启和残留标记处理。异常场景使用可还原的副本。未验证实际 MOD、实体键盘自动重复、所有输入法或布局、磁盘写满、系统卸钩失败、长时压力、不同权限级别及多显示器。未验证 Debug 的独立交互。

## 6. 实际路径

- 客户端 `D:\Workspace\b1-mini-trainer\delivery\pre-release\b1-mini-trainer-x64\b1-mini-trainer.exe`
- 便携包 `D:\Workspace\b1-mini-trainer\delivery\pre-release\b1-mini-trainer-x64.zip`
- 原始证据 `D:\Workspace\b1-mini-trainer\delivery\pre-release\evidence.zip`
- 校验清单 `D:\Workspace\b1-mini-trainer\delivery\pre-release\SHA256SUMS.txt`
- 体验说明 `D:\Workspace\b1-mini-trainer\delivery\pre-release\验收说明.md`
- 报告 `D:\Workspace\b1-mini-trainer\docs\pre-release-validation.md`，交付目录另附同名副本。

本轮到交付本人体验为止。没有开展正式发布，等待本人审核与实机结论。
