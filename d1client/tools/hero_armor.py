"""Blender 5.2 headless authoring. Run from any directory with -b -P hero_armor.py.
Coordinates here are Y up, +Z facing forward, origin at the belt.
The exported bones drive the weighted cloth, back ornaments and spine in WorldWardrobe.
"""
import bpy
from math import pi, sin, cos
from mathutils import Vector
from pathlib import Path

root = Path(__file__).resolve().parents[1]
out = root / "assets" / "World3D"
out.mkdir(parents=True, exist_ok=True)
(root / "build").mkdir(exist_ok=True)
def blender(p):
    return (p[0], -p[2], p[1])

bones = [
    ("Belt", None, (0,0,0), (0,.15,0)),
    ("Spine", "Belt", (0,.15,0), (0,.55,0)),
    ("Mantle", "Spine", (0,.44,-.19), (0,.03,-.34)),
    ("Hem", "Mantle", (0,.03,-.34), (0,-.54,-.47)),
    ("Left", "Spine", (-.14,.39,-.29), (-.74,.64,-.45)),
    ("Right", "Spine", (.14,.39,-.29), (.74,.64,-.45))
]

def weights(p):
    if part == "cape":
        v=max(0,min(1,(.47-p[1])/length))
        return [max(0,1-2*v),1-abs(2*v-1),max(0,2*v-1)]
    if part in ("Left","Right"):
        f=min(1,max(0,(abs(p[0])-.1)*3.3))
        return [1-f,f]
    t=min(1,max(0,(p[1]-.05)/.32))
    return [1-t,t]

def face(v,col):
    i=len(points)
    faces.append(tuple(range(i,i+len(v))))
    points.extend(map(blender,v))
    colors.append(col)
    keys={"cape":("Spine","Mantle","Hem"),"Left":("Spine","Left"),"Right":("Spine","Right")}.get(part,("Belt","Spine"))
    for p in v:
        influence.append(dict(zip(keys,weights(p))))

def tube(a,b,r,s,c,n=6):
    a,b=Vector(a),Vector(b)
    axis=(b-a).normalized()
    u=axis.orthogonal().normalized()
    v=axis.cross(u)
    bot=[]; top=[]
    for i in range(n):
        t=i*pi*2/n
        radial=u*cos(t)+v*sin(t)
        bot.append(a+radial*r)
        top.append(b+radial*s)
    for j in range(n):
        face([bot[j-1],bot[j],top[j]]+([top[j-1]] if s else []),c)
    if r: face(bot[::-1],c)
    if s: face(top,c)

def shell(rings,x=0,n=12):
    prev=[]
    for height,w,d,col in rings:
        ring=[(x+w*sin(i*2*pi/n),height,d*cos(i*2*pi/n)) for i in range(n)]
        if prev:
            for j in range(n): face([prev[j-1],prev[j],ring[j],ring[j-1]],col)
        prev=ring
    face(prev,col)

def cape(u,t,offset=0):
    # Taper the cloth, scallop the free edge and carry the embroidery across folds.
    w=.238+.147*t
    sag=.064*abs(u)+.053*abs(sin(2*pi*u))
    return (u*w, .47-t*(length-sag), -.246-.223*t+.061*u*u+.029*cos(4*pi*u)-offset)

def embroidery(path,width,col,offset=.009):
    for (a,b),(c,d) in zip(path,path[1:]):
        for j in range(6):
            def pt(k,v):
                t=k/6
                return cape(a+(c-a)*t+v*width,b+(d-b)*t,offset)
            face([pt(j,-1),pt(j,1),pt(j+1,1),pt(j+1,-1)],col)

