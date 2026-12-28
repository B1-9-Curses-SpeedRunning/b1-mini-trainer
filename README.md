# 小风灵 · b1-mini-trainer

《黑神话：悟空》数值显示 MOD 的 Windows x64 客户端。使用 LarkSDK、C++20 和 xmake。

## 运行

本次本地交付在 `delivery/b1-mini-trainer-x64/`，直接打开 `b1-mini-trainer.exe`。也可将旁边的 ZIP 完整解压到独立可写目录启动。应用会在 EXE 旁创建标记文件和 `XiaoFenglingcf.ini`，不要只复制 EXE。

- 体验界面时可在独立目录查看四页、配置和快捷键。**执行按钮、开关和全局热键会向前台窗口发送真实按键**，程序不检查游戏是否在前台。
- 接入数值显示 MOD 时按原说明使用 CSharpLoader 根目录。原有 INI、标记文件及其他同名资源请先备份。本次交付没有改动游戏目录。
- 点击快捷键进入录入，回车确认，Esc 取消。右侧“默认”恢复该项快捷键。数字可直接编辑或下拉选择。顶部配置框可以直接输入名称再保存。
- 系统依赖为现代 Windows x64、系统字体及 UCRT。便携包附带三份 VC142 运行库。[实测结果、截图与已知行为](docs/client-release.md)

## 离线构建

已验证 VS 2019 Build Tools v142、Windows SDK、CMake 4.5.2、Conan 2.6.0、Git、tar 和 xmake 3.1.3。准备包含指定提交的本地 LarkSDK Git 仓库及 [锁文件](scripts/conan.lock) 对应的 Conan 二进制缓存。默认示例使用同级工作区中的仓库，路径可替换。若 Conan 不在 PATH 中，用 `-Conan` 传入本机可执行文件。

```powershell
.\scripts\prepare-sdk.ps1 -Repository ..\lark5\larksdk-github
xmake f -p windows -a x64 -m release --vs=2019
xmake -r
.\scripts\package.ps1
```

SDK 固定为 `b1907aaa885b631974b5f6467e0f2b0a6f69e1f2`，通过 Git 导出到 `build/lark/Release/sdk` 后在项目内构建。脚本使用 `-nr`，缺少缓存时会报告缺项，不会下载。使用同一工具集及缓存时只需准备一次 SDK。删除整个 build 后需重新准备。

主程序在 `build/windows/x64/release/`。打包脚本通过 vswhere 定位 VC142 CRT，也可用 `-Redist` 指定 x64 Microsoft.VC142.CRT 目录。重复打包请用 `-Destination delivery/新目录名`，脚本不会覆盖已有交付。独立体验包与构建产物不进入 Git。

## 复测

在有交互桌面的 Windows 环境中依次运行，先退出正在使用的小风灵。测试需要 Python 3.11，截图使用 Pillow，性能采样使用 psutil。对照测试需要本仓库保有 `9f0c484`，并使用带简体中文支持的系统区域设置。运行期间请勿操作测试窗口。

```powershell
python tests/regression.py
python tests/compatibility.py
python tests/gui.py delivery/b1-mini-trainer-x64
python tests/performance.py delivery/b1-mini-trainer-x64 300
python tests/desktop.py delivery/b1-mini-trainer-x64 300
python tests/desktop.py delivery/b1-mini-trainer-x64 120 --minimized
```

前两项用临时构建拦截按键输出，真实改名和 INI 仅发生在测试副本。其余项目用正式包的隔离副本，不自动执行 MOD 功能。最后两项在临时 Win32 桌面执行相同的采样脚本，无需切换用户桌面。截图与取样结果写入 `docs/client/`。所有测试副本位于 `build/`。

[技术调研](docs/larksdk-gui-feasibility.md) · [PoC 归档](docs/larksdk-gui/archive/) · [原版基线](docs/regression-baseline.md)

本次仅作本机体验。对外发布前需单独确认 LarkSDK、静态依赖、运行库及相关资源的授权与声明要求。
