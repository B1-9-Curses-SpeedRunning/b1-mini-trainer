# Slint 与 SOUI4 单窗口验证

> 历史对比。当前工程使用 [Slint 正式客户端](slint-client-release.md)，已移除 `tests/gui-comparison/`。两套原型的源码及复现命令对应提交 `b5ca3d1`。

2026-12-28，寝室台式机，Windows x64 Release。**以能自行免费发布为前提，推荐 Slint。** 如果 SOUI 作者明确允许本项目免费公开源码、分发二进制并完成登记，优先考虑 SOUI4。它的可编辑下拉框更贴合需求，本次也做到了单文件交付。

当时的可执行文件位于 `delivery/gui-comparison/` 下的 `slint-poc/slint-poc.exe` 和 `soui4-poc/soui4-poc.exe`。两个程序只操作内存中的示例值，重启复原，不读写游戏或正式客户端配置。

## 发布条件

当前检出未见项目根 LICENSE、COPYING 或 README 许可声明，无法确认既有许可证的兼容性。公开代码前仍需明确自有代码许可及第三方权利。以下按个人非商用 Windows 桌面应用评估。

| 问题 | Slint 1.19.1 | SOUI 4.7.0.1 |
| --- | --- | --- |
| 个人使用及源码公开 | [官方许可说明](https://github.com/slint-ui/slint/blob/v1.19.1/LICENSE.md)明确开源应用可选 Royalty-free。该路径不要求自有代码改为 GPL | [4.x 许可 v1.3](https://github.com/soui4/soui/blob/4.7.0.1/license.txt)允许个人免费使用，个人商用及公司原则上付费。未见强制改用某个应用许可证的条款，也未明确授予下游自由再分发权 |
| GitHub Release | [Royalty-free 2.0 第 1–3 条](https://github.com/slint-ui/slint/blob/v1.19.1/LICENSES/LicenseRef-Slint-Royalty-free-2.0.md)允许集成后随应用免费分发，未要求登记或预批。不得单独分发 SDK、向外暴露框架 API 或移除源码许可声明 | 第 7、8 条及[现行英文版 v1.4](https://github.com/soui4/soui/blob/master/LICENSE-en.md)均规定发布前应联系作者取得授权，由作者记入 [products.md](https://github.com/soui4/soui/blob/master/products.md)。**未联系、未获项目授权**。公开应用源码、二进制和下游再发布范围均待确认 |
| 署名与链接 | 公开网页显著展示官方徽章，优先放下载页。也可按条款在顶层菜单可达的关于页展示 `AboutSlint`，无关于页时放启动画面。静态、动态均按同一条件 | 未见指定署名方式或静态、动态差别，换成 DLL 不能免去授权步骤 |

本地体验包未公开发布。Slint 计划采用网页徽章，当前尚未放置。两包均未做完整第三方分发声明审计。SOUI 官方仓库主线检查时已到 5.3.2.8，本次锁定[最新 4.x 标签](https://github.com/soui4/soui/tree/4.7.0.1)，未用 5.x 代测。

## 实测

| 构建 | EXE / MiB | 便携包 / MiB | ZIP / MiB | 随包 DLL / 外置资源 | 工作集 / MiB |
| --- | ---: | ---: | ---: | ---: | ---: |
| Slint，官方动态库 | 0.626 | 29.625 | 13.780 | 4 / 0 | 24.95 |
| SOUI4，静态 GDI + WIC | 1.672 | 1.672 | 0.646 | 0 / 0 | 16.25 |
| LarkSDK 完整客户端，既有参考 | 1.808 | 2.490 | 1.198 | — | 31.69 |

包大小为文件字节合计，ZIP 使用 Deflate 9，已逐文件校验。两包均从包外工作目录启动，子进程 PATH 仅含 System32。窗口可见 3 秒后，每 0.5 秒取一次工作集，共 5 次取中位数。每包一轮，均正常退出。依赖系统字体和 Windows 组件，未验证干净系统。完整客户端功能和采样条件不同，不能据此判断迁移后的性能。

- **Slint** 的 `slint_cpp.dll` 占 28.328 MiB，另带实际加载的 `msvcp140.dll`、`vcruntime140.dll`、`vcruntime140_1.dll`。使用 Fluent，指定 `winit-software`，预编译 DLL 未裁剪。[上游 CMake](https://github.com/slint-ui/slint/blob/v1.19.1/api/cpp/CMakeLists.txt)提供 `BUILD_SHARED_LIBS`，官方 Windows 包的 LIB 是导入库。静态版需另走 Rust 源码构建，本次未测。
- **SOUI4** 由 xmake 调原有 [CMake](https://github.com/soui4/soui/blob/4.7.0.1/CMakeLists.txt)，只构建 soui4、utilities4、render-gdi、imgdecoder-wic，布局和系统皮肤通过 RC 嵌入。导入表只有系统 DLL。原版生成的 config.h 含非 UTF-8 注释，MSVC 报 C4828，未改框架源码。

## 控件与输入

| 验证点 | Slint | SOUI4 |
| --- | --- | --- |
| 可编辑下拉 | [标准 ComboBox](https://docs.slint.dev/latest/docs/slint/reference/std-widgets/basic-widgets/combobox/) 不提供编辑属性，编译器也拒绝 `editable` 和 `EditableComboBox`。用 LineEdit 覆盖文字区并保留下拉箭头 | [SComboBase](https://github.com/soui4/soui/blob/4.7.0.1/SOUI/src/control/SComboBase.cpp) 设置 `dropDown="0"` 即可直接编辑 |
| C++ 状态 | 生成的属性读写器和回调配合 VectorModel 增删，编辑值和列表选中项各自保存，自由输入后高亮可能仍在旧项 | 按名称查找控件，直接用 GetWindowText、InsertItem、DeleteString 和 IsChecked。初始化代码较多 |
| 样式和开关 | Fluent 浅色、布局、字体、Switch | XML 配色、dp 尺寸、SToggle 使用复选框皮肤 |

两边均在 **120 DPI（125%）** 真机显示。定向窗口消息验证了开关切换、输入 758 后退格到 75、添加、展开、选中 200、删除 75、中文全选复制粘贴及点击“读取状态”回显。Slint 的组合框有独立焦点，未完整验证键盘导航。切换中文布局后，后台拼音按键仅产生字母，桌面有其他输入时未抢占前台。**候选窗位置、选词上屏、连续组词仍需人工体验**，不能用中文粘贴代替。

| 验证项 | Slint | SOUI4 |
| --- | --- | --- |
| 125% 客户区 | ![Slint 125% 客户区](assets/gui-comparison-slint-poc.png) | ![SOUI4 125% 客户区](assets/gui-comparison-soui4-poc.png) |
| 添加后展开列表 | ![Slint 添加后展开列表](assets/gui-comparison-slint-poc-menu.png) | ![SOUI4 添加后展开列表](assets/gui-comparison-soui4-poc-popup.png) |
| 中文复制粘贴和回读 | ![Slint 中文复制粘贴和回读](assets/gui-comparison-slint-poc-copy.png) | ![SOUI4 中文复制粘贴和回读](assets/gui-comparison-soui4-poc-copy.png) |

## 在历史提交 b5ca3d1 复现

`xrepo search slint` 和 `xrepo search soui` 均无匹配，本机 xmake-repo 为 `040a5565f`，[上游 packages/s](https://github.com/xmake-io/xmake-repo/tree/master/packages/s) 也未找到。使用 xmake 3.1.3、VS 2019 v142（14.29.30133）、Windows SDK 10.0.22621.0、CMake 4.5.2。两个应用均为 C++20、/MT、/O2，SOUI4 本体沿用原工程标准。

在该提交的独立工作区准备 `build/gui-comparison/`。将 [Slint MSVC AMD64 SDK](https://github.com/slint-ui/slint/releases/tag/v1.19.1) 用 7-Zip 解到该目录的 `slint/`，将 SOUI 4.7.0.1 源码解到 `soui-4.7.0.1/`。独立工程 `tests/gui-comparison/xmake.lua` 通过本地包定位 SDK，规则调用同版 slint-compiler 生成 panel.h。仓库根目录执行

```powershell
Push-Location tests/gui-comparison
xmake f -P . -p windows -a x64 -m release --vs=2019
xmake -P .
Pop-Location
```

产物位于 `tests/gui-comparison/build/windows/x64/release/`。SOUI4 取单个 EXE，Slint 取 EXE、框架 DLL 和上述三份 VC142 x64 CRT。按交付目录放好后，可用 `python tests/gui-comparison/smoke.py` 复测启动、截图和工作集（Pillow、psutil）。
