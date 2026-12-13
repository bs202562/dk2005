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
    # A continuous jaw, cheeks and temples. Recess eyes under a shaped
    # brow and paint in dark lower planes that remain legible at game scale.
    def tint(c,f):
        return sum(min(255,round(((c>>i)&255)*f))<<i for i in (0,8,16))
    angular=key in ("ghoul","ranger","nocturne")
    shell([(-.152,.037,.05,-.066),(-.125,.084 if angular else .067,.086,-.042),
           (-.087,.107 if angular else .096,.103,-.027),(-.035,.128,.119,-.014),
           (-.008,.133,.121,-.007),(.043,.132,.125,-.006),(.11,.126,.125,.004),
           (.165,.074,.077,.009)],skin,16)
    outline=0x301b24 if key!="nocturne" else 0x441c38
    for k in (-1,1):
        def sym(x,y,z): return (x*k,y,z)
        def patch(coords,col):
            face([sym(*p) for p in coords],col)
        patch([(.012,-.14,.018),(.085,-.119,.033),(.108,-.096,.007),
               (.065,-.125,-.022),(.026,-.14,-.016)],tint(skin,.68))
        patch([(.018,-.144,.008),(.096,-.121,.021),(.078,-.129,-.013),(.031,-.143,-.018)],outline)
        patch([(.025,-.146,.004),(.087,-.126,.012),(.074,-.134,-.01),(.034,-.146,-.013)],0xffe7ce)
        segment(sym(.052,-.143,-.001),sym(.052,-.151,-.001),.014,.012,iris,8)
        segment(sym(.052,-.152,.001),sym(.052,-.154,.001),.0075,.006,outline,6)
        segment(sym(.047,-.155,.005),sym(.047,-.157,.005),.0035,.003,0xfffbdd,5)
        patch([(.017,-.144,.015),(.022,-.145,.03),(.083,-.122,.046),
               (.104,-.102,.025),(.079,-.123,.032)],outline)
        patch([(.038,-.135,-.032),(.108,-.09,-.017),(.094,-.089,-.057)],tint(skin,1.015))
        patch([(.092,-.09,-.061),(.123,-.061,-.018),(.093,-.063,-.092)],tint(skin,.89))
        patch([(0,-.139,-.085),(.019,-.14,-.082),(.042,-.132,-.086),
               (.018,-.14,-.094),(0,-.142,-.094)],0x743139)
        patch([(0,-.142,-.094),(.03,-.138,-.092),(.012,-.141,-.1),
               (0,-.142,-.101)],0xc2786c if key!="ghoul" else 0x755946)
        ear=.235 if key in ("verdant","nocturne") else .163
        patch([(.117,-.008,-.054),(ear,.044,.069),(.127,-.021,.024)],tint(skin,1.05))
        patch([(.128,-.019,-.04),(ear*.93,.029,.049),(.14,-.016,.004)],tint(skin,.66))
        if key not in ("ghoul","ranger"):
            segment(sym(.136,-.021,-.028),sym(.141,-.03,-.082),.012,.009,brass,6)
            segment(sym(.141,-.03,-.079),sym(.142,-.033,-.115),.014,0,iris,5)
        if key=="ranger":
            patch([(.091,-.092,-.06),(.074,-.123,-.111),(.018,-.139,-.129),
                   (0,-.127,-.118),(0,-.122,-.156),(.076,-.088,-.14)],0x62372b)
            patch([(.096,-.122,.044),(.072,-.14,-.011),(.06,-.137,-.048),
                   (.079,-.135,-.009)],0x984737)
        if key=="nocturne":
            segment(sym(.031,-.136,-.088),sym(.032,-.142,-.116),.008,0,0xfff3e2,5)
    face([(0,-.141,.008),(-.023,-.136,-.061),(0,-.166,-.054)],tint(skin,.82))
    face([(0,-.141,.008),(0,-.166,-.054),(.023,-.136,-.061)],tint(skin,1.08))
    face([(0,-.166,-.054),(-.023,-.136,-.061),(.023,-.136,-.061)],tint(skin,.6))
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
               (.219,.086,.081,.035),(.238,.046,.052,.041)],hair)
        # The ranger has a windswept quiff, the vampire a swept-back
        # widow's peak and the sylph a high, split leaf-shaped crest.
        for i in range(-7,8):
            a=i*.224
            side=sin(a)
            end=-.104 if abs(i)>=6 else .056+.042*rng.random()
            sweep=-.049
            height=.223+.031*rng.random()
            if key=="ranger":
                sweep=.065
                end=.068+.036*side if abs(i)<6 else -.085
                height+=.019
            if key=="nocturne":
                end=.061+.055*abs(side) if abs(i)<6 else -.169
                sweep=.053*side
            if key=="verdant":
                height+=.055*(1-abs(side))
                sweep=.011
            lock((.085*side+sweep,.06,height),(.163*side,-.164*cos(a),.135),
                 (.146*side+sweep*.56,-.158*cos(a),end),.037,accent if i%3==0 else hair)
            lock((.071*side+sweep,.047,height),(.163*side,-.168*cos(a),.134),
                 (.149*side+sweep*.56,-.16*cos(a),end+.01),.009,tint(accent,1.23))
        for i in range(15):
            a=pi/2+i*pi/14
            z=-.157 if key in ("ranger","warden") else -.342
            lock((.067*sin(a),.061,.229),(.167*sin(a),-.192*cos(a),.073),
                 (.172*sin(a),-.232*cos(a),z+.075*rng.random()),.055,hair if i%3 else accent)
        if key=="verdant":
            for k in (-1,1):
                for j in range(3):
                    lock((.123*k,-.069,.109),(.174*k,.019+j*.036,.22-j*.032),
                         ((.179+j*.05)*k,.14+j*.055,.365-j*.072),.051,0x28988c if j%2 else 0x69dba4)
                    segment((.163*k,-.031,.166),((.179+j*.05)*k,.14+j*.055,.365-j*.072),.011,0,brass,5)
        if key in ("nocturne","verdant"):
            for k in (-1,1):
                segment((0,-.168,.053),(.143*k,-.076,.115),.014,.011,brass,5)
                if key=="nocturne":
                    segment((.137*k,-.076,.109),(.21*k,.015,.221),.043,.03,0x4f283e,6)
                    segment((.21*k,.015,.221),(.167*k,.087,.379),.034,0,0x31172c,6)
                    segment((.193*k,-.006,.198),(.21*k,.015,.221),.038,.037,brass,6)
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
