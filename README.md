# OBS FSR 1 Upscaler

为 OBS Studio 的视频源添加 FSR 1 空间超分。用 EASU 放大边缘细节，再用 RCAS 调整锐度。适合 PS5、Xbox、Switch 等采集卡的 SDR 画面。只处理单帧，不提供插帧。

**[下载 Windows x64 安装包](https://github.com/ruhui12621-hub/obs-fsr1-upscaler/raw/refs/heads/main/dist/OBS-FSR1-Win64.zip)** · [源码](fsr.c) · [着色器生成器](shader.py)

## 手动安装

已在 Windows x64、OBS Studio 33.0.3、D3D11 和 Radeon RX 9060 XT 上测试。其他版本、HDR 和 4K 120 FPS 性能尚未验证。插件未签名。

1. 完全退出 OBS，包括系统托盘里的实例。下载上方 ZIP 并解压。
2. 在资源管理器地址栏输入 `%ProgramData%\obs-studio\plugins`。如果没有 plugins 文件夹，先创建它。
3. 将解压出的整个 **obs-fsr1** 文件夹复制进去，保留 data 子目录。默认路径应为 `C:\ProgramData\obs-studio\plugins\obs-fsr1\obs-fsr1.dll`。请勿多套一层文件夹。
4. 打开 OBS，右击「视频采集设备」→「滤镜」→「效果滤镜」下的「＋」→ **FSR 1 超分辨率（EASU + RCAS）**。
5. 如果画面超出画布，选中来源按 Ctrl+F 适配画布。此操作会修改该来源在场景中的变换。

若列表中没有滤镜，检查插件管理器是否启用该插件，再打开「帮助 → 日志文件 → 查看当前日志」，搜索 `obs-fsr1.dll`。确保启动时未使用安全模式。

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
