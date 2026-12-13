"""Blender 5.2 background authoring script. Model units are game sectors.
Run from the repository root: blender -b --factory-startup -P d1client/tools/build_world.py
"""
import sys
import bpy
from math import sin, cos, pi
from mathutils import Vector
from pathlib import Path
from random import Random

root = Path(__file__).resolve().parents[1]
dest = root / "assets" / "World3D"
dest.mkdir(exist_ok=True, parents=True)
bpy.ops.wm.read_factory_settings(use_empty=True)
rng = Random(9804)
materials, points, faces, colors = {}, [], [], []
# Player faces can share a pigment with hair or jewellery. Keep an explicit
# polygon label rather than recovering those regions by RGB or vertex order.
head_region, regions = 0, []
player_heads = {"warden", "ranger", "nocturne", "verdant"}
# Right-handed +Z up for Blender. Game space is +Y up.
def material(color):
    if color not in materials:
        mat = bpy.data.materials.new("Pigment_%06x" % color)
        rgb = [(v / 255.) ** 2.2 for v in (color >> 16, (color >> 8) & 255, color & 255)]
        mat.diffuse_color = (*rgb, 1)
        mat.use_nodes = True
        mat.node_tree.nodes.get("Principled BSDF").inputs["Base Color"].default_value = (*rgb, 1)
        materials[color] = mat
    return materials[color]

def face(vertices, color):
    faces.append(tuple(range(len(points), len(points)+len(vertices))))
    points.extend(vertices)
    colors.append(color)
    regions.append(head_region)

def segment(a, b, r, s, color, n=8, flat=1., angle=0.):
    a, b = Vector(a), Vector(b)
    axis = (b-a).normalized()
    v = Vector((1,0,0)) if abs(axis.x)<.9 else Vector((0,1,0))
    v = (v-axis*v.dot(axis)).normalized()
    u = axis.cross(v).normalized()*flat
    low, high = [], []
    for i in range(n):
        t = angle+i*2*pi/n
        q = v*cos(t)+u*sin(t)
        low.append(a+r*q)
        high.append(b+s*q)
    for j in range(n):
        k = (j+1)%n
        face([low[j],low[k],high[k]]+([high[j]] if s else []),color)
    face(low[::-1],color)
    if s: face(high,color)

def column(x,y,profile,n=8):
    for (z,r,_),(top,s,color) in zip(profile,profile[1:]):
        segment((x,y,z),(x,y,top),r,s,color,n)

def block(x,y,z,w,d,h,col):
    segment((x,y,z-h/2),(x,y,z+h/2),w*.70710678,w*.70710678,col,4,d/w,pi/4)

def export(name):
    if (("--portraits" in sys.argv and name not in player_heads | {"rebecca","ghoul"}) or
            ("--player-heads" in sys.argv and name not in player_heads)):
        points.clear()
        faces.clear()
        colors.clear()
        regions.clear()
        return
    mesh=bpy.data.meshes.new(name)
    mesh.from_pydata(points,[],faces)
    mesh.update()
    obj=bpy.data.objects.new(name,mesh)
    bpy.context.collection.objects.link(obj)
    palette=list(dict.fromkeys(colors))
    for c in palette: mesh.materials.append(material(c))
    for polygon,c in zip(mesh.polygons,colors): polygon.material_index=palette.index(c)
    if name in player_heads:
        layer=mesh.uv_layers.new(name="HeadRegion")
        for polygon,region in zip(mesh.polygons,regions,strict=True):
            for loop in polygon.loop_indices:
                layer.uv[loop].vector=(region/16.,.5)
    bpy.ops.object.select_all(action="DESELECT")
    obj.select_set(True)
    bpy.context.view_layer.objects.active=obj
    bpy.ops.export_scene.gltf(filepath=str(dest/(name+".glb")), export_format="GLB", use_selection=True,
                              export_yup=True, export_texcoords=name in player_heads, export_normals=True)
    obj.location.x=3*len(bpy.context.scene.objects)
    points.clear()
    faces.clear()
    colors.clear()
    regions.clear()

brass, iron, edge, glow = 0xbe8741,0x2f3641,0x667684,0xffcf78
column(0,0,[(-.16,.23,iron),(.07,.22,iron),(.14,.2,edge),(.18,.14,brass),(.83,.087,iron),
            (.91,.11,edge),(.96,.094,brass),(1,.048,iron),(2.81,.044,iron),
            (2.87,.082,brass),(3.01,.067,iron),(3.23,0,brass)])
for i in (-1,1):
    x=i*.67
    segment((0,0,2.82),(i*.39,0,3.04),.038,.029,iron)
    segment((i*.39,0,3.04),(x,0,3.04),.029,.022,iron)
    segment((0,0,2.58),(i*.36,0,3.01),.017,.017,brass,5)
    column(x,0,[(2.31,.008,iron),(2.42,.098,brass),(2.46,.116,iron),(2.75,.136,glow),
                (2.79,.185,brass),(2.92,.047,iron),(3.04,.026,iron)],6)
    for j in range(6):
        a=j*pi/3
        segment((x+.118*cos(a),.118*sin(a),2.46),(x+.14*cos(a),.14*sin(a),2.76),.009,.009,iron,4)