def export(name):
    arm=bpy.data.armatures.new("CombatRig")
    rig=bpy.data.objects.new("CombatRig",arm)
    bpy.context.collection.objects.link(rig)
    bpy.context.view_layer.objects.active=rig
    bpy.ops.object.mode_set(mode='EDIT')
    for key,parent,start,end in bones:
        b=arm.edit_bones.new(key)
        b.head=blender(start); b.tail=blender(end)
        if parent: b.parent=arm.edit_bones[parent]
    bpy.ops.object.mode_set(mode='OBJECT')
    mesh=bpy.data.meshes.new(name)
    mesh.from_pydata(points,[],faces)
    mesh.update()
    obj=bpy.data.objects.new(name,mesh)
    bpy.context.collection.objects.link(obj)
    obj.parent=rig
    obj.modifiers.new('Weighted fittings','ARMATURE').object=rig
    groups={k[0]:obj.vertex_groups.new(name=k[0]) for k in bones}
    for i,channels in enumerate(influence):
        for k,weight in channels.items():
            if weight>.000001: groups[k].add([i],weight,'REPLACE')
    palette=list(dict.fromkeys(colors))
    for value in palette:
        mat=bpy.data.materials.new("Dye_%06X"%value)
        mat.diffuse_color=(*[((value>>shift&255)/255)**2.2 for shift in (16,8,0)],1)
        mat.use_nodes=True
        mat.node_tree.nodes["Principled BSDF"].inputs["Base Color"].default_value=mat.diffuse_color
        mesh.materials.append(mat)
    for f,c in zip(mesh.polygons,colors): f.material_index=palette.index(c)
    bpy.ops.export_scene.gltf(filepath=str(out/(name+".glb")),export_format="GLB",
        export_skins=True,export_animations=False,export_yup=True,export_normals=True)
    bpy.ops.wm.save_as_mainfile(filepath=str(root/"build"/(name+".blend")))

