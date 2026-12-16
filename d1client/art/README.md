# 2D 高清美术

`improve` 分支保留原版地图坐标、碰撞、部件顺序、动作帧、调色板和装备染色。引擎在逻辑尺寸完成合成与夜间照明，再由 GPU 将画面重建为横纵各 4 倍的 RGBA8 纹理。800 × 600 对应 3200 × 2400，1024 × 768 对应 4096 × 3072。窗口按比例缩放，鼠标按相同的视口换算。

## 制作方法

- [新原画和图集](HD) 包括两幅标题场景、中文菜单按钮、9 个玩家形象、90 个 NPC、5 个宠物阶段、6 组人物的不同角度、地面、建筑、服装、魔法和技能底板。使用项目的原图作参考。每张图的最终提示词见[生图记录](Prompts.md)。
- `UpgradeSprites` 从原包制作 `Sprites.d32` 和 `Sprites.hd4`。前者存储原分辨率的颜色、遮罩和可变色索引。后者按相同的内容指纹保存每个像素的材质以及帧内对齐点。两个包均在写入后逐条解压校验。高清包不预存每个动作的 16 倍像素。
- 角色继续由原来的身体、服装、发型、饰品等精灵拼装。转换器读取 CFPK 的朝向和部件索引，根据轮廓定位头部与躯干。仅对匹配的可见部分叠加重绘细节。倒地、被遮挡或无法稳定定位的帧沿用通用重建。头部与衣甲定位使用启发式规则，少数特殊发型、装备和动作可能出现细节偏移。
- 地面和建筑按地图坐标采样，避免卷轴移动时贴图跟着屏幕滑动。颜色和亮度来自原场景，图集提供材质明暗和表面细节。保留每个技能原来的图形和索引，按组更换底板。
- `predict.fs` 用 3 × 3 邻域预测 16 个亮度值，模型只有 1,408 个浮点参数。`resolve.fs` 保留原来的色度，结合重绘图、材质和光照输出高清帧。模型用新生成的高清画面训练。未逐帧生成独立插画。
- 额外的美术只作用于游戏显示和高清测试图。旧版精灵编辑器、逻辑截图、命中检测继续使用原始尺寸。没有高清资源或着色器不可用时，客户端保留原有 RGBA32 路径。

## 构建

从 `d1client` 运行 [Build-RaylibClient.ps1](../Build-RaylibClient.ps1)。将 `-Premake` 指向本机的 Premake 5。第一次构建自动制作两份资源包，更新原始素材、动画表或材质分类后使用 `-RebuildSprites` 重新生成。打包游戏时保留 `bin/HD`、`bin/Sprites.d32`、`bin/Sprites.hd4` 以及现有运行数据。无需 Python、在线服务、API 密钥或持续生图。

```powershell
.\Build-RaylibClient.ps1 -Premake ..\..\tmpcvs\premake-5.0.0\premake5.exe
```

如只需更新高清标记，可单独运行以下命令。

```powershell
.\bin\UpgradeSprites.exe client/Data bin/Sprites.hd4 bin/Data
```

转换器会合并仓库中的 `client/Data` 和本地已安装的 `bin/Data`。后者包括部分扩展种族和动作包。仅有基础数据时，实际记录数较少。本次安装下合计 407 个包、731,076 条记录、13,374 个空项，去重后有 464,383 条有效记录。43,441 个角色部件帧匹配了定向细节。扩展包 `Creature2.ispk`、`Creature2.sspk` 各自缺少声明中的 64 帧。程序保留缺口，并核对缺口之后的帧索引。

## 验证与对照

在 `d1client/bin` 执行测试。需要可以创建 raylib OpenGL 上下文的桌面。隐藏窗口测试会读取真实 GPU 输出。可以设置 `DK_CLASSIC=1` 单独运行游戏对照旧版。高清测试前请清除此变量。

```powershell
$env:DK_TEST_HD = '1'
.\Sprite32Tests.exe ../client/Data/Image/ --archive --window
.\Sprite32Tests.exe Data/Image/ --archive --window
Remove-Item Env:DK_TEST_HD
```

图像保存在运行目录中。测试构造的角色、照明和菜单位置用于回归对照，在线服务器不参与测试。

| 输出 | 检查内容 |
| --- | --- |
| `Heroes.png` 和 `Layers4x.png` | 八方向角色、换色和装备拼装 |
| `Motion4x.png` | 扩展数据中的四组连续移动动作，每组 8 帧 |
| `Spells4x.png` | 12 帧法术，使用不同的测试调色板 |
| `Village.png` 和 `Village4x.png` | 原地图地砖、建筑、阴影和遮挡 |
| `Sprite32Night.png` 和 `Night4x.png` | 村庄灯光、原版与高清渲染 |
| `Interface4x.png` | 重绘头像、宠物、技能图标和菜单状态 |
| `Menu.png` 和 `Title4x.png` | 预览窗口与完整 4 倍渲染的标题画面 |

正式客户端启动时设置环境变量 `DK_HD_PROOF=1`，首次显示中文菜单后会把高清缓冲区保存到 `TitleClient4x.png`。默认不保存。

## 重新训练

仅重训模型时需要 PyTorch 和 NumPy。以下命令从 `d1client/build` 运行。样本由 C++ 测试工具从 6 张图集提取，训练脚本读取数值样本，输出 `art/HD/subpixel.bin`，部署时复制到 `bin/HD`。本次用 CPU 训练了 6,000 步。

```powershell
..\bin\Sprite32Tests.exe --dataset ../art/HD/cast.png ../art/HD/earth.png ../art/HD/regalia.png ../art/HD/masonry.png ../art/HD/party.png ../art/HD/title.png
python ../art/train.py
```
