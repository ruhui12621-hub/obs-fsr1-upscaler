# OBS FSR 1 Upscaler

为 OBS Studio 的视频源添加 FSR 1 空间超分。用 EASU 放大边缘细节，再用 RCAS 调整锐度。适合 PS5、Xbox、Switch 等采集卡的 SDR 画面。只处理单帧，不提供插帧。

**[下载 Windows x64 安装包](https://github.com/ruhui12621-hub/obs-fsr1-upscaler/raw/refs/heads/main/dist/OBS-FSR1-Win64.zip)** · [源码](fsr.c) · [着色器生成器](shader.py)

## 手动安装

已在 Windows x64、OBS Studio 33.0.3、D3D11 和 Radeon RX 9060 XT 上测试。其他版本、HDR 和 4K 120 FPS 性能尚未验证。插件未签名。

1. 完全退出 OBS，包括系统托盘里的实例。下载上方 ZIP 并解压。
2. 在资源管理器地址栏输入 `%ProgramData%\obs-studio\plugins`。如果没有 plugins 文件夹，先创建它。
3. 将解压出的整个 **obs-fsr1** 文件夹复制进去，保留 data 子目录。默认路径应为 `C:\ProgramData\obs-studio\plugins\obs-fsr1\obs-fsr1.dll`。请勿多套一层文件夹。
4. 打开 OBS，右击「视频采集设备」→「滤镜」→「效果滤镜」下的「＋」→ **FSR 1 超分辨率（EASU + RCAS）**。
5. 若希望采集源始终完整显示，请参阅下方的自动适配设置。仅手动缩放到当前画布大小，切换 FSR 后可能再次超出画布。

若列表中没有滤镜，检查插件管理器是否启用该插件，再打开「帮助 → 日志文件 → 查看当前日志」，搜索 `obs-fsr1.dll`。确保启动时未使用安全模式。

## 全屏来源自动适配（可选）

FSR 会改变来源的输出尺寸。例如输入 1080p、目标 1440p 时，如果场景还保留 133% 的手动缩放，画面就会再次放大。请将滤镜目标高度设为「跟随画布」。对于未旋转、未裁切的全屏来源，有两种设置方式。

- **固定画布**：右击来源 → 变换 → 编辑变换，将边界框类型设为等比例缩放到边界内（Scale to inner bounds），边界框尺寸设为基础画布宽高，边界内居中。位置对齐选左上角时，位置填 0、0。OBS 会在输入尺寸或滤镜状态变化时重新适配。
- **经常更换画布**：另行下载 [fit-canvas.lua](https://raw.githubusercontent.com/ruhui12621-hub/obs-fsr1-upscaler/main/fit-canvas.lua)，保存在固定位置（不在 DLL 安装包内）。进入「工具 → 脚本」，点 ＋ 添加，填写场景名和来源名。场景项 ID 留 0 按名称查找，同名重复项请指定 ID。此脚本仅适用于主画布顶层的单个全屏来源。它在加载、修改脚本设置及基础画布尺寸变化时将来源居中、重设等比例边界，保留镜像。检测间隔约一秒。更名后需更新脚本设置。

画面与画布比例不同时会留边，避免裁切或拉伸。脚本不会修改录制分辨率，也不会更改其他场景的布局。移除脚本后，最后一次设置的边界仍保留。若要自由缩放，需在编辑变换中将边界框类型改为无。可用 Lua 5.1 在仓库根目录运行 `lua tests/fit-canvas-test.lua` 验证模拟画布切换。

## 参数

- **目标高度**默认跟随画布，也可选 1440p 或 2160p。保持输入比例。目标高度小于或等于输入高度时直接透传，锐化也会跳过。
- **RCAS 锐化**默认 60，设为 0 仅保留 EASU。若字幕边缘出现光晕，可降低锐化。
- **4K 输出**需要将 OBS 的基础画布和输出分辨率都设为 3840 × 2160，并检查录制或推流是否另行缩放。滤镜不会自动更改全局设置。

卸载时先从来源移除滤镜，退出 OBS，再移走上述 obs-fsr1 文件夹。

## 从源码构建

需要 Git、Python 3、Visual Studio 2022 Community（桌面 C++ 工作负载及 Windows SDK）和 OBS 33.0.3 x64。脚本和测试使用默认安装路径，非默认安装请调整 build.cmd 和 test.c。克隆本仓库后在项目根目录执行以下 PowerShell 命令。

```powershell
git clone --depth 1 --branch 33.0.3 --filter=blob:none --sparse https://github.com/obsproject/obs-studio.git sdk
git -C sdk sparse-checkout set libobs
python shader.py
.\build.cmd
```

输出为 obs-fsr1.dll。脚本会用本机 OBS 运行 test.c，输出 RESULT 0 表示合成图测试通过。测试覆盖 1080p → 1440p、1080p → 2160p 开关锐化、1440p → 2160p 以及同尺寸透传，未测试采集卡端到端延迟。可用生成的 DLL 替换安装包中同名文件。

## 许可与来源

本项目采用 [GPL-2.0-or-later](COPYING)。着色器改编自 [AMD FidelityFX FSR 1](https://github.com/GPUOpen-Effects/FidelityFX-FSR/blob/master/ffx-fsr/ffx_fsr1.h)，保留 [AMD 许可声明](amd.txt)。移植使用逐点采样、精确倒数、除零保护及线性锐化强度映射，未经逐像素一致性验证。项目与 AMD 和 OBS 官方无隶属关系。