for race,(name,base,shadow,lit,metal,edge,gem,length) in enumerate([
    ("dawnwatch",0x234e88,0x152540,0x397baa,0x506684,0xf2b755,0x56e4ff,1.02),
    ("vesper",0x821938,0x30182e,0xc7364c,0x4a304b,0xc9ad95,0xff214d,1.17),
    ("iris",0x11716d,0x123448,0x43bab0,0x225464,0xe7b555,0x97ffde,.84)
]):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    points=[];faces=[];colors=[];influence=[]
    part="body"
    shell([(-.08,.21,.16,metal),(.03,.188,.146,shadow),(.19,.184,.135,base),
        (.343,.276,.183,metal),(.449,.257,.15,metal),(.505,.125,.11,edge)])
    shell([(-.064,.207,.166,edge),(-.048,.211,.166,edge),(.026,.207,.158,shadow),(.04,.208,.16,edge)])
    for k in range(3):
        y=.074+k*.064
        shell([(y,.205+.014*k,.153+.008*k,shadow),(y+.009,.211+.014*k,.159+.008*k,edge),
               (y+.06,.201+.014*k,.151+.008*k,metal)])
    for i in [-1,1]:
        x=i*.278
        # Each silhouette has different negative spaces, even without its dyes.
        if race==0:
            shell([(.286,.191,.188,shadow),(.306,.208,.206,edge),(.338,.208,.205,metal),
                   (.353,.194,.191,shadow),(.373,.223,.217,edge),(.464,.202,.202,base),
                   (.523,.17,.177,metal),(.571,.097,.119,edge),(.59,.04,.046,metal)],x,10)
            for side in [-1,1]:
                tube((x,.45,.18*side),(x,.45,.228*side),.065,.051,edge,8)
                tube((x,.45,.23*side),(x,.45,.256*side),.041,0,gem,7)
                for j in range(3):
                    u=x+i*(.079+.036*j)
                    tube((u,.42,.198*side),(u,.432+.023*j,.2*side),.014,.009,edge,5)
            tube((x,.565,0),(x+i*.068,.622,-.044),.076,.044,metal,7)
        if race==1:
            shell([(.292,.18,.179,shadow),(.319,.201,.19,edge),(.396,.163,.165,metal),
                   (.476,.176,.195,metal),(.521,.122,.152,shadow)],x,8)
            for j in range(3):
                a=(x-.024*i,.435,.177-.115*j)
                b=(x+.217*i,.392,.124-.119*j)
                tip=(x+i*(.268-.036*j),.74-.048*j,-.016-.094*j)
                ridge=(x+.12*i,.524,.241-.117*j)
                face([a,ridge,tip],lit if j==0 else shadow)
                face([b,tip,ridge],metal)
                face([a,b,ridge],base)
                tube(a,tip,.023,.003,edge,4)
                tube(tip,b,.005,.023,edge,4)
            tube((i*.13,.456,0),(i*.207,.667,-.127),.053,.012,base,5)
        if race==2:
            shell([(.31,.129,.155,metal),(.329,.151,.165,edge),
                   (.432,.159,.166,metal),(.5,.094,.12,base)],x,8)
            for j in range(4):
                y=.237+.085*j
                a=(x-.072*i,y+.089,.12)
                b=(x+.027*i,y,.198)
                tip=(x+i*(.187+.018*j),y+.201,.048)
                c=(x+.064*i,y+.104,.198)
                face([a,b,c],base)
                face([b,tip,c],lit)
                face([c,tip,a],metal)
                tube(b,tip,.016,.002,edge,5)
                tube(c,tip,.009,.001,gem,4)
        tube((.218*i,.426,.117),(0,.269,.195),.018,.014,edge)
        tube((.179*i,.326,.134),(0,.226,.182),.012,.012,edge)
        # Lapped tassets over the hip seams.
        for j in range(3):
            h=.024-.071*j
            u=i*(.172+.021*j)
            a=(u-.078*i,h,.157)
            b=(u+.042*i,h,.078)
            tip=(u+.043*i,h-.13,.174)
            c=(u-.081*i,h-.091,.197)
            face([a,b,tip,c],base if race!=1 else metal)
            tube(c,tip,.011,.012,edge,5)
            tube(b,tip,.014,.006,edge,4)
        tube((i*.167,.011,0),(i*.234,-.214,.027),.099,.079,metal,7)
        tube((i*.229,-.182,.024),(i*.238,-.211,.026),.085,.087,edge,7)
    tube((0,.36,.17),(0,.36,.225),.081,.064,edge,6)
    tube((0,.36,.226),(0,.36,.264),.057,0,gem,6)
    tube((0,-.006,.155),(0,-.006,.202),.058,.046,edge,6)
    part="cape"
    for j in range(16):
        for k in range(16):
            u=(k-8)/8;t=j/16
            color=base
            if k in (0,15): color=shadow
            elif k in (1,14):color=lit
            elif k in (4,11):color=shadow
            if j==15:color=edge
            face([cape(u,t),cape(u+.125,t),cape(u+.125,t+.0625),cape(u,t+.0625)],color)
    for i in [-1,1]:
        embroidery([(i*.91,0),(i*.91,.98)],.022,edge)
        embroidery([(0,.254),(i*.34,.397),(0,.654)],.041,edge)
        for j in range(3):
            embroidery([(i*(.77-j*.075),.209+j*.107),(i*.48,.353+j*.088),(i*.23,.313+j*.101)],.047,edge)
        embroidery([(0,.36),(i*.143,.417),(0,.517)],.082,gem,.018)
        embroidery([(0,.654),(i*.095,.707),(0,.805)],.025,edge)
    if race:
        for i in [-1,1]:
            part="Left" if i<0 else "Right"
            rootp=(i*.13,.43,-.327)
            if race==1:
                hook=(i*.61,.739,-.46)
                tube(rootp,hook,.051,.028,shadow,6)
                tube(hook,(i*.665,.85,-.484),.034,0,edge,5)
                prev=hook
                for j in range(5):
                    u=j*.25
                    tip=(i*(1.012-.545*u+.082*sin(u*pi)),.815-1.074*u,-.5-.126*u)
                    notch=Vector(prev).lerp(Vector(tip),.53)+Vector((-i*.089,.043,.024))
                    face([rootp,prev,notch],base)
                    face([rootp,notch,tip],lit if j%2 else base)
                    tube(rootp,tip,.025,.004,shadow,4)
                    tube(prev,notch,.012,.009,edge,4)
                    tube(notch,tip,.009,.003,edge,4)
                    prev=tip
            else:
                for j in range(6):
                    t=j/5
                    tip=(i*(.751+.183*sin(pi*t)-.26*t),.997-t*1.14,-.52-.14*t)
                    m=Vector(rootp).lerp(Vector(tip),.63)
                    a=m+Vector((i*.054,.113,.029)); b=m-Vector((i*.05,.114,.029))
                    ridge=m+Vector((0,0,-.087))
                    for l,r,col in [(a,ridge,lit),(ridge,b,base)]:
                        face([rootp,l,r],col)
                        face([l,tip,r],gem if j%3==0 and l==a else col)
                    tube(rootp,a,.018,.012,edge,4)
                    tube(a,tip,.013,.002,edge,4)
                    tube(rootp,ridge,.011,.008,gem,4)
    export(name)
