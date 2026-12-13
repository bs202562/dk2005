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

# UV (0,0) is reserved for plain dye. The atlas split follows the actual
# source image. Keep a gutter for distant mip levels.
def sigil(u,v):
    top,bottom=((.018,.464) if race<2 else (.496,.982))
    return (.5*(race%2)+.015+.47*u,top+(bottom-top)*v)

def face(v,col,uv=None):
    i=len(points)
    faces.append(tuple(range(i,i+len(v))))
    points.extend(map(blender,v))
    colors.append(col)
    texcoords.extend(uv if uv else [(0.,0.)]*len(v))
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
    w=.238+(.178,.207,.141)[race]*t
    if race==0:
        sag=.13*abs(u)**3+.026*abs(sin(2*pi*u))
    elif race==1:
        # A long outer pair of crimson tails, a central point and two cuts.
        sag=.158*abs(sin(1.5*pi*u))+.046*abs(sin(4*pi*u))
    else:
        sag=.18*abs(u)+.105*abs(sin(2*pi*u))
    return (u*w, .47-t*(length-sag), -.246-.223*t+.061*u*u+.029*cos(4*pi*u)-offset)

def stitch(path,width,col,offset=.015):
    # Stroke in both UV directions on the pleated surface. Horizontal
    # runs need a perpendicular with non-zero vertical extent too.
    for (a,b),(c,d) in zip(path,path[1:]):
        v=Vector((c-a, (d-b)*3)).normalized()
        count=max(1,round(max(abs(c-a)*11,abs(d-b)*18)))
        def pt(k,sign):
            t=k/count
            return cape(a+(c-a)*t-sign*v.y*width,b+(d-b)*t+sign*v.x*width/3,offset)
        for j in range(count):
            face([pt(j,-1),pt(j,1),pt(j+1,1),pt(j+1,-1)],col)

def crest():
    # Laid over the folded fabric only at the edges. The central motif is
    # painted directly on the skinned surface so it never floats or clips.
    for i in (-1,1):
        stitch([(i*.92,.03),(i*.92,.926),(i*.71,.875),(i*.54,.944),(0,.898)],.021,edge)
        stitch([(i*.78,.10),(i*.78,.78),(i*.61,.829),(0,.856)],.011,lit)
        for j in range(5):
            t=.16+j*.142
            stitch([(i*.84,t),(i*.875,t+.024),(i*.84,t+.053),(i*.805,t+.024),(i*.84,t)],.014,edge)
        stitch([(i*.61,.852),(i*.34,.882),(0,.863)],.018,edge)
    # Narrow fluted tips move with the bottom of the cloak.
    for i in (-1,0,1):
        p=Vector(cape(.68*i,.985,.01))
        q=p+Vector((.018*i,-.044,-.007))
        tube(p,q,.023,.013,edge,6)
        tube(q,q+Vector((.009*i,-.052,0)),.018,0,gem,5)

def gorget():
    # Convex chest plate. The rim follows the same curved rows as the
    # enameled front, and narrows to a different point for each faction.
    def relief(x,t):
        w=(.178,.16,.151)[race]*(1-(.40,.61,.45)[race]*t**3)
        y=.437-.253*t+abs(x)**2*(.018+.061*t)
        z=.28-.064*x*x-.043*t+.014*cos(pi*t)
        return (x*w,y,z)
    for j in range(4):
        for k in range(6):
            corners=[(k/6,j/4),(k/6,(j+1)/4),((k+1)/6,(j+1)/4),((k+1)/6,j/4)]
            face([relief(u*2-1,v) for u,v in corners],base,[sigil(u,v) for u,v in corners])
    for sign in (-1,1):
        pts=[relief(sign*u/3,0) for u in range(4)]+[relief(sign,t/4) for t in range(1,5)]+[relief(sign*u/3,1) for u in (2,1,0)]
        for a,b in zip(pts,pts[1:]):
            tube(a,b,.013,.013,edge,5)
            face([a,b,(b[0]*.9,b[1],.142),(a[0]*.9,a[1],.142)],metal)
        # Scalloped side panels continue the relief down to the sash.
        for j in range(3):
            x=(.163+.017*j)*sign
            y=.19-j*.061
            a=(x*.43,y+.036,.185)
            b=(x,y+.041,.13)
            c=(x+sign*(.039 if race==2 else .018),y-.023,.148)
            d=(x*.5,y-.039,.189)
            face([a,b,c,d],base if j%2 else metal)
            tube(d,c,.012,.009,edge,4)
    tube((0,.186,.22),(0,.128,.214),.037,.011,gem,6)

def fauld(i):
    # Side curtains have different lengths, borders and silhouettes. The
    # front stays open for the forward knee on the long stride.
    count=(2,3,4)[race]
    for j in range(count):
        x=(.151+.061*j)*i
        h=(.219,.384,.287)[race]*(1-.16*j)
        a=(x-.06*i,.017,.163-.027*j)
        b=(x+.044*i,.029,.113-.048*j)
        mid=(x+.044*i,-.096,.198-.051*j)
        tip=(x+i*(.041 if race==0 else .088+.017*j),-h,.216-.064*j)
        low=(x-.038*i,-h*(.86 if race==0 else .48),.216-.033*j)
        face([a,b,mid],lit if race==2 else metal)
        face([a,mid,tip,low],base if race!=1 else shadow)
        face([mid,b,tip],metal if race!=2 else lit)
        tube(low,tip,.012,.009,edge,5)
        tube(b,tip,.013,.007,edge,5)
        if race!=0:
            tube(mid,tip,.01,.002,gem if race==2 else lit,4)
    if race==0:
        # Side strapping and small gilded buckle.
        for j in range(2):
            tube((.139*i,-.03-.065*j,.205),(.249*i,-.032-.058*j,.139),.013,.012,edge,5)
        tube((.191*i,-.087,.17),(.191*i,-.087,.202),.029,.026,edge,6)

