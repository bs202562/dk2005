# raylib 客户端

默认 Windows 构建生成 `bin/Client.exe`，使用固定版本的 [raylib 6.0](https://github.com/raysan5/raylib/releases/tag/6.0)。raylib 负责窗口、OpenGL 帧输出和 WASAPI 音频。进图默认使用 [3D 模式](WORLD3D.md)。三维场景渲染后与原版 RGB565 界面合成，Ctrl+F11 可以切换回原版地图、精灵和天气绘制。Windows 消息负责网络、键鼠与中文输入法，字体继续使用原来的 Windows 字体绘制。

## 构建和启动

需要 Visual Studio 2022 的 C++ 桌面开发工具、CMake 3.24 或更新版本以及支持 `vs2022` 的 Premake 5。构建脚本会下载和校验 raylib 源码，编译 Win32 客户端、精灵预览器和 DPK 解包器。

```powershell
Set-Location d1client
.\Build-RaylibClient.ps1 -Premake 'C:\tools\premake5.exe'
Set-Location bin
Start-Process -FilePath .\Client.exe -ArgumentList 'NEWSTART 0|0|local|manual'
```

传入 `-Configuration Debug` 可构建 `bin/ClientD.exe`。精灵预览器 `bin/ISpriteEditor.exe` 默认浏览 `Data/Image`，也可传入目录或单个 `.spk` 文件。旧 DX 演示已退出构建。`ClientInfo` 的历史数据生成表引用了与当前资源不对应的动作定义，保留其源码供追溯，当前方案从客户端使用原版数据表。

## 验收范围

- 检查正式客户端和工具的 PE 导入，并在运行时检查 DirectDraw、Direct3D、DirectSound、DirectInput 和 XInput 模块。
- 使用本地测试账号验证登录、选服、创建及选择角色、加载地图和移动。检查原版精灵颜色、中文文字、画面交互和场景音乐。
- 资源预览器打开原版 SPK 并切换帧。音频验证背景音乐切换、声音叠加及环境声循环。

## 本机 Release 验收

- 正式客户端登录 Local 服务器，创建并选中人类角色 `RayScout`，进入埃斯洛尼安西北。游戏画面中显示了角色、地图、小地图和背包。移动后的坐标保存到了本地数据库。
- 客户端加载了登录音乐、地图音乐和实际游戏音效。另用原版 `DB_attack.wav` 验证了独立音效实例、原始样本释放后的播放、循环与停止。内存表面通过了 RGB565 像素、行距、裁剪和颜色键检查。
- 精灵预览器打开了 `Data/Image/UI.spk` 并成功上传首帧贴图。用同一资源读取了两帧，并核对像素不同。三个发布程序的 PE 导入检查均无 DirectX DLL，正式客户端的运行模块检查也未发现 DirectX DLL。
