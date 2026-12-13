"""Build the five playable body shapes and fitted garment shells in Blender.

Run blender -b --factory-startup --python-exit-code 1 -P tools/player_forms.py
Positions are in game space relative to the waist; +Z faces the camera.
Each UDIM column identifies a separately selectable surface in WorldBody.inl.
All parts share a bind pose. The UI can swap layers without reskinning.
"""
from pathlib import Path
from math import cos, sin, pi
import bpy

root = Path(__file__).resolve().parents[1]
out = root / 'assets' / 'World3D'
studio = root / 'build' / 'tailor'
studio.mkdir(parents=True, exist_ok=True)
out.mkdir(parents=True, exist_ok=True)

# Index order is also checked on import. The bind rig is symmetric.
parts = [
    ('Neck',0xd49979), ('Linen',0xddd3b1), ('Drawers',0x48404a),
    ('UpperArm',0xdca27e), ('Forearm',0xd49979), ('Thigh',0xd49979),
    ('Shin',0xd49979), ('Foot',0xc6896d), ('Waistband',0x5f4232),
    ('Jerkin',0x38567b), ('Cuirass',0x657791), ('Sleeve',0x435a79),
    ('Cuff',0x3b495e), ('Breeches',0x535b70), ('Chausses',0x485264),
    ('Shank',0x503932), ('Shoe',0x65493a), ('Sole',0x332421),
    ('Gauntlet',0x5c7286), ('Palm',0xd79e7e), ('Glove',0x504038),
    ('Shoulder',0xdca27e), ('KnitTrim',0x957452), ('ShortTrim',0x88573c),
    ('Elbow',0xd3997e), ('Knee',0xd49979), ('Beltline',0x594635),
]
def xyz(p):
    return p[0],-p[2],p[1]

def joint_mix(a,b,t):
    t=max(0.,min(1.,t))
    return {a:1.-t,b:t}

def spine(h):
    return joint_mix('Root','Spine',(h-.04)/.32)

def sweep(piece,rows,weights,sides=12,x=0.,pleat=0.,bias=0.,seal=True):
    """Loft elliptical sections. Extra fields give forward offset and front lift."""
    start=len(vertices)
    col=next(k for k,s in enumerate(parts) if s[0]==piece)
    h0,h1=rows[0][0],rows[-1][0]
    def vertex(y,w,d,z,peak,u):
        # Subtle fluting sits in the bind mesh, so cloth grain stays attached.
        a=u*pi*2
        f=cos(a)
        rib=pleat*cos(8*a)
        xx=x+(w+rib)*sin(a)
        zz=z+(d+rib)*f+peak*max(0,f)**3
        yy=y+bias*f
        vertices.append(xyz((xx,yy,zz)))
        skin.append(weights(y))
        # Unwrap the front smoothly and put the UV seam at the back.
        tex.append((col+.02+.96*(u+.5),.015+.97*((y-h0)/(h1-h0))))
    for j,row in enumerate(rows):
        h,w,d,z,peak=(*row,*[0.]*(5-len(row)))
        offset=len(vertices)
        for i in range(sides+1):
            vertex(h,w,d,z,peak,i/sides-.5)
            if i and j:
                b=offset+i
                faces.append((b-sides-2,b-sides-1,b,b-1))
                group.append(col)
    if seal:
        faces.extend([tuple(reversed(range(start,start+sides))),tuple(range(offset,offset+sides))])
        group.extend([col,col])

