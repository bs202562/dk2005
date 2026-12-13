param([string]$Directory = "$PSScriptRoot/../../build/world-regression/atlas")
$ErrorActionPreference='Stop'
$rows = @(Import-Csv -LiteralPath (Join-Path $Directory 'layout.csv'))
if (!$rows.Count) { throw 'Run world-test.exe --gallery first.' }
foreach ($row in $rows) {
    $name = [IO.Path]::GetFileNameWithoutExtension($row.map)
    foreach ($suffix in '.png','-plan.png','-source.png') {
        $file = Get-Item -LiteralPath (Join-Path $Directory ($name+$suffix))
        if ($file.Length -lt 64) { throw "Empty preview $file" }
    }
}
$data = ConvertTo-Json -InputObject $rows -Compress
$html = @'
<!doctype html>
<html lang="zh-CN"><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>DarkEden · 地图对照</title>
<style>
*{box-sizing:border-box}body{background:#12191f;color:#f1e9dc;margin:0;font:15px/1.65 "Segoe UI","Microsoft YaHei",sans-serif}main{max-width:1570px;margin:auto;padding:30px 4%}
nav,header,.controls{display:flex;gap:12px;align-items:center;flex-wrap:wrap}nav{justify-content:space-between;color:#83d0ba;letter-spacing:.1em}header{justify-content:space-between;margin:12px 0 2px}h1{margin:0;font:600 clamp(22px,3vw,36px) Georgia,serif}
input,button,select{font:inherit;background:#1a252e;border:1px solid #425259;border-radius:5px;color:inherit;padding:7px 12px}input{width:180px}select{max-width:100%}button{cursor:pointer}button:hover{border-color:#f3bb76}
#meta,small,footer{color:#a9b9c4}#meta{margin-bottom:18px}section{display:grid;grid-template-columns:1fr 1fr;gap:18px}figure{margin:0;min-width:0}figcaption{color:#edbd80;margin:0 0 8px}figure a{display:flex;align-items:center;background:#090f14;aspect-ratio:4/3;border-radius:5px;overflow:hidden}
img{display:block;width:100%;height:100%;object-fit:contain}aside{display:flex;align-items:center;gap:23px;border-top:1px solid #36414a;margin-top:24px;padding:20px 0}aside a{max-width:40%;width:270px;height:240px}aside img{image-rendering:pixelated}a{color:#83d0ba}p{margin:.5em 0}footer{font-size:13px}b{color:#ffba60}
@media(max-width:880px){section{grid-template-columns:1fr}aside{flex-wrap:wrap}aside a{max-width:100%}}
</style>
<main>
<nav><strong>DARKEDEN　/　地图对照</strong><span id="count"></span></nav>
<header><h1 id="name"></h1><div class="controls">
<input id="q" type="search" placeholder="文件名或地图编号" aria-label="搜索地图"><select id="list" aria-label="地图"></select>
<button id="prev" aria-label="上一张">←</button><button id="next" aria-label="下一张">→</button></div></header>
<div id="meta"></div>
<section>
<figure><figcaption>原版地图 · 地砖与静态物件</figcaption><a target="_blank"><img alt="二维静态图层"></a></figure>
<figure><figcaption>3D 客户端 · 同坐标渲染</figcaption><a target="_blank"><img alt="第三人称视角"></a></figure>
</section>
<aside><a target="_blank"><img alt="通行区域示意图"></a>
<div><strong>整张地图的通行格</strong><p>浅棕色为地面可通行区域，深色为阻挡格。青绿色表示传送区域，<b>橙点</b>标出取景位置。</p>
<p id="details"></p><small>两张图的观察方向与视野不同。原图按 MAP 和 SPK 重绘，未叠加人物、特效与旧阴影。点击图片可查看原尺寸。</small></div></aside>
<footer>按方向键切换地图　·　<a href="layout.csv">导出数据表</a>　·　每个 MAP 文件独立收录，包含共用编号及不同版本的地图。</footer>
</main>
<script>
const rows=__DATA__, $=id=>document.getElementById(id), list=$('list'), q=$('q');
function show(){
 const idx=Number(list.value), m=rows[idx];
 document.querySelectorAll('section,aside').forEach(el=>el.style.display=m?'':'none');
 if(!m){$('name').textContent='没有匹配的地图';$('meta').textContent='请修改文件名或编号';$('count').textContent='0 / '+rows.length;return}
 const name=m.map.slice(0,-4);
 $('count').textContent=(idx+1)+' / '+rows.length;
 $('name').textContent=name;
 $('meta').textContent='地图 '+m.zone+'　·　'+m.width+' × '+m.height+' 格　·　取景坐标 ('+m.x+', '+m.z+')';
 $('details').textContent='静态物件 '+m.objects+' 条　·　传送记录 '+m.portals+' 条　·　动画记录 '+m.effects+' 条';
 document.querySelectorAll('img').forEach((img,i)=>{img.parentNode.href=img.src=encodeURIComponent(name)+['-source.png','.png','-plan.png'][i]});
}
function filter(){
 const s=q.value.toLowerCase().trim(); list.replaceChildren();
 rows.forEach((m,i)=>{if(m.map.toLowerCase().includes(s)||m.zone===s)list.add(new Option(m.zone+' · '+m.map.slice(0,-4),i))});
 if(!list.length){list.add(new Option('没有匹配地图',-1));show();return}
 show();
}
function shift(k){list.selectedIndex=(list.selectedIndex+list.length+k)%list.length;show()}
q.oninput=filter;list.onchange=show;$('prev').onclick=()=>shift(-1);$('next').onclick=()=>shift(1);
document.onkeydown=e=>{if(e.target===q||e.target===list)return;if(e.key==='ArrowLeft')shift(-1);if(e.key==='ArrowRight')shift(1)};
filter();let initial=rows.findIndex(m=>m.map==='vampire_village.map');if(initial>=0){list.value=initial;show()}
</script></html>
'@
$out = Join-Path $Directory 'index.html'
[IO.File]::WriteAllText($out,$html.Replace('__DATA__',$data.Replace('<','\u003c')),[Text.UTF8Encoding]::new($false))
Write-Output "Maps = $($rows.Count)  Gallery = $out"
