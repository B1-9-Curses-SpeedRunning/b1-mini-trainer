# 小风灵 · b1-mini-trainer

《黑神话：悟空》数值显示 MOD 的 Windows x64 客户端。当前正式界面使用 Slint 1.19.1、Winit 和 Software Renderer，业务使用 C++20。

## 启动

退出其他版本的小风灵，打开 [正式客户端](delivery/slint-client/b1-mini-trainer-x64/b1-mini-trainer.exe)，或将 [便携 ZIP](delivery/slint-client/b1-mini-trainer-x64.zip) 解压到独立可写目录。运行只需要 EXE 和 Windows 系统字体。完整包另含使用说明和第三方许可。

**只体验界面时请避开“执行”、功能开关和全局热键。** 程序会向当前前台窗口发送真实按键，不检查游戏是否在前台。接入 MOD 前请备份原文件，按说明放到 CSharpLoader 根目录。程序在 EXE 旁读写八个标记文件和 `XiaoFenglingcf.ini`。

- 点击键名录入快捷键，回车确认，Esc 取消。“默认”恢复该项快捷键。
- 数值可直接编辑或下拉选择。同行的“添加”和“删除”管理常用值。四灾共用一个开关。
- 在顶部输入名称并保存，或从列表切换配置。命名配置保存七项参数，血量、快捷键和常用值单独记忆。
- [本轮报告、截图与限制](docs/slint-client-release.md) · [历史 LarkSDK 客户端记录](docs/client-release.md) · [原版回归基线](docs/regression-baseline.md)

## xmake 构建

在仓库根目录运行。实测为 xmake 3.1.3、VS 2019 v142、Windows SDK 10.0.22621.0、CMake 4.5.2、Rust/Cargo 1.101.0（MSVC x64）。推荐预装 Rust 1.95 以上和 CMake。无需准备 LarkSDK 或运行 SDK 下载脚本。

```powershell
xmake f -y -p windows -a x64 -m release --vs=2019 -o build/slint
xmake -y
```

输出为 `build/slint/windows/x64/release/b1-mini-trainer.exe`。Debug 将上述 `release` 换为 `debug`。两种模式均使用静态 CRT 和同一份优化过的 Slint 运行库，Debug 对应用代码启用调试符号并关闭优化。

[项目内 package](thirdparty/slint/xmake.lua) 声明 CMake、Rust、Slint 源码、Corrosion 和官方同版编译器，校验归档 SHA-256，借助官方 CMake 和锁定的 Cargo 依赖生成静态库。首次构建需能访问 GitHub 和 Cargo 源，之后复用 xmake 与 Cargo 缓存。本机也可复用 `build/gui-comparison/` 下的三个归档，详见报告。[生成规则](rules/slint.lua) 跟踪入口、导入和资源。修改业务代码无需重建 Slint。

## 打包与复测

打包脚本只复制正式 EXE、使用说明和许可文件，逐文件校验 ZIP，拒绝覆盖已有交付目录。首次可省略输出目录，默认使用 `delivery/slint-client/`。以下例子另建一个目录。

```powershell
python scripts/package-slint.py delivery/slint-review
```

以下命令需要有交互桌面的 Windows、Python 3.11、Pillow 和 psutil。原版对照还需 Git 提交 `9f0c484`、tar 和简体中文系统区域设置。先关闭小风灵，各测试依次运行。最后一项用到保留在本机的三个历史 ZIP，只有当前包时仅传 `client`。

```powershell
python tests/incremental.py
python tests/regression.py
python tests/compatibility.py
python tests/gui.py delivery/slint-client/b1-mini-trainer-x64
python tests/ime.py delivery/slint-client/b1-mini-trainer-x64
python tests/desktop.py --compare original minimal lark client
```

增量测试在临时副本中更改 UI 和资源。原版对照和兼容测试拦截业务按键并记录真实文件操作。正式包交互测试只检查界面、编辑、热键设置和生命周期。输入法测试需要本机 125% 缩放、中文拼音和英文布局、文本剪贴板，运行时请勿操作键鼠。性能脚本使用独立 Win32 桌面。结果存入 `docs/slint-client/` 和 `build/`。

Slint 采用 [Royalty-free 2.0](https://slint.dev/legal/royalty-free/2.0/)，侧栏“关于”内显示官方 AboutSlint。请保留[分发声明](thirdparty/slint/notices/)。仓库未见独立的项目许可证，Slint 的授权只覆盖其自身。本次为本机体验交付。
