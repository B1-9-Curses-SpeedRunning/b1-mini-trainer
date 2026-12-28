# 小风灵 · b1-mini-trainer

小风灵 v0.4.0 是《黑神话：悟空》数值显示 MOD 的 Windows x64 便携客户端。它通过同目录下的八个标记文件和模拟按键配合 MOD 工作。**客户端不包含 MOD，单独运行可体验界面和配置。**

## 下载与使用

1. 从 [GitHub Releases](https://github.com/B1-9-Curses-SpeedRunning/b1-mini-trainer/releases) 选择正式版的 `b1-mini-trainer-v<版本>-windows-x64.zip`。可用 PowerShell 的 `Get-FileHash` 对照同一版的 `SHA256SUMS.txt`。若只有源码附件，说明该页尚无便携包。
2. 退出其他版本，解压到独立可写目录，双击 `b1-mini-trainer.exe`。无需安装 Slint 或另配 DLL。请保留包内[体验说明](scripts/体验说明.txt)和 `licenses/`。
3. 接入 MOD 前，备份原程序、配置和标记文件。按[数值显示 MOD 说明](https://b1.davidingplus.cn/)将 EXE 放在 CSharpLoader 根目录，确认目录可写。程序在 EXE 旁读写数据。

**只体验界面时请避开“执行”、功能开关和全局热键。** 程序会向当前前台窗口发送真实按键，不检查游戏是否在前台。普通提示或确认框打开时，全局热键仍可能生效。

- 支持攻击力、最大生命、四灾、无限血、棍势、加速和血量。四灾共用开关。棍势热键同时设置血量，棍势按钮仅设置棍势。
- 数值可输入或下拉选择，“添加”和“删除”管理本行常用值。顶部输入名称保存配置，或从列表切换。命名配置保存七项数值，血量、常用值与快捷键单独记忆。
- 点击键名录入快捷键，Enter 确认，Esc 取消，“默认”恢复该项。正常退出会保存设置并还原七项标记，棍势保留最后执行值。强退或文件操作失败可能留下残余标记。

### 迁移旧配置

程序只识别 `b1-mini-trainer.ini`。退出程序，备份旧版 `XiaoFenglingcf.ini`，将**副本**改成新文件名并放到 EXE 旁，保留原编码。若新旧文件同时存在，请先分别备份再选用。程序不会自动迁移或合并。

## 构建与测试

在 Windows x64 安装 Visual Studio C++ 工具链、Windows SDK、xmake 3.1.3、CMake、Rust MSVC 和 Python 3.11。完整测试需要 Pillow、可交互桌面，并先关闭所有小风灵实例。在仓库根目录运行：

```powershell
xmake f -y -p windows -a x64 -m release -o build/slint
xmake build
xmake test
python scripts/package-slint.py
```

客户端输出到 `build/slint/windows/x64/release/`，便携包和校验文件输出到 `delivery/`。详见[构建、测试与发布](docs/build.md)和[重构结论与已知限制](docs/maintenance.md)。

## 署名与授权

原版小风灵由尖奕制作，后续由阿班重构，数值显示 MOD 由宋笛开发。本仓库保留 [Win32 原版](reference/)，当前客户端是 b1-mini-trainer 的 C++20 / Slint 重构版。尚未找到覆盖原版源码、图标等资源及重构版分发的明确项目许可，公开分发前须由维护者确认授权。

Slint 1.19.1 使用 [Royalty-free 2.0](https://slint.dev/legal/royalty-free/2.0/)，侧栏“关于”内显示 AboutSlint。随包保留 [Slint 与其他第三方声明](thirdparty/slint/notices/)，其许可仅适用于相应组件。
