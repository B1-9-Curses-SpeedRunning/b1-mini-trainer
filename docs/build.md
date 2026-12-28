# 小风灵 Windows x64 开发与发布指南

本文从干净的源码目录开始，所有命令在仓库根目录的 PowerShell 中运行。只下载客户端请看 [README](../README.md)。需要判断某个行为是否与原版一致，请查[维护与兼容性记录](maintenance.md)。

| 目标 | 从哪里开始 | 完成标准 |
| --- | --- | --- |
| 第一次编译 | 第 1、2 节 | Release EXE 的产品名、版本、架构正确 |
| 定位自动测试失败 | 第 4、5 节 | 找到最早失败的脚本和断言，区分构建、数据和桌面环境 |
| 制作本地便携包 | 第 6 节 | 完整测试通过，ZIP 内六个文件与校验值一致 |
| 发布新版本 | 第 7、8 节 | 授权已确认，标签匹配，正式 Release 页能下载并校验两个附件 |

## 1. 准备环境

| 工具 | 设置与用途 |
| --- | --- |
| Windows x64 / Visual Studio | 安装“使用 C++ 的桌面开发”，勾选 MSVC x64 和 Windows SDK。C++20 编译、链接、资源编译都使用该工具链。本机验证为 VS 2019 v142、MSVC 19.29、SDK 10.0.22621.0 |
| [xmake](https://xmake.io/guide/quick-start.html) | 按官方 Windows 指南安装 3.1.3，重新打开 PowerShell 确保 PATH 生效。该版为本机和 CI 基准，未确定更低版本的兼容性 |
| CMake、Rust、Cargo | 构建 Slint 静态库。CMake ≥ 3.21、Rust ≥ 1.95，Rust 主机应为 `x86_64-pc-windows-msvc`。本机验证为 CMake 4.5.2、Rust/Cargo 1.101.0 |
| Python x64 | 使用能由 `python` 调用的 Python 3.11。GUI 测试依赖 Pillow 12.2.0，独立性能脚本另需 psutil。打包使用标准库、xmake 与 Windows PowerShell |

先检查正在使用的解释器和工具版本。若提示缺少 PIL，在该解释器环境安装与 [CI](../.github/actions/windows/action.yml) 相同的 Pillow。不要给测试使用的 Python 开启优化模式，脚本使用断言验证业务结果。

```powershell
xmake --version | Select-Object -First 1
cmake --version | Select-Object -First 1
rustc -vV
cargo --version
python -c "import sys, struct, PIL; print(sys.executable, sys.version, struct.calcsize('P') * 8, PIL.__version__); assert struct.calcsize('P') == 8 and not sys.flags.optimize"
```

`cl.exe` 无需预先出现在通用 PowerShell 的 PATH 中。配置输出会列出 xmake 实际检测到的 Visual Studio 和编译器架构。临时回归工程也独立检测本机工具链。

## 2. 编译与核对版本

**Debug** 用于调试应用代码。两种模式共用优化过的 Slint 运行库和 MT 静态 CRT。

```powershell
xmake f -y -p windows -a x64 -m debug -o build/slint
xmake build
```

**Release** 是回归与打包的基准。首次只做正式构建时直接运行这一组，无需先编译 Debug。

```powershell
xmake f -y -p windows -a x64 -m release -o build/slint
xmake build
```

每条命令成功后再执行下一条。xmake 会记住当前配置。从 Debug 切回 Release 应重新执行上面的配置和构建，避免将旧 Release 文件误作当前产物。打包脚本读取固定的 `build/slint` 路径。

```powershell
$exe = Get-Item -LiteralPath build/slint/windows/x64/release/b1-mini-trainer.exe
$exe.VersionInfo | Format-List ProductName,ProductVersion,FileVersion,OriginalFilename
Get-FileHash -Algorithm SHA256 -LiteralPath $exe.FullName
```

应显示“小风灵”和原始文件名 `b1-mini-trainer.exe`。产品版本与 [xmake.lua](../xmake.lua) 中的 `set_version("主.次.修订")` 一致，文件版本在末尾追加 `.0`。重新链接可能改变哈希。校验交付文件时，应比较同一次构建的原件、解压副本和对应的清单。

xmake 根据[版本模板](../src/version.h.in)生成 `build/slint/generated/version.h`，供 Windows 资源和 C++ 共用。客户端将版本传给 Slint 窗口和侧栏，“关于”页也使用同一个值。测试和打包脚本通过 xmake 查询项目版本。原版对照窗口与历史更新日志保留各自的版本。

## 3. 依赖、生成文件与源码入口

首次配置需要 xmake 包仓库、GitHub 和 Cargo 源。项目不依赖旧的原型目录或本机 Slint SDK。构建分三层，排错时先确定失败发生在哪一层。

1. **运行库和编译器**　[项目包定义](../thirdparty/slint/xmake.lua)分别校验 Slint 1.19.1 源码、Corrosion 0.6.1 和同版 Windows AMD64 编译器归档的 SHA-256。编译器用 `--version` 核对版本。CMake 调用 Cargo，使用上游锁文件、静态 CRT、体积优化与 LTO。只启用 Winit、软件渲染及无障碍支持等所需组件，关闭解释器、Skia 和 FemtoVG。静态库 `slint_cpp.lib` 仅参与链接。
2. **界面生成**　[slint.cpp 规则](../rules/slint.lua)将 [trainer-ui.slint](../src/trainer-ui.slint) 编译为 `trainer-ui.h`，使用 Fluent 风格。生成头与 `.d` 文件位于 `build/slint/.gens/b1-mini-trainer/windows/x64/<模式>/`。规则跟踪 [controls.slint](../src/controls.slint)、嵌入资源、编译器与规则自身。增量测试在临时副本中嵌入 SVG，检查资源变化能否触发重新生成。
3. **Windows 应用**　[根构建文件](../xmake.lua)编译 C++20 与 [RC](../src/b1-mini-trainer.rc)。RC 将版本和 [logo.ico](../src/logo.ico) 嵌入 EXE。启动时 [view.cpp](../src/view.cpp) 从同一图标资源读取 48×48 像素图像，供 Slint 窗口和侧栏共用，任务切换的大图标也来自该资源。更换客户端图标只需更新 `src/logo.ico`，保留 48×48 的 32 位彩色帧。部署时无需另拷图片、生成头、LIB 或编译器。

| 要查的功能 | 先看这里 |
| --- | --- |
| 数据目录、互斥体、启动错误 | [main.cpp](../src/main.cpp) |
| Slint 回调、窗口消息、弹窗与录入状态 | [view.cpp](../src/view.cpp)、[hotkeys.cpp](../src/hotkeys.cpp) |
| 默认参数、编辑和执行规则 | [trainer.h](../src/trainer.h)、[controller.cpp](../src/controller.cpp) |
| 标记改名、等待与模拟按键 | [backend.cpp](../src/backend.cpp) |
| 旧配置恢复、常用值、命名配置 | [config.cpp](../src/config.cpp) |
| 使用说明、原版作者和版本 | [help.cpp](../src/help.cpp)、[体验说明](../scripts/体验说明.txt) |

## 4. 运行回归，理解测试输出

先退出所有版本的小风灵，保持 Windows 桌面解锁。测试会创建窗口、注册快捷键并读取窗口像素，运行时避免操作键鼠、切换桌面或启动其他实例。普通测试不依赖实际游戏、MOD 或个人 INI。

```powershell
xmake test
```

预期报告包含 `b1-mini-trainer/incremental` 和 `b1-mini-trainer/client` 两项，均通过且失败数为 0。两项可能并行输出。client 内部按顺序执行各版程序，避免争用同一个互斥体。

| 测试入口 | 实际验证 | 出错时先看 |
| --- | --- | --- |
| [incremental.py](../tests/incremental.py) | 在路径含空格的副本中依次修改导入控件、SVG、入口、控制器和项目版本，另查两次无改动构建 | 编译器调用次数、view.cpp 是否重编、生成头哈希、EXE 版本 |
| [regression.py](../tests/regression.py) | 在副本中将原版 GBK 源码转成 UTF-8，使用 [reference.lua](../tests/reference.lua) 和当前 xmake 配置分别构建两份记录程序 | `build/old.json`、`build/new.json`、[固定基准](regression-baseline.json)三方比较 |
| [branches.py](../tests/branches.py) | 开关失败重试、血量分步、计时、启动失败和单实例 | `build/tests/reference-branches.json`、`candidate-branches.json` 中的 cases 和 gapsMs |
| [compatibility.py](../tests/compatibility.py) | 复用两份记录程序，检查异常旧档、强退、文件锁定、弹窗、七项按钮和八个编辑器 | `build/tests/compatibility.json`、脚本报错行和相应截图 |
| [gui.py](../tests/gui.py) | 隔离复制正式 EXE，检查页面、缩放、快捷键注册、配置、只读提示和窗口生命周期 | `build/tests/page*.png`、冲突或错误截图、实际 DPI 与窗口尺寸 |

记录版通过 [trace.h](../tests/trace.h) 拦截业务按键并记录真实改名结果，Slint 记录版额外启用 [测试消息](../tests/slint-test.h)。若记录标识缺失或发现未拦截的发键入口，脚本会拒绝启动对应测试程序。不要分发临时目录里的同名 EXE。

主快照用中文配置名。在系统代码页 936 下从默认 ANSI 行为开始，在其他代码页下预置空 UTF-16 INI，原版与重构版使用相同输入和断言。成功后可独立复核，当前应输出 `19 136`。

```powershell
python -c "import json,pathlib; d=[json.loads(pathlib.Path(p).read_text('utf8')) for p in ('docs/regression-baseline.json','build/old.json','build/new.json')]; assert d[0]==d[1]==d[2]; print(len(d[0]),len(d[0]['actions']))"
```

[输入法测试](../tests/ime.py)涉及真实输入和剪贴板，[性能测试](../tests/performance.py)可由 [desktop.py](../tests/desktop.py) 在独立桌面测量。两者均为单独专项。性能测试中的 final 读取默认 `delivery/` 下唯一的新版 ZIP，历史比较名需要另备旧包。CI 不依赖这些归档。

## 5. 构建和测试失败时

| 最早出现的现象 | 先检查什么 |
| --- | --- |
| 配置找不到 C++ 编译器或 RC | 核对 VS 的 x64 工具、Windows SDK 组件及配置输出，确认平台为 windows、架构为 x64 |
| 首次安装 Slint 失败，已有缓存的机器却成功 | 区分上游归档获取、SHA-256、Cargo 获取和静态链接错误。检查 Rust 主机和版本、网络及 CMake 日志。校验值不符要先核对上游来源，保留校验 |
| 增量测试出现多余重编或应变未变 | 检查具体失败阶段以及临时副本的 `trainer-ui.h.d`。确认修改的是入口所引用的文件，排查绝对路径和空格解析 |
| 主快照不同 | 先比较 old 与 new，再看双方和固定基准的差异。两版同时偏离时先查编码、目录和测试输入。单版偏离时沿首个不同的字段或事件查对应控制器分支。不要用失败输出覆盖基准 |
| 找不到窗口、注册失败、截图黑屏或尺寸不符 | 查残留实例、桌面会话、权限、全局快捷键占用、DPI 和可用屏幕尺寸。核对异常发生在启动、激活、GDI 采样还是最大化。一次超时不足以判定 Runner 不支持 GUI |
| 本地打包拒绝输出 | 确认 Release 路径、项目版本、EXE 元数据、说明首行和许可文件。输出目录已有同名文件时改用新目录，避免误覆盖 |

## 6. 生成便携包

完整测试通过后，运行[打包脚本](../scripts/package-slint.py)。以下两种方式任选其一。第二种在独立目录演练正式标签校验，标签参数不会操作 Git。

```powershell
python scripts/package-slint.py
```

```powershell
$version = xmake lua -P . -c "import('core.project.project'); print(project.version())"
python scripts/package-slint.py build/package-check --tag "v$version"
```

脚本检查 PE x64、正式发键入口、记录器标识、产品版本、文件版本和原始文件名。打包时自动填入[体验说明模板](../scripts/体验说明.txt)中的 `@VERSION@`，按白名单写入 ZIP，重新打开后逐项比对成员名和内容，最后写入 ZIP 的 SHA-256。默认交付结构如下，ZIP 内从 `b1-mini-trainer/` 这一层开始。

```text
delivery/
├── b1-mini-trainer-v<版本号>-windows-x64.zip
├── SHA256SUMS.txt
└── b1-mini-trainer/
    ├── b1-mini-trainer.exe
    ├── 体验说明.txt
    └── licenses/
        ├── CC-BY-ND-4.0.txt
        ├── LicenseRef-Slint-Royalty-free-2.0.md
        ├── OFL-1.1-RFN.txt
        └── THIRDPARTY.md
```

校验默认交付包时，必须使用与 ZIP 同一次生成的 `SHA256SUMS.txt`。

```powershell
$version = xmake lua -P . -c "import('core.project.project'); print(project.version())"
$zip = Get-Item -LiteralPath "delivery/b1-mini-trainer-v$version-windows-x64.zip"
$hash = (Get-FileHash -LiteralPath $zip.FullName -Algorithm SHA256).Hash.ToLowerInvariant()
if ((Get-Content -Raw delivery/SHA256SUMS.txt).TrimEnd() -cne "$hash  $($zip.Name)") {
    throw "ZIP 校验失败"
}
$hash
```

试用时解压到新的可写目录，关闭其他实例后启动解压副本。检查四个页面、窗口移动和正常退出。不要在待分发目录中试运行，程序会在 EXE 旁生成配置和标记文件。

## 7. GitHub Actions 执行路径

| 入口 | 触发与源码 | 权限及结果 |
| --- | --- | --- |
| [ci.yml](../.github/workflows/ci.yml) | push、PR 创建或更新、手动触发。仅本地 commit 不触发 | contents: read，构建并运行完整测试 |
| [release.yml](../.github/workflows/release.yml) 的 package | [release.published](https://docs.github.com/en/actions/reference/workflows-and-actions/events-that-trigger-workflows#release)，排除预发布。检出事件对应的提交 SHA | contents: read，重建、测试、用 Release 标签校验版本和打包。两个文件作为内部产物保留 1 天 |
| 同一工作流的 upload | package 成功后在新 Runner 上下载产物，无需再次检出仓库 | 仅该任务有 contents: write。复核摘要、Release ID、不可变状态和同名附件，以内置令牌上传 |

两个工作流复用[共享步骤](../.github/actions/windows/action.yml)。[windows-2022 镜像](https://github.com/actions/runner-images/blob/main/images/windows/Windows2022-Readme.md)提供 VS 2022、Rust 和 CMake。工作流配置 Python、Pillow 和 xmake。只缓存安装后的 Slint 包，缓存键包含平台、运行库、xmake 版本和 [Slint 包定义与依赖声明](../thirdparty/slint/xmake.lua)的哈希。单独调整客户端版本不会改变缓存键。改用其他工具链或升级依赖后应复核缓存键和许可清单。

托管机直接执行完整测试，日志打印系统代码页、DPI 和屏幕尺寸。现有 GUI 测试用窗口消息操作控件，用真实系统 API 注册热键和获取截图。它不能验证实体键盘驱动或游戏收键。若确认托管会话无法满足交互要求，保留失败日志和状态，经维护者批准后另选具备交互桌面的隔离 Windows Runner。不能把跳过计算为通过。

## 8. 正式发布清单与失败处理

1. **确认授权。** 核对原版源码、图标及重构版的公开再分发许可。保留关于页的 AboutSlint 和[第三方声明](../thirdparty/slint/notices/)。变更 Slint 或 Cargo 依赖时，对照安装目录的 `share/slint/crates.txt` 复查声明范围。
2. **更新版本。** 只修改根 [xmake.lua](../xmake.lua) 的 `set_version(...)`，使用三段十进制数字。按实际改动撰写更新日志。正式标签为 `v<版本号>`，打包脚本会拒绝不匹配的标签或旧版 EXE。
3. **验证要发布的提交。** 完成本地构建、测试与解压检查，提交并推送后确认该提交对应的远程 CI 成功。确认工作流已经进入仓库，且仓库允许在发布后添加附件。[不可变 Release](https://docs.github.com/en/code-security/concepts/supply-chain-security/immutable-releases)会锁定附件，与当前发布后上传方式不兼容。
4. **由维护者发布。** 在 GitHub Releases 中新建 Release，把对应标签指向已验证的提交，填写说明后直接发布正式版。草稿和预发布不会生成正式附件。工作流不创建标签或 Release。
5. **核对下载。** 发布事件发生后页面可能先出现，等 package、upload 两个任务都成功，再检查 ZIP 和校验文件，下载后按第 6 节校验。GitHub 自带源码压缩包不能代替客户端。

**失败后的处理。** 标签与源码不符时先核对事件提交和版本来源。测试或包校验失败时不会进入上传任务。若上传中断，先查看 Release 是否已有部分附件。工作流遇到同名文件会停止，维护者核对来源并处理冲突后再重跑。内部产物过期时需重跑完整流程。保留其他发布附件。