def pinion(i,j):
    # Curved enameled lames on the two shoulder guards, front and back.
    x=.281+.048*j
    y=.39+.047*j
    for side in (-1,1):
        foot=(x*i,y,side*(.212-.009*j))
        bend=((x+.066)*i,y+.09,side*(.255-.026*j))
        tip=((.52+.046*j)*i,.497+.094*j,side*.068)
        inner=((x+.084)*i,y+.014,side*.196)
        face([foot,inner,bend],base)
        face([inner,tip,bend],metal)
        face([foot,bend,tip],lit)
        tube(foot,bend,.012,.009,edge,4)
        tube(bend,tip,.009,.002,edge,4)

def web(rootp,a,b,j):
    # Billow each membrane between its spars. The darker inner pleat
    # blends into two rings of progressively brighter transmitted light.
    pivot=Vector(rootp)
    left=Vector(a)
    right=Vector(b)
    for k in range(4):
        def sample(t,u):
            p=pivot.lerp(left.lerp(right,u),t)
            p.z-=sin(pi*t)*sin(pi*u)*.06
            return p
        for m in range(3):
            x=m/3
            y=(m+1)/3
            u=k/4
            v=(k+1)/4
            face([sample(x,u),sample(x,v),sample(y,v),sample(y,u)],
                (0x491630,0x761335,base)[m] if k in (0,3) else (0x671631,base,0xb02841 if j%2 else lit)[m])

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
    atlas=mesh.uv_layers.new(name="Insignia")
    for loop in mesh.loops:
        u,v=texcoords[loop.vertex_index]
        atlas.data[loop.index].uv=(u,1-v)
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
    points=[];faces=[];colors=[];influence=[];texcoords=[]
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
            for j in range(3): pinion(i,j)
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
        # Gilded overlapping breastplate with a raised central ridge.
        for j in range(3):
            y=.4-j*.047
            a=(i*(.223-j*.023),y,.157)
            b=(i*(.158-j*.018),y+.011,.196)
            c=(0,y-.089,.22)
            d=(i*(.1-j*.012),y-.059,.206)
            face([a,b,c,d],(lit,base,metal)[j])
            tube(a,d,.01,.008,edge,4)
            tube(d,c,.009,.006,edge,4)
        tube((.218*i,.426,.117),(0,.269,.195),.018,.014,edge)
        tube((.179*i,.326,.134),(0,.226,.182),.012,.012,edge)
        fauld(i)
        tube((i*.167,.011,0),(i*.234,-.214,.027),.099,.079,metal,7)
        tube((i*.229,-.182,.024),(i*.238,-.211,.026),.085,.087,edge,7)
    gorget()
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
            # Map from a regular unposed parameter grid. Keep UV seams on
            # the existing hem rows so an ordinary dye never interpolates
            # into a painted panel on a neighbouring triangle.
            uv=None
            start,stop=((3,13),(5,14),(4,14))[race]
            if 2<=k<14 and start<=j<stop:
                uv=[sigil((k+dx-2)/12,(j+dy-start)/(stop-start)) for dx,dy in [(0,0),(1,0),(1,1),(0,1)]]
            face([cape(u,t),cape(u+.125,t),cape(u+.125,t+.0625),cape(u,t+.0625)],color,uv)
    crest()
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
                    web(rootp,prev,notch,j)
                    web(rootp,notch,tip,j)
                    inset=Vector(rootp).lerp(Vector(tip),.68)
                    inset.z-=.024
                    tube(inset,tip,.014,.003,edge,5)
                    claw=Vector(tip)+Vector((i*(.083-.07*u),-.14*u,-.042))
                    tube(tip,claw,.027,0,edge,5)
                    tube(rootp,tip,.025,.004,shadow,4)
                    tube(prev,notch,.012,.009,edge,4)
                    tube(notch,tip,.009,.003,edge,4)
                    prev=tip
            else:
                # Narrow inner petals between the main emerald vanes.
                for j in range(5):
                    t=(j+.5)/5
                    tip=Vector((i*(.645+.188*sin(pi*t)-.25*t),.92-t*1.15,-.619-.14*t))
                    mid=Vector(rootp).lerp(tip,.53)
                    a=mid+Vector((.075*i,.062,0))
                    b=mid-Vector((.06*i,.11,0))
                    c=mid+Vector((0,0,-.066))
                    face([rootp,a,tip,c],0x237e76)
                    face([rootp,b,tip,c],0x57b592)
                    tube(rootp,c,.017,.014,edge,5)
                    tube(c,tip,.014,.001,edge,5)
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
                    tube(ridge,tip,.009,.002,edge,4)
                    if j>=4:
                        tail=Vector(tip)+Vector((.082*i,-.18,-.024))
                        tube(tip,tail,.035,0,gem,5)
    export(name)