export("avenue_lamp")

red=0xa63225
column(0,0,[(-.08,.145,iron),(.085,.147,iron),(.106,.139,edge),(.13,.109,red),(.56,.116,red),
            (.58,.14,iron),(.63,.143,red),(.71,.088,red),(.74,.041,brass),(.79,.038,iron)],10)
for i in (-1,1):
    segment((0,0,.42),(.169*i,0,.42),.082,.087,red)
    segment((.169*i,0,.42),(.205*i,0,.42),.094,.073,iron)
segment((0,0,.31),(0,-.127,.31),.071,.082,brass)
export("hydrant")

for kind in ("pine","ember","ash"):
    bark=0x554039
    leaves=[0x183835,0x2c5044,0x416852,0x4b7758] if kind=="pine" else [0x63372c,0x8c4630,0xb46031,0xde8a37]
    segment((0,0,-.22),(.02,.03,2.33),.17,.092,bark,7)
    segment((.02,.03,2.32),(-.12,.04,3.94),.094,.018,bark,6)
    for j in range(11):
        a=j*2.4
        height=1.04+j*.23
        def radial(r,z): return (r*cos(a),r*sin(a),z)
        l=(4.8-height)*.31
        segment((0,0,height),radial(l*.66,height+.32),.068,.049,bark,5)
        segment(radial(l*.66,height+.32),radial(l,height+1.),.05,.008,bark,5)
        if kind!="ash":
            segment(radial(l*.77,height+.48),radial(l*.76,height+.83),l*.35,l*.59,leaves[j%2],7)
            segment(radial(l*.76,height+.83),radial(l*.66,height+1.28),l*.59,l*.29,leaves[2+j%2],7)
    if kind!="ash":segment((0,0,3.52),(0,0,4.81),.62,.23,leaves[2],7)
    export(kind)

for j in range(5):
    for i in range(2):
        x=(i-.5)*.48
        y=(j%2-.5)*.055
        col=rng.choice([0x8d795d,0xaa976e,0xb4a17a,0x756d53])
        z=j*.186
        segment((x,y,z),(x,y,z+.10),.193,.249,col,8,1.05)
        segment((x,y,z+.10),(x,y,z+.18),.249,.18,col,8,1.05)
export("barricade")

stone,light,slate = 0x87828a,0xb2a797,0x354356
column(0,0,[(-.23,.48,stone),(.14,.45,stone),(.23,.38,light),(.35,.31,stone),(.4,.35,light),
            (.5,.26,stone),(2.63,.24,stone),(2.73,.29,light),(2.85,.29,stone),(2.98,.41,light),
            (3.08,.39,stone),(3.15,.46,light),(3.34,.21,slate),(3.61,.043,brass),(3.77,0,iron)])
for i in range(8):
    x,y=.25*cos(i*pi/4),.25*sin(i*pi/4)
    segment((x,y,.5),(x*.96,y*.96,2.66),.033,.027,light,5)
export("cloister")

# A steep octagonal bell tower with louvres, gold finial and flanking spires.
column(0,0,[(-.25,1,stone),(.25,1,stone),(.42,.94,light),(4.17,.94,stone),
            (4.27,1.025,light),(4.4,1,stone),(4.52,.88,light),(5.9,.88,iron),
            (6.,1.05,light),(6.11,1.1,stone),(6.22,1.29,slate),(8.89,.156,slate),
            (9.01,.076,brass),(9.4,.047,iron),(9.71,0,brass)])
for j in range(8):
    a=j*pi/4
    x,y=.91*cos(a),.91*sin(a)
    segment((x,y,.42),(x,y,6.21),.132,.098,light,5)
    segment((x,y,6.15),(x*1.32,y*1.32,6.21),.06,.058,brass,5)
    segment((x*1.32,y*1.32,6.21),(x*.15,y*.15,8.89),.036,.016,edge,5)
    if j%2==0:
        column(x,y,[(5.81,.19,stone),(6.38,.21,light),(6.43,.28,slate),(7.45,0,slate)],6)
    b=a+pi/8
    for k in range(3):
        c=b+(k-1)*.144
        x1,y1=.842*cos(c),.842*sin(c)
        segment((x1,y1,4.63),(x1,y1,5.64+.17*(k==1)),.056,.043,glow,5)
export("belfry")

exec((Path(__file__).with_name("heads.py")).read_text(encoding="utf8"))
# Keep a grouped authoring file outside client runtime data.
(root/"build").mkdir(exist_ok=True)
project="Portraits.blend" if "--portraits" in sys.argv else "WorldKit.blend"
if "--player-heads" in sys.argv: project="PlayerHeads.blend"
bpy.ops.wm.save_as_mainfile(filepath=str(root/"build"/project))
