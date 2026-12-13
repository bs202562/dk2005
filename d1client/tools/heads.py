# Included by build_world.py after exporting the landscape kit.
# Facial profiles use local X across, -Y towards the viewer, +Z up.
def shell(profile, color, n=12):
    rows = []
    for z, w, depth, center in profile:
        rows.append([(w*sin(i*2*pi/n), center-depth*cos(i*2*pi/n), z) for i in range(n)])
    face(rows[0][::-1],color)
    for a,b in zip(rows,rows[1:]):
        for i in range(n):
            j=(i+1)%n
            face([a[i],a[j],b[j],b[i]],color)
    face(rows[-1],color)

def lock(a,b,c,width,color):
    # Curved hair tufts and swept ear tips
    p,q,r=map(Vector,(a,b,c))
    left=q+Vector((-width,0,0))
    right=q+Vector((width,0,0))
    mid=q+Vector((0,-width*.68,0))
    for u,v in [(left,mid),(mid,right),(right,left)]:
        face([p,u,v],color)
        face([r,v,u],color)

for key,skin,hair,iris,accent in [
    ("warden",0xe8ac85,0x8b3b21,0x458f97,0xb65527),
    ("ranger",0xc98e68,0x382121,0x427576,0x572c23),
    ("nocturne",0xc6b5b9,0xcac8e0,0xe8303f,0xe7ecff),
    ("verdant",0xf2ba96,0x42978c,0x26c3b3,0x68c7ac),
    ("ghoul",0x7a8363,0x332528,0xff5823,0x56332a),
    ("rebecca",0xdeb092,0xb77632,0x79a878,0xf7c46d)
]:
    shell([(-.154,.044,.05,-.056),(-.109,.094,.088,-.027),(-.038,.133,.126,-.01),
           (.038,.137,.135,0),(.106,.126,.119,.007),(.158,.076,.08,.024)],skin)
    # Cheek planes, eyebrows, eye corners, iris, ears, lips.
    for k in (-1,1):
        def sym(x,y,z): return (x*k,y,z)
        face([sym(.023,-.137,.009),sym(.088,-.114,.016),sym(.079,-.12,-.01),sym(.033,-.136,-.014)],0xffeee3)
        block(k*.054,-.132,-.002,.019,.012,.024,iris)
        block(k*.054,-.139,-.001,.011,.005,.018,0x1c1721)
        segment(sym(.019,-.138,.023),sym(.076,-.119,.038),.008,.006,0x452b29,5)
        segment(sym(.076,-.119,.038),sym(.102,-.097,.023),.006,.002,0x452b29,5)
        segment((0,-.126,-.088),sym(.043,-.114,-.088),.006,.002,0x933b41,5)
        segment(sym(.122,-.005,-.038),sym(.206 if key=="verdant" else .15,.028,.049),.023,.007,skin,6)
        segment(sym(.136,-.021,-.028),sym(.141,-.03,-.097),.009,.005,brass,6)
    face([(0,-.137,.008),(-.021,-.133,-.059),(0,-.16,-.054)],skin)
    face([(0,-.137,.008),(0,-.16,-.054),(.021,-.133,-.059)],skin)
    if key=="ghoul":
        for k in (-1,1):
            segment((.05*k,-.122,-.108),(.062*k,-.146,-.061),.018,0,0xf5e9d0,5)
            segment((.086*k,0,.08),(.178*k,.026,.201),.072,.04,0x362832,7)
            segment((.178*k,.026,.201),(.149*k,.073,.337),.042,0,0xafa18a,7)
    elif key=="rebecca":
        shell([(.063,.133,.13,.005),(.134,.17,.17,.013),(.231,.155,.144,.054),
               (.292,.096,.119,.096),(.31,.025,.026,.096)],hair)
        for i in range(-6,7):
            a=i*.243
            lock((.121*sin(a),-.116*cos(a),.072+.03*abs(sin(a))),
                 (.177*sin(a),-.162*cos(a),.193),(.045*sin(a),.092,.309),
                 .037,accent if i%2 else hair)
        for k in (-1,1):
            segment((.135*k,-.029,-.068),(.14*k,-.034,-.112),.019,0,0x62e5c0,6)
            segment((0,-.125,-.089),(.041*k,-.115,-.084),.012,.002,0x3b1228,6)
    else:
        shell([(.056,.151,.152,0),(.128,.144,.139,.012),(.169,.121,.12,.012),
               (.204,.064,.055,.018),(.208,.025,.026,.015)],hair)
        for i in range(-5,6):
            a=i*.315
            end=-.116 if abs(i)>=4 else .018+.043*rng.random()
            lock((.028*sin(a),.015,.204),(.139*sin(a),-.145*cos(a),.105),
                 (.136*sin(a)-.029,-.153*cos(a),end),.042,accent if i%3==0 else hair)
        for i in range(11):
            a=pi/2+i*pi/10
            z=-.18 if key in ("ranger","warden") else -.33
            lock((0,.026,.198),(.149*sin(a),-.155*cos(a),.072),
                 (.151*sin(a),-.19*cos(a),z+.06*rng.random()),.06,hair if i%3 else accent)
        if key in ("nocturne","verdant"):
            for k in (-1,1):
                segment((0,-.168,.053),(.143*k,-.076,.115),.014,.011,brass,5)
                segment((.137*k,-.076,.109),(.207*k,.018,.321),.036,0,brass,5)
            segment((0,-.177,.024),(0,-.18,.089),.019,.012,iris,5)
    export(key)

# Ornamental spaulder, with a flared lower rim, split shell and enamel inlay.
shell([(-.081,.157,.154,0),(-.052,.162,.159,0),(.036,.145,.14,0),
       (.102,.106,.096,0),(.139,.037,.045,0)],0x60728e,10)
shell([(-.084,.169,.166,0),(-.064,.17,.169,0),(-.05,.164,.16,0)],brass,10)
for k in (-1,1):
    segment((0,0,.146),(0,.107*k,.091),.012,.014,brass,5)
    segment((0,.107*k,.091),(0,.167*k,-.049),.014,.01,brass,5)
    segment((0,.14*k,.054),(0,.17*k,-.024),.024,.013,0xb9282e,5)
export("mantle")
