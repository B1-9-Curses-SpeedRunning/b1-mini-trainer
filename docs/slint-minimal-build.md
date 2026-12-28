# Slint 1.19.1 精简构建实测

> 历史原型。下文的 `tests/gui-comparison/` 和复现命令对应提交 `83e285e`。当前工程已删除该目录，正式客户端使用[项目内 Slint 包](../thirdparty/slint/xmake.lua)，构建和测试见 [README](../README.md)。

2026-12-28，寝室台式机，Windows x64 Release。**推荐 Winit + Software 静态版**。当时的本地静态包为 `delivery/slint-minimal/static.zip`，解压后运行 `slint-poc.exe`。单 EXE 9.450 MiB，较原便携包减少 68.10%，达到了 10 MiB 目标。保留无障碍支持，未继续尝试更激进的参数或修改上游源码。

## 同一窗口的交付成本

大小均按 MiB 计。便携包为解压后所有文件之和，降幅按未舍入字节数与原版比较。ZIP 使用 Deflate 9，包内文件已与交付目录逐个比对。

| 构建 | EXE | Slint DLL | 完整包 | 包降幅 | ZIP | ZIP 降幅 | DLL 数 | 稳定工作集 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 原 SDK | 0.626 | 28.328 | 29.625 | — | 13.780 | — | 4 | 24.93 |
| A · Software 动态 | 0.626 | 9.750 | 10.470 | 64.66% | 5.510 | 60.02% | 2 | 22.61 |
| B · FemtoVG 动态 | 0.626 | 9.615 | 10.335 | 65.11% | 5.467 | 60.33% | 2 | 62.71 |
| A · Software 静态 | 9.450 | 内置 | 9.450 | 68.10% | 5.048 | 63.37% | 0 | 22.31 |

原版随带 `slint_cpp.dll`、`msvcp140.dll`、`vcruntime140.dll`、`vcruntime140_1.dll`。两种精简动态版各带 `slint_cpp.dll`、`vcruntime140.dll`。静态版比 A 动态版再省 9.74%，只需 Windows 系统库和系统字体。所有版本使用独立目录，工作目录设在包外，PATH 仅保留 System32，核对了进程实际加载的包内模块。

窗口出现 15 秒后每 0.5 秒采样，共 5 次，取进程工作集中位数。首轮按原脚本等 3 秒，表中四组依次为 24.92、22.98、122.58、22.74 MiB，原报告为 24.95 MiB。B 首轮仍在波动，延后复测为 62.70–62.71 MiB，加载了 OpenGL 和 NVIDIA 驱动。B 比 A 动态包只小 0.135 MiB，工作集多约 40 MiB。未测帧率、显存或其他显卡。

## 裁剪与静态链接

