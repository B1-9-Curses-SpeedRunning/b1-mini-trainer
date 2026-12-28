# 小风灵 · b1-mini-trainer

《黑神话：悟空》数值显示 MOD 的 Windows x64 客户端。当前正式界面使用 Slint 1.19.1、Winit 和 Software Renderer，业务使用 C++20。

## 启动

退出其他版本的小风灵，将便携 ZIP 解压到独立可写目录，双击 `b1-mini-trainer.exe`。如果从源码[构建](#xmake-构建)，可直接启动生成的 EXE。运行只需要 EXE 和 Windows 系统字体。完整包另含[体验说明](scripts/体验说明.txt)和第三方许可。

**只体验界面时请避开“执行”、功能开关和全局热键。** 程序会向当前前台窗口发送真实按键，不检查游戏是否在前台。接入 MOD 前请备份原文件，按说明放到 CSharpLoader 根目录。程序在 EXE 旁读写八个标记文件和 `XiaoFenglingcf.ini`。

- 点击键名录入快捷键，回车确认，Esc 取消。“默认”恢复该项快捷键。配置覆盖和删除默认选中取消，Tab 或左右键切换选项。
- 数值可直接编辑或下拉选择。同行的“添加”和“删除”管理常用值。四灾共用一个开关。
- 在顶部输入名称并保存，或从列表切换配置。命名配置保存七项参数，血量、快捷键和常用值单独记忆。

## 构建与验证记录

| 场景 | 报告 |
| --- | --- |
| 当前版本 | [Win32 精简与回归验收](docs/slint-native-release.md) · [原版回归基线](docs/regression-baseline.md) |
| Slint 选型与迁移 | [与 SOUI4 对比](docs/gui-framework-comparison.md) · [精简构建](docs/slint-minimal-build.md) · [首次客户端交付](docs/slint-client-release.md) |
| LarkSDK 历史版本 | [界面可行性](docs/larksdk-gui-feasibility.md) · [客户端交付](docs/client-release.md) |

## xmake 构建

在仓库根目录运行。实测为 xmake 3.1.3、VS 2019 v142、Windows SDK 10.0.22621.0、CMake 4.5.2、Rust/Cargo 1.101.0（MSVC x64）。推荐预装 Rust 1.95 以上和 CMake。

```powershell
xmake f -y -p windows -a x64 -m release --vs=2019 -o build/slint
xmake -y
```

输出为 `build/slint/windows/x64/release/b1-mini-trainer.exe`。Debug 将上述 `release` 换为 `debug`。两种模式均使用静态 CRT 和同一份优化过的 Slint 运行库，Debug 对应用代码启用调试符号并关闭优化。

[项目内 package](thirdparty/slint/xmake.lua) 声明 CMake、Rust、Slint 源码、Corrosion 和官方同版编译器，校验归档 SHA-256，借助官方 CMake 和锁定的 Cargo 依赖生成静态库。首次构建需能访问 GitHub 和 Cargo 源，之后复用 xmake 与 Cargo 缓存。`build/gui-comparison/` 仍可用作[三个构建归档的本地缓存](docs/slint-client-release.md#构建与迁移)。[生成规则](rules/slint.lua) 跟踪入口、导入和资源。修改业务代码无需重建 Slint。

[界面入口](src/trainer-ui.slint) 导入[组合控件](src/controls.slint)。[视图](src/view.cpp) 连接 Slint 和[控制器](src/controller.cpp)。Windows 资源定义在 [src/xiaofengling.rc](src/xiaofengling.rc)。

## 自动化测试

先关闭所有版本的小风灵，在有交互桌面的 Windows 上运行。测试脚本在临时目录中使用 VS 2019 构建 Release 版本。完整测试还需要 Python（实测 3.11）、Pillow 和简体中文系统区域设置。

```powershell
xmake test
```

也可以按组运行。

| 命令 | 检查内容 |
| --- | --- |
| `xmake test "*/incremental"` | [增量构建](tests/incremental.py) 在临时副本中修改 Slint 入口、导入控件、嵌入资源和控制器，检查生成与重编范围。 |
| `xmake test "*/client"` | 依次执行[原版回归](tests/regression.py)、[兼容性](tests/compatibility.py)和 [GUI 交互](tests/gui.py)。各版本共用单实例锁，不能同时启动。 |

回归与兼容性测试在临时副本中拦截业务按键，实际读写隔离目录中的文件。GUI 测试复制当前构建目标的 EXE，检查页面、缩放、快捷键设置和窗口操作。截图和兼容性结果写入 `build/tests/`，回归快照写入 `build/old.json` 和 `build/new.json`。

主回归和兼容性测试共用两份测试程序，分别从 [reference/](reference/) 和 [src/](src/) 构建，每版只编译一次。运行时使用独立数据目录。回归结果还会与[存档基线](docs/regression-baseline.json)核对。

## 打包与专项复测

[打包脚本](scripts/package-slint.py) 读取上面的 Release 构建，复制 EXE、体验说明和许可文件，逐文件校验 ZIP。默认输出到 `delivery/slint-native/`，已有同名包时可另选目录，例如 `python scripts/package-slint.py delivery/slint-review`。

```powershell
python scripts/package-slint.py
```

以下命令针对默认交付包，按需逐条运行。截图和测量结果默认写入 `build/tests/`，可用 `B1_TEST_OUTPUT` 改写。

```powershell
$env:B1_TEST_OUTPUT = "build/tests"
python tests/gui.py delivery/slint-native/b1-mini-trainer-x64
python tests/ime.py delivery/slint-native/b1-mini-trainer-x64
python tests/desktop.py --compare native
```

输入法和性能测试不随 `xmake test` 运行。

- [输入法测试](tests/ime.py) 会发送真实按键并使用剪贴板，需要 125% 缩放、中文拼音、英文键盘布局和纯文本剪贴板，运行时请勿操作键鼠。
- [性能测试](tests/desktop.py) 另需 psutil，在独立 Win32 桌面读取 `delivery/slint-native/b1-mini-trainer-x64.zip`。如有上一版 `delivery/slint-client/b1-mini-trainer-x64.zip`，用 `--compare client native` 串行复测。如需对比两份 Slint 原型，可用 `--compare original minimal native`，另需本地的 `delivery/gui-comparison/slint-poc.zip` 和 `delivery/slint-minimal/static.zip`。

## 署名与分发

Slint 采用 [Royalty-free 2.0](https://slint.dev/legal/royalty-free/2.0/)，侧栏“关于”内显示官方 AboutSlint。请保留[分发声明](thirdparty/slint/notices/)。仓库未见独立的项目许可证，Slint 的授权只覆盖其自身。本次为本机体验交付。