def create(name,female,race,waist,rib,pelvis,shoulder,arm,leg):
    global vertices,faces,tex,skin,group
    vertices=[]; faces=[]; tex=[]; skin=[]; group=[]
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bones=[('Root',None,(0,0,0),(0,.155,0)),('Spine','Root',(0,.155,0),(0,.59,0))]
    # Heads are 245 mm tall. Shoulder girdle, iliac crest, knee and heel
    # sit at 1.453, 1.00, .510, .006 metres in the resting pose.
    w,r,p=waist,rib,pelvis
    d=.097 if female else .112
    chest=.031 if female else .015
    sweep('Neck',[(.429,.124,.082),(.497,.094,.062),(.55,.066,.061),
        (.58,.055,.054,.004),(.645,.054,.058,.009),(.672,.063,.061,.012)],spine,18)
    torso=[(-.032,p*.782,d*.80,-.003),(-.004,p*.866,d*.84,-.004),
           (.051,p*.902,d*.925),(.097,w+.009,d*.91),(.146,w,d*.904),
           (.209,w+.005,d*.957),(.262,w+.017,d*.962),(.31,r*.906,d*.986,.002,chest*.38),
           (.361,r*.956,d*1.048,.004,chest),(.40,r*.988,d*1.021,.006,chest),
           (.427,r,d*.99,.005,chest*.65),(.464,r*.983,d*.893,.001,chest*.32),
           (.495,r*.935,d*.794),(.514,r*.82,d*.662),(.535,r*.573,d*.588),(.55,.068,.054)]
    sweep('Linen',torso,spine,24,pleat=.001)
    sweep('KnitTrim',[(.515,r*.817,d*.69),(.527,r*.708,d*.642),(.548,.074,.06)],spine,20)
    sweep('Drawers',[(-.117,p*.839,d*.844),(-.088,p*.946,d+.007,-.005),
        (-.037,p+.003,d+.013,-.012),(.009,p,d+.004,-.006),(.04,p*.93,d+.002)],spine,22)
    sweep('Waistband',[(.017,p+.004,d+.013),(.039,p*.955,d+.009),(.055,p*.939,d+.003)],spine,20)
    for mode in (0,1):
        layer=[]
        for j,(h,width,depth,*tail) in enumerate(torso):
            z,front=(*tail,*[0.]*(2-len(tail)))
            pad=(.009 if j<6 else .012) + mode*(.009 if j<6 else .017)
            layer.append((h+(j==15)*.009,width+pad,depth+pad*.87,z,front+.005*mode))
        sweep('Cuirass' if mode else 'Jerkin',layer,spine,24,pleat=.0016 if not mode else 0)
    sweep('Beltline',[(-.118,p*.82,d*.905),(-.084,p+.009,d+.012),(-.037,p+.015,d+.023,-.014),
        (.017,p+.011,d+.026),(.051,p*.96,d+.016)],spine,20)
    for i,s in [(-1,'L'),(1,'R')]:
        x=shoulder*i
        xx=i*.091
        A,B,C,D,E,F=[n+s for n in ('Arm','Wrist','Hand','Thigh','Calf','Foot')]
        bones.extend([
            (A,'Spine',(x,.493,0),(x,.175,0)),(B,A,(x,.175,0),(x,-.085,0)),
            (C,B,(x,-.085,0),(x,-.26,0)),(D,'Root',(xx,-.022,0),(xx,-.45,0)),
            (E,D,(xx,-.45,0),(xx,-.875,0)),(F,E,(xx,-.875,0),(xx,-.875,.179))])
        def sleeve(h):
            if h>.43: return joint_mix(A,'Spine',(h-.43)*5.55)
            return joint_mix(B,A,(h-.119)/.109)
        def glove(h): return joint_mix(C,B,(h+.112)/.059)
        def pants(h):
            if h>-.14: return joint_mix(D,'Root',(h+.14)*6.)
            return joint_mix(E,D,(h+.512)/.127)
        def ankle(h): return joint_mix(F,E,(h+.887)/.065)
        def scale(rows,f):
            return [(h,f*w,f*d,*tail) for h,w,d,*tail in rows]
        # Anatomical sections. Triceps recede into the back of the elbow.
        # The deltoid bridges the joint and the base of the collarbone.
        upper=[(.167,.038,.041),(.204,.041,.043),(.247,.044,.052),
               (.301,.048,.057,.004),(.335,.051,.061,.003),(.372,.049,.056),
               (.406,.051,.057,-.004),(.443,.061,.062,-.005),
               (.486,.064,.062),(.508,.056,.057),(.521,.033,.046)]
        lower=[(-.101,.029,.026),(-.071,.031,.029),(-.04,.032,.031),
               (.018,.038,.036),(.068,.045,.042,.003),(.111,.048,.046),
               (.151,.044,.043),(.191,.038,.041)]
        sweep('UpperArm',scale(upper,arm),sleeve,14,x)
        sweep('Shoulder',scale([(.407,.05,.059),(.442,.06,.067),(.469,.067,.071),
               (.492,.065,.069),(.517,.051,.059),(.531,.037,.043),(.537,.019,.034)],arm),sleeve,16,x)
        sweep('Elbow',scale([(.137,.038,.039),(.16,.045,.044,-.004),(.177,.044,.048,-.005),(.205,.04,.039)],arm),sleeve,12,x)
        sweep('Forearm',scale(lower,arm),sleeve,14,x)
        sweep('Sleeve',scale(upper,arm*1.21),sleeve,16,x,pleat=.0025)
        sweep('Cuff',scale(lower,arm*1.22),sleeve,16,x,pleat=.0025)
        sweep('Gauntlet',scale([(-.115,.039,.037),(-.067,.041,.04),(-.033,.044,.046),(.024,.054,.055),
                    (.099,.065,.064),(.151,.059,.061),(.177,.049,.051)],arm),sleeve,14,x)
        palm=[(-.195,.013,.029),(-.182,.019,.041),(-.163,.023,.044),
              (-.128,.025,.039),(-.101,.023,.033),(-.079,.027,.03),(-.072,.028,.029)]
        sweep('Palm',scale(palm,arm),glove,12,x)
        sweep('Glove',scale(palm,arm*1.21),glove,12,x)
        thigh=[(-.471,.049,.051),(-.437,.057,.061),(-.404,.057,.064,.004),
               (-.37,.065,.073,.009),(-.32,.071,.079,.012),(-.24,.081,.088,.011),
               (-.182,.089,.099,.007),(-.127,.091,.109,-.002),(-.081,.09,.114,-.012),
               (-.037,.081,.112,-.017),(.005,.07,.095,-.017),(.024,.065,.085,-.014)]
        calf=[(-.895,.033,.042),(-.865,.035,.045),(-.822,.032,.039,-.002),
              (-.754,.036,.045,-.004),(-.684,.045,.056,-.009),(-.623,.056,.063,-.016),
              (-.582,.059,.065,-.018),(-.543,.058,.062,-.016),(-.497,.049,.053,-.007),
              (-.463,.049,.055),(-.438,.05,.052)]
        sweep('Thigh',scale(thigh,leg),pants,16,xx)
        sweep('Knee',scale([(-.506,.042,.044),(-.469,.054,.059,.004),(-.447,.056,.062,.006),
                            (-.423,.056,.061,.005),(-.394,.054,.052)],leg),pants,14,xx)
        sweep('Shin',scale(calf,leg),pants,16,xx)
        sweep('Drawers',scale([(-.259,.085,.094,.009),(-.19,.094,.106),(-.122,.097,.114,-.003),
                 (-.08,.098,.122,-.012),(-.042,.092,.115,-.013),(.009,.074,.102,-.012)],leg),pants,16,xx)
        sweep('ShortTrim',scale([(-.265,.088,.097,.009),(-.243,.091,.1,.009)],leg),pants,16,xx)
        sweep('Breeches',scale(thigh,leg*1.114),pants,16,xx,pleat=.0023)
        sweep('Chausses',scale(calf,leg*1.16),pants,14,xx,pleat=.0022)
        sweep('Shank',scale([(-.923,.046,.053),(-.86,.048,.057),(-.827,.047,.05),
            (-.775,.049,.057),(-.71,.056,.065,-.008),(-.622,.071,.078,-.014),
            (-.558,.074,.081,-.011),(-.51,.069,.074,-.009),(-.487,.063,.066)],leg),ankle,16,xx)
        foot=[(-.954,.043,.098,.048),(-.946,.052,.118,.061),(-.928,.052,.125,.069),
              (-.911,.048,.118,.06),(-.895,.041,.078,.019),(-.874,.04,.056,.006),(-.841,.033,.042)]
        sweep('Foot',scale(foot,leg),ankle,16,xx)
        sweep('Sole',scale([(-.955,.053,.126,.065),(-.949,.061,.136,.065),(-.927,.063,.14,.065)],leg),ankle,16,xx)
        sweep('Shoe',scale(foot[1:],leg*1.18),ankle,16,xx)
    rigdata=bpy.data.armatures.new('Body')
    rig=bpy.data.objects.new(name,rigdata)
    bpy.context.collection.objects.link(rig)
    bpy.context.view_layer.objects.active=rig
    bpy.ops.object.mode_set(mode='EDIT')
    for key,parent,a,b in bones:
        bone=rigdata.edit_bones.new(key)
        bone.head=xyz(a);bone.tail=xyz(b)
        if parent: bone.parent=rigdata.edit_bones[parent]
    bpy.ops.object.mode_set(mode='OBJECT')
    mesh=bpy.data.meshes.new('Body and garment layers')
    mesh.from_pydata(vertices,[],faces)
    uv=mesh.uv_layers.new(name='WearLayer')
    for lp in mesh.loops: uv.data[lp.index].uv=tex[lp.vertex_index]
    mesh.update()
    obj=bpy.data.objects.new(name+' fittings',mesh)
    bpy.context.collection.objects.link(obj)
    obj.parent=rig
    obj.modifiers.new('Tailoring','ARMATURE').object=rig
    groups={k[0]:obj.vertex_groups.new(name=k[0]) for k in bones}
    for k,channels in enumerate(skin):
        assert abs(sum(channels.values())-1)<.0001
        for key,v in channels.items():
            if v>0: groups[key].add([k],v,'REPLACE')
    for key,value in parts:
        mat=bpy.data.materials.new(key)
        mat.diffuse_color=(*[((value>>shift&255)/255)**2.2 for shift in (16,8,0)],1)
        mesh.materials.append(mat)
    for f,idx in zip(mesh.polygons,group):
        f.material_index=idx
        f.use_smooth=len(f.vertices)==4
    bpy.ops.export_scene.gltf(filepath=str(out/(name+'.glb')),export_format='GLB',
        export_skins=True,export_animations=False,export_yup=True,export_normals=True)
    # Open the editable blend with the base visible. Alt-H in Edit mode
    # reveals all garment patterns for editing by material slot.
    bpy.context.view_layer.objects.active=obj
    obj.select_set(True)
    for f,idx in zip(mesh.polygons,group):
        f.hide=idx in (9,10,11,12,13,14,15,16,17,18,20,26)
    bpy.ops.wm.save_as_mainfile(filepath=str(studio/(name+'.blend')))

for profile in [
    ('watchman',False,0,.148,.192,.166,.189,1.05,.99),
    ('watchwoman',True,0,.114,.158,.17,.162,.835,.953),
    ('nightlord',False,1,.132,.179,.156,.178,.958,.929),
    ('nightlady',True,1,.109,.151,.167,.157,.791,.932),
    ('dryad',True,2,.106,.152,.159,.158,.812,.914),
]:
    create(*profile)