- 原 SDK 的 `SlintTargets.cmake` 启用 Winit、Software、FemtoVG、Skia、解释器、实时预览、无障碍、系统托盘、测试 API，另列 LinuxKMS libinput 标志，Windows 未使用该后端。Qt、Vello、FemtoVG-WGPU 本就未启用。原 PoC 指定 `winit-software`。
- 精简版用 [CMake 的选项](https://github.com/slint-ui/slint/blob/v1.19.1/api/cpp/cmake/SlintFeatures.cmake)关闭解释器、预览、托盘、测试、Skia 等。实际 Cargo 命令为 `--locked --no-default-features`，仅启用 `backend-winit,accessibility,std` 加 `renderer-software` 或 `renderer-femtovg`。B 指定 `winit-femtovg`。复用同一份 Fluent 界面、回调和 1.19.1 编译器。
- [C++ Cargo.toml](https://github.com/slint-ui/slint/blob/v1.19.1/api/cpp/Cargo.toml) 的 `std` 绑定图片解码、默认图片格式及 SVG，无法通过本版 CMake 单独移除，全部保留。未关闭 AccessKit、输入法或剪贴板。Cargo Release 外部设置为 `opt-level=s`、`lto=fat`、`codegen-units=1`、`strip=symbols`，未用 UPX。
- [上游构建逻辑](https://github.com/slint-ui/slint/blob/v1.19.1/api/cpp/CMakeLists.txt)的 `BUILD_SHARED_LIBS=ON/OFF` 实际生成 `cdylib/staticlib`。A 动态导入库为 95,374 字节，静态库为 23,440,882 字节，`dumpbin /archivemembers` 可见 Rust 目标文件。该 LIB 只参与链接。
- C++ 均为 MSVC `/MT /O2`。静态 Rust 目标加 `-Ctarget-feature=+crt-static`，检测到 `libcmt`。xmake 包补入 `ntdll userenv ws2_32 dbghelp synchronization imm32`。首次链接缺少 `imm32`，补齐后通过。1.19.1 头文件对部分 VTable 仍声明 dllimport，首次链接输出见 LNK4217，未改头文件或屏蔽警告。最终 `dumpbin /dependents` 仅列系统 DLL，无 Slint 或 VC 可再发行 DLL，单文件启动通过。交付的 PE 均为 x64，保留 ASLR、DEP。

## 最小回归

| 实测项 | Software 静态 | 两种精简动态 |
|---|---|---|
| 启动、关闭返回 0、中文显示、120 DPI（125%） | 通过，客户区 600 × 325 | 均通过，同尺寸 |
| 开关、输入 758 后退格到 75、添加、下拉选 200、再选 75 删除、读取状态 | 通过 | 均通过，定向窗口消息 |
| 文本框全选复制中文、移动到末尾粘贴、回读 | 通过 | 未单独复测 |
| 前台中文输入法输入 zhongwen、空格选第一项、回读 | 通过 | 未单独复测 |

| 复制粘贴后回读 | 拼音候选窗 | 空格选词后上屏 |
| --- | --- | --- |
| ![中文复制粘贴](assets/slint-minimal-static-copy.png) | ![zhongwen 候选窗](assets/slint-minimal-static-candidate.png) | ![中文上屏](assets/slint-minimal-static-ime.png) |

原版、A 动态和 A 静态的启动客户区截图逐字节相同。未做连续组词、读屏器、跨机器或长期稳定性验收。仅测试内存示例，不涉及游戏或正式客户端。

## 在历史提交 83e285e 复现

本机使用 VS 2019 v142 14.29.30133、Windows SDK 10.0.22621.0、Rust 1.101.0 MSVC x64、CMake 4.5.2、xmake 3.1.3、Python 3.11.15。沿用原 PoC 的 [1.19.1 Windows MSVC AMD64 SDK](https://github.com/slint-ui/slint/releases/tag/v1.19.1)，编译器路径为 `build/gui-comparison/slint/bin/slint-compiler.exe`。从该提交的独立工作区根目录运行。`--minimal` 还需要原始 PoC 的 `delivery/gui-comparison/slint-poc/`，见[原型对比记录](gui-framework-comparison.md)。

```powershell
# 只生成推荐包
python tests/gui-comparison/slint/minimal.py static
# 如需全部对照包及窗口复测（Pillow、psutil）
python tests/gui-comparison/slint/minimal.py software femtovg static
python tests/gui-comparison/smoke.py --minimal
```

`tests/gui-comparison/slint/minimal.py` 检查编译器版本，按 SHA-256 核对 Slint 1.19.1、Corrosion 0.6.1 源码归档，缺失时下载。CMake 只构建运行库，Cargo 使用上游锁文件。`tests/gui-comparison/xmake.lua` 按 `--slint_variant` 选择头文件和链接库，沿用原 `.slint` 生成规则。脚本仅构建 `slint-poc`，分目录输出并打 ZIP。切回原版配置可在 `tests/gui-comparison` 执行 `xmake f -P . -p windows -a x64 -m release --vs=2019 --slint_variant=official -o build`。

首次 Cargo Release 日志耗时分别为 A 动态 105 秒、B 动态 82 秒、A 静态 83 秒，部分任务重叠，后两次复用下载缓存。三组构建目录合计约 2.71 GiB，不计源码及全局缓存。重复打包时各组 Cargo 均不足 1 秒，另有 CMake、xmake 和压缩开销。

方案参考 [Slint 体积讨论](https://github.com/slint-ui/slint/discussions/9570)、[渲染器对照](https://github.com/slint-ui/slint/discussions/3376)、[图片依赖讨论](https://github.com/slint-ui/slint/issues/11554)与[官方后端说明](https://docs.slint.dev/latest/docs/slint/guide/backends-and-renderers/backends_and_renderers/)。[水木案例](https://www.newsmth.net/nForum/article/Rust/1883)本次未能访问。表中均为本机 C++ 包实测。
