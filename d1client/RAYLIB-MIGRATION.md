# raylib 客户端

默认 Windows 构建生成 `bin/Client.exe`，使用固定版本的 [raylib 6.0](https://github.com/raysan5/raylib/releases/tag/6.0)。raylib 负责窗口、二维帧输出和 WASAPI 音频。角色、地图、阴影、技能和界面精灵经 RGBA8 合成后上传。Windows 消息负责网络、键鼠与中文输入法，字体继续使用原来的 Windows 字体绘制。

## 高清重制

默认构建将新原画、图集、模型和着色器复制到 `bin/HD`，并生成按精灵指纹查找的 `bin/Sprites.hd4`。游戏在原版部件拼装和照明完成后进行 4 倍高清重建。设置 `DK_CLASSIC=1` 可对照原分辨率的 RGBA32 输出。详见[制作过程、构建与验证](art/README.md)。

## 32 位二维画面

游戏仍按原来的动作、方向、帧号和部件顺序读取 CFPK。身体、服装、发型各自使用原版坐标和染色槽，地图网格、碰撞、技能判定及网络协议保持原样。每像素的红、绿、蓝和透明度各占 8 位，精灵分辨率不变。

- `UpgradeSprites` 读取 `Image` 和 `Ui/spk` 里的 SPK、ISPK、SSPK、调色板特效 ASPK 和 PPK。普通颜色按 RGB565 的 5、6、5 位分别扩展到完整的 0–255 范围，透明区域和不透明黑色分别保留。低对比度区域只在相同透明度的邻居间进行有限的色阶平滑。原图丢失的纹理无法靠位深转换还原。
- `Sprites.d32` 以原始帧内容为键去重并逐帧压缩。透明像素的空闲通道可以保存染色槽、明暗级或特效调色板索引，绘制时再解析为实际颜色。角色色阶在原版端点间直接以高精度插值。夜间沿用原光照网格，在相邻格中心间插值。
- 保留原版资源和索引。客户端用它们定位动作和帧，使用 48 MiB 的最近访问帧缓存。找不到预转换帧时从原包即时解码。老式 GDI、命中测试、程序生成的精灵及部分直接写像素的效果仍使用 RGB565 兼容缓冲区，输出时同步到 RGBA8。BMP 保存为 32 位，JPEG 编码取合成后的 RGB 三通道。
- 首次构建会生成并回读校验 `bin/Sprites.d32`。重新生成可传 `-RebuildSprites`，或关闭正在读取资源包的客户端及预览器，在 `d1client` 下单独运行以下命令。最后一个目录可省略，用于合并本机额外安装的资源。生成物位于 Git 忽略的 `bin` 下。

```powershell
.\bin\UpgradeSprites.exe client/Data bin/Sprites.d32 bin/Data
```

若附加的 ISPK 或 SSPK 缺失中间一段，工具只转换文件中存在的完整帧。客户端仅在所有后续帧的物理位置和索引满足同一偏移量时校正读取位置，原帧号不变。缺失帧留空，原文件不改写。

## 构建和启动

需要 Visual Studio 2022 的 C++ 桌面开发工具、CMake 3.24 或更新版本以及支持 `vs2022` 的 Premake 5。构建脚本会下载和校验 raylib 源码，编译 Win32 客户端、精灵预览器和 DPK 解包器。

```powershell
Set-Location d1client
.\Build-RaylibClient.ps1 -Premake 'C:\tools\premake5.exe'
Set-Location bin
Start-Process -FilePath .\Client.exe -ArgumentList 'NEWSTART 0|0|local|manual'
```

传入 `-Configuration Debug` 可构建 `bin/ClientD.exe`。精灵预览器 `bin/ISpriteEditor.exe` 默认浏览 `Data/Image`，也可传入目录或单个有配套索引的 SPK、ISPK、SSPK 或 `Effect.aspk` 文件。左右键切帧，上下键切换调色板，减号和等号键调节放大倍数。旧 DX 演示已退出构建。`ClientInfo` 的历史数据生成表引用了与当前资源不对应的动作定义，保留其源码供追溯，当前方案从客户端使用原版数据表。

## 画面回归测试

从 `d1client/bin` 运行。第二条命令适用于本机另有完整 `Data` 的情况。`--archive` 会核对磁盘包，`--window` 会从隐藏的 raylib 窗口回读亮度调整前后的 RGB 值。无图形环境时可省略 `--window`。

```powershell
.\Sprite32Tests.exe ../client/Data/Image/ --archive --window
.\Sprite32Tests.exe Data/Image/ --archive --window
```

测试会覆盖当前目录的 `Sprite32Layers.png`、`Sprite32Layers.bmp` 和 `Sprite32Night.png`。前两张验证八方向部件组合。夜景图使用吸血鬼村相同地砖、人物帧和测试光源，左侧是旧 RGB565 绘制，右侧是 RGBA8 合成。它们是离线渲染测试图。

## 验收范围

- 检查正式客户端和工具的 PE 导入，并在运行时检查 DirectDraw、Direct3D、DirectSound、DirectInput 和 XInput 模块。
- 使用本地测试账号验证登录、选服、创建及选择角色、加载地图和移动。检查原版精灵颜色、中文文字、画面交互和场景音乐。
- 资源预览器打开原版 SPK 并切换帧。音频验证背景音乐切换、声音叠加及环境声循环。

## 迁移初期的本机 Release 验收记录

- 正式客户端登录 Local 服务器，创建并选中人类角色 `RayScout`，进入埃斯洛尼安西北。游戏画面中显示了角色、地图、小地图和背包。移动后的坐标保存到了本地数据库。
- 客户端加载了登录音乐、地图音乐和实际游戏音效。另用原版 `DB_attack.wav` 验证了独立音效实例、原始样本释放后的播放、循环与停止。内存表面通过了 RGB565 像素、行距、裁剪和颜色键检查。
- 精灵预览器打开了 `Data/Image/UI.spk` 并成功上传首帧贴图。用同一资源读取了两帧，并核对像素不同。三个发布程序的 PE 导入检查均无 DirectX DLL，正式客户端的运行模块检查也未发现 DirectX DLL。
