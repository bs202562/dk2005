param([string]$Directory = "$PSScriptRoot/../../build/world-regression",
      [string]$PreviousPrefix = 'prior-7edd3f5')
$ErrorActionPreference = 'Stop'
$dir = (Resolve-Path -LiteralPath $Directory).Path
$program = Join-Path $dir 'Release/world-test.exe'
$pass = Join-Path $dir 'painted'
Push-Location "$PSScriptRoot/../../bin"
try {
    foreach ($mode in '--route','--art','--display','--districts','--occlusion','--patrol','--corridor','--court','--bestiary') {
        & $program $mode $pass
        if ($LASTEXITCODE) { throw "Render failed for $mode" }
    }
} finally { Pop-Location }

$groups = [ordered]@{
    '怪物造型与动作' = [ordered]@{
        'sentries'='傀儡、岩石怪与变异萨满 · 行进'
        'brood'='异形、梅杜莎与石像怪 · 行进'
        'effigy'='傀儡 · 牵线与木关节'
        'granite'='岩石怪 · 关节与石芯'
        'granite-swing'='岩石怪 · 挥臂'
        'gargoyle'='石像怪 · 悬停'
        'gargoyle-side'='石像怪 · 翼膜侧面'
        'medusa'='梅杜莎 · 蛇发与尾环'
        'medusa-side'='梅杜莎 · 施法'
        'carapace'='异形 · 甲壳'
        'carapace-side'='异形 · 扑击'
        'marshal'='混乱骑士 · 胸前纹章'
        'oracle'='变异萨满 · 施法'
        'shambler'='僵尸 · 前倾姿势'
    }
    '埃斯洛尼安街景' = [ordered]@{
        'encampment'='城门 · 沙袋与小帐篷'
        'canopy'='营地 · 拼接篷布'
        'market'='营地 · 敞篷'
        'boulevard'='日间路灯与街角'
        'gaslight'='同一街角 · 夜色'
        'kiosks'='电话亭 · 蓝玻璃与招贴'
    }
    '林宝城与三族场景' = [ordered]@{
        'belfry'='林宝城 · 钟楼与玫瑰窗'
        'vespers'='林宝城 · 夜色与灯光'
        'threshold'='林宝城 · 传送阵'
        'wagon'='林宝城 · 木车和挂架'
        'chimes'='林宝城 · 车轮与灯笼'
        'crates'='林宝城 · 笼架与崖沿'
        'shipyard'='埃斯洛尼安 · 旧城区管堆'
        'bank'='埃斯洛尼安 · 小型管堆'
        'glen'='埃斯洛尼安 · 秋叶与林下植被'
        'bracken'='魔灵村 · 崖下的蕨丛'
        'shrine'='魔灵村 · 花地与远山'
        'vigil-night'='巴托里地牢 · 夜间火光'
        'arcade'='巴托里地牢 · 石墙与柱脚'
        'priory'='阿斯利恩地牢 · 仓库石墙'
        'cloister'='遗失之塔二层 · 转角立柱'
    }
    '怪物移动与造型' = [ordered]@{
        'muster'='埃斯洛尼安 · 骷髅、角魔与僵尸'
        'wild'='魔灵石窟 · 狼与蝙蝠'
        'dungeon'='巴托里地牢 · 火把与暗部轮廓'
    }
    '地貌与室内' = [ordered]@{
        'flight'='公会屋顶 · 停机区'
        'landing'='公会屋顶 · 停机坪'
        'roof'='公会屋顶 · 侧面'
        'dais'='地狱花园 · 塔内'
        'rasen'='吸血鬼训练场'
        'kali'='卡利洞穴'
        'ledge'='六号矿洞 · 崖顶'
        'chasm'='六号矿洞 · 崖壁'
        'mines'='一号矿洞 · 石笋'
        'grotto'='魔灵地牢 · 岩室'
        'floe'='冰原 · 湖岸'
        'winter'='冰原 · 西北'
        'glacier'='冰境 · 裂隙'
        'ice-pillars'='冰境 · 冰柱'
        'nocturne'='巢穴 · 黑曜石'
        'supply'='军队公会 · 仓库'
        'order'='骑士公会 · 三层'
        'lodge'='教士公会 · 二层'
        'drill'='人类训练场'
        'cinder'='地狱花园 · 火山岩'
        'perona'='佩罗娜 · 树冠'
    }
    '城镇与建筑' = [ordered]@{
        'vigil'='巴托里地牢 · 吸血鬼实测位置'
        'torch'='巴托里地牢 · 柱灯'
        'nave'='巴托里地牢 · 二层'
        'cellar'='巴托里地牢 · 前景遮挡'
        'ridge'='魔灵石窟 · 断崖'
        'ridge-back'='魔灵石窟 · 回望岩壁'
        'pass'='魔灵石窟 · 山路'
        'mouth'='魔灵石窟 · 洞口'
        'tower'='LostTower 一层 · 回廊'
        'tower-back'='LostTower 一层 · 反向'
        'gallery'='LostTower 二层'
        'regent'='LustTower 一层'
        'royal'='LustTower 二层'
        'vault'='魔灵地牢 · 石室'
        'prison'='艾森地牢 · 石柱'
        'manor'='林宝城 · 建筑侧面'
    }
    '地图物件' = [ordered]@{
        'wellside'='魔灵石窟 · 陶罐'
        'tubs'='魔灵地牢 · 敞口桶'
        'stores'='城堡 · 横放与直立的酒桶'
        'stack'='地牢 · 三只木桶和木料'
        'drums'='城郊 · 锈铁桶与轮胎'
        'benches'='城区 · 长椅'
    }
    '巴托里地牢 · 同一入口旋转镜头' = [ordered]@{
        'door0'='朝向入口'
        'door32'='向右旋转一次'
        'door64'='向右旋转两次 · 墙顶近景'
        'door96'='向右旋转三次'
        'door128'='向右旋转四次'
    }
    '遮挡专项测试 · 同一面测试墙' = [ordered]@{
        'wall-0-0'='人类 · 无遮挡'
        'wall-0-1'='人类 · 半遮挡'
        'wall-0-2'='人类 · 完全遮挡'
        'wall-1-0'='吸血鬼 · 无遮挡'
        'wall-1-1'='吸血鬼 · 半遮挡'
        'wall-1-2'='吸血鬼 · 完全遮挡'
        'wall-2-0'='魔灵 · 无遮挡'
        'wall-2-1'='魔灵 · 半遮挡'
        'wall-2-2'='魔灵 · 完全遮挡'
    }
    '地形与建筑' = [ordered]@{
        'village'='林宝城 · 礼拜堂与传送口'
        'wood'='魔灵石窟 · 林地'
        'road'='埃斯洛尼安 · 广场'
        'town'='埃斯洛尼安 · 街道'
        'lamps'='林宝城 · 夜灯'
        'night'='埃斯洛尼安 · 夜景'
        'slayer-grove'='埃斯洛尼安东南 · 树冠'
        'slayer-crypt'='巴托里地牢 · 石廊'
        'ousters-cavern'='魔灵石窟 · 入口'
    }
    '披风与施法动作' = [ordered]@{
        'slayer-mantle'='人类 · 日轮披风'
        'slayer-chant'='人类 · 火焰施法'
        'vampire-mantle'='吸血鬼 · 翼膜与披风'
        'vampire-chant'='吸血鬼 · 鲜血施法'
        'ousters-mantle'='魔灵 · 叶翼'
        'ousters-chant'='魔灵 · 冰霜施法'
    }
    '近景造型' = [ordered]@{
        'slayer-profile'='人类 · 侧面'
        'vampire-profile'='吸血鬼 · 侧面'
        'ousters-profile'='魔灵 · 侧面'
        'slayer-portrait'='人类 · 女性'
        'vampire-portrait'='林宝城 · NPC'
        'ousters-portrait'='怪物 · 角与獠牙'
    }
    '角色与生物' = [ordered]@{
        'slayer-armor'='人类 · 板甲'
        'vampire-armor'='吸血鬼 · 翼甲'
        'ousters-armor'='魔灵 · 叶刃甲'
        'slayer-company'='人类 · 城区遭遇'
        'vampire-company'='吸血鬼 · 林宝城'
        'ousters-company'='魔灵 · 石窟'
        'slayer-undead'='死尸、魔鬼、灵魂转换、僵尸'
        'slayer-guard'='队长、暗影之翼、食人兽、亡灵巫师'
        'slayer-fall'='倒地动作'
    }
    '战斗与姓名显示' = [ordered]@{
        'combat'='宽屏边缘 · 目标和冷却'
        'crowd'='密集队列 · 锁定与血条'
    }
    '技能表现' = [ordered]@{
        'flame'='火焰'
        'frost'='冰霜'
        'blood'='鲜血'
        'radiance'='圣光'
        'venom'='毒素'
        'arc'='近战挥击'
    }
}
$seen = @{}
$out = foreach ($group in $groups.GetEnumerator()) {
    "<h2 id='section-$($group.Value.Keys | Select-Object -First 1)'>$($group.Key)</h2>"
    foreach ($entry in $group.Value.GetEnumerator()) {
        $id = $entry.Key
        if ($seen.ContainsKey($id)) { throw "Duplicate frame $id" }
        $seen[$id] = $true
        $image = "painted-$id.png"
        if (!(Test-Path -LiteralPath (Join-Path $dir $image))) { throw "Missing $image" }
        $old = if (Test-Path -LiteralPath (Join-Path $dir "prior-court-$id.png")) { "prior-court-$id.png" } elseif (Test-Path -LiteralPath (Join-Path $dir "before-patrol-$id.png")) { "before-patrol-$id.png" } elseif (Test-Path -LiteralPath (Join-Path $dir "baseline-$id.png")) { "baseline-$id.png" } elseif ($id.EndsWith('-armor')) { "current-$id.png" } else { "afterArt-$id.png" }
        if ($PreviousPrefix -and (Test-Path -LiteralPath (Join-Path $dir "$PreviousPrefix-$id.png"))) {
            $old = "$PreviousPrefix-$id.png"
        }
        $previous = Test-Path -LiteralPath (Join-Path $dir $old)
        "<article id='$id'><h3>$($entry.Value)</h3><div>"
        if ($previous) { "<a href='$old'><img loading='lazy' alt='$($entry.Value)' src='$old'><b>上一轮</b></a>" }
        "<a href='$image'><img loading='lazy' alt='$($entry.Value)' src='$image'><b>当前版本</b></a></div></article>"
    }
}
$header = @'
<!doctype html><html lang="zh-CN"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>DarkEden · 场景与角色</title>
<style>
*{box-sizing:border-box}body{color:#dfded7;background:#10191b;margin:0 auto;max-width:1720px;padding:3vw;font:16px/1.6 "Microsoft YaHei",sans-serif}
header{display:flex;align-items:baseline;gap:16px;flex-wrap:wrap}h1{font-size:clamp(26px,3.6vw,52px);margin:0 auto 0 0;color:#fff8e6}
h2{border-top:1px solid #334548;margin-top:40px;padding-top:24px;color:#e8c497;font-weight:500}h3{font-size:18px;font-weight:400}p{color:#afc4c4}
div{display:flex;gap:12px;flex-wrap:wrap;align-items:flex-start}a{position:relative;color:#92d6c6}div a{flex:1 1 380px;max-width:1280px}
img{display:block;width:100%;border-radius:6px}b{position:absolute;top:12px;left:12px;background:#0c1219de;padding:4px 10px;color:#f1e9da;font-size:13px;border-radius:4px}
nav{display:flex;gap:8px;position:sticky;top:0;z-index:1;padding:12px 0;background:#10191bf5;overflow:auto}
nav a{color:#dae6da;text-decoration:none;border:1px solid #3c5555;border-radius:22px;padding:5px 15px;white-space:nowrap}
nav a:hover,nav a:focus-visible{color:#ffe1ab;border-color:#e1b472}article,h2{scroll-margin-top:80px}article:target h3{color:#ffcf89}
</style><header><h1>场景与角色</h1>
'@
if (Test-Path -LiteralPath (Join-Path $dir 'painted-patrol.mp4')) {
    $header += '<a href="painted-patrol.mp4">查看移动演示 · 60 帧/秒</a>'
}
if (Test-Path -LiteralPath (Join-Path $dir 'atlas/index.html')) {
    $header += '<a href="atlas/index.html">全部地图对照 →</a>'
}
$header += '</header><p>场景使用本地地图。遮挡专项在测试场景中单独放置一面墙。相同地点使用对应版本的镜头设置。角色姿态、怪物和技能事件由测试程序设置。点击图片可查看原尺寸。</p>'
$nav = foreach ($group in $groups.GetEnumerator()) {
    "<a href='#section-$($group.Value.Keys | Select-Object -First 1)'>$($group.Key) · $($group.Value.Count)</a>"
}
$header += '<nav>' + ($nav -join '') + '</nav>'
$path = Join-Path $dir 'painted.html'
[IO.File]::WriteAllText($path,$header+($out -join [Environment]::NewLine)+'</html>',[Text.UTF8Encoding]::new($false))
Write-Output $path
