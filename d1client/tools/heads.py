# Included by build_world.py after exporting the landscape kit.
# Facial profiles use local X across, -Y towards the viewer, +Z up.
# TEXCOORD_0.x carries a constant region per polygon in sixteenths.
# Keep values in sync with HeadRegion in WorldKit.inl.
FACE, SKIN, JEWEL, HAIR, FIXED, CROP, TIED, ALT_FACE, ALT_SKIN, ALT_FIXED = range(10)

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

def tint(c,f):
    return sum(min(255,round(((c>>i)&255)*f))<<i for i in (0,8,16))

def complexion(skin, angular):
    # Rings tighten under the cheekbone and project at the chin. Bake
    # warm cheek planes and cool ambient shadows into the material palette
    # so they remain visible in the small forward-facing gameplay portrait.
    profile=[
        (-.156,.031,.047,-.07,.65),(-.141,.054 if angular else .046,.069,-.055,.81),
        (-.117,.087 if angular else .07,.087,-.042,.91),
        (-.084,.107 if angular else .094,.103,-.028,.97),
        (-.055,.119,.114,-.018,1.),(-.031,.13,.119,-.013,1.06),
        (-.009,.133,.121,-.006,.9),(.039,.134,.129,-.006,1.03),
        (.075,.132,.132,0,.95),(.116,.126,.122,.004,.82),(.165,.074,.077,.009,.77)]
    last=None
    for z,w,d,cy,value in profile:
        ring=[(w*sin(i*pi/10),cy-d*cos(i*pi/10),z) for i in range(20)]
        if last is None:
            face(ring[::-1],tint(skin,.63))
        else:
            for i in range(20):
                j=(i+1)%20
                angle=min(i,19-i)
                tone=value*(1 if angle<2 else .94 if angle==2 else .83 if angle==3 else .75)
                face([last[i],last[j],ring[j],ring[i]],tint(skin,round(tone*14)/14))
        last=ring
    face(last,tint(skin,.72))

def cabochon(center,width,height,gem):
    x,y,z=center
    outer=[(x+width*sin(a*pi/3),y,z+height*cos(a*pi/3)) for a in range(6)]
    inner=[(x+.72*(u-x),y-.006,z+.78*(v-z)) for u,_,v in outer]
    for i in range(6):
        j=(i+1)%6
        face([outer[i],outer[j],inner[j],inner[i]],0xffd676 if i in (0,4,5) else 0x985324)
        face([inner[i],inner[j],(x-width*.14,y-.023,z+height*.18)],
             tint(gem,(1.22,.93,.54,.76,1.09,1.38)[i]))
    face([(x-.009,y-.024,z+.012),(x+.002,y-.024,z+.015),(x-.005,y-.024,z+.005)],0xfff6d0)

def curl(start,bend,tip,width,dark,light,normal=(0,-1,0)):
    """Taper a curved, ridged lock. Paint a broken highlight on the convex edge."""
    a,b,c=map(Vector,(start,bend,tip))
    home=Vector(normal)
    last=None
    for t,w,f in ((0,.52,.68),(.24,.94,.90),(.49,1.,1.05),(.76,.62,.84),(1,0,.64)):
        p=a*(1-t)**2+b*(2*t*(1-t))+c*t*t
        axis=((b-a)*(1-t)+(c-b)*t).normalized()
        edge=axis.cross(home).normalized()
        out=edge.cross(axis)
        size=w*width
        row=[p-size*edge,p+size*(.56*out-.29*edge),p+size*(.53*out-.09*edge),
             p+size*edge,p-size*.55*out]
        if not last:
            face(row[::-1],dark)
        else:
            shine=tint(light,1 if t==.49 else .84)
            for i,paint in enumerate((tint(dark,1.15),shine,dark,tint(dark,.68),tint(dark,.58))):
                j=(i+1)%len(row)
                face([last[i],last[j],row[j]]+([row[i]] if w else []),tint(paint,f))
        last=row

def headdress(key,hair,accent):
    global head_region
    head_region=HAIR
    blood=key=="nocturne"
    leaf=key=="verdant"
    short=key=="ranger"
    base=tint(hair,.72)
    shell([(.072,.146,.142,.004),(.124,.143,.149,.013),(.174,.118,.126,.027),
           (.208,.077,.091,.045),(.223,.04,.043,.044)],base)
    # Follow the curvature at the nape. Overlap the top row with a second
    # layer of shorter feathers so the back view reads in the chase camera.
    for i in range(-5,6):
        a=i*.293
        x,y=sin(a),cos(a)
        end=(-.155 if short else -.2 if key=="warden" else -.292)+.063*abs(x)+.023*(i%3)
        sway=.05*sin(i*1.31)-.026
        curl((.064*x,.039+.052*y,.207),(.198*x+.04*y,.028+.204*y,.085),
             (.169*x+sway*y,.027+.199*y,end),.063,hair,accent,(x,y,0))
        curl((.046*x-.012*y,.018+.022*y,.176),(.189*x-.053*y,.051+.257*y,.204),
             (.184*x+.047*y,.016+.214*y,end*.37+.037*(i%2)),.055,
             tint(hair,1.06),accent,(x,y,.24))
    for k in (-1,1):
        curl((.114*k,-.029,.147),(.202*k,-.10,.014),
             (.119*k,-.069,-.084 if short else -.19),.046,hair,accent,(k,-.92,0))
    if short or key=="warden":
        # A high asymmetric part with a longer swept fringe.
        flip=1 if short else -1
        for i in range(-3,4):
            u=i/3
            curl((flip*(.061+.055*u),.064,.163), (flip*(.197*u+.04),-.198,.344-.093*u*u),
                 (flip*(.131*u-.038),-.163+.065*u*u,.044+.073*abs(u)+.036*u),
                 .058,hair,accent,(0,-1,.65))
        curl((flip*.107,.064,.117),(-flip*.065,-.094,.351),
             (-flip*.204,-.099,.15),.065,hair,accent,(0,-1,.45))
        # Overlapping tapered tips break up the straight silhouette of the part.
        for i in range(4):
            x=flip*(.119-.045*i)
            curl((x,-.063,.19), (x-.043*flip,-.204,.178+.024*i),
                 (x-flip*(.093+.011*i),-.17+.004*i,.077-.017*i),
                 .036,hair if i%2 else tint(hair,1.25),accent,(0,-1,.28))
        for i in range(3):
            curl((.039*flip,.043,.18),(flip*(.038-.061*i),-.102,.286),
                 (flip*(.202-.044*i),.031-.027*i,.193+.038*i),
                 .044,tint(hair,.94),accent,(0,-1,.74))
        if not short:
            for k in (-1,1):
                curl((k*.136,.018,.121),(k*.218,-.071,-.036),
                     (k*.10,-.129,-.213),.047,hair,accent,(k*.56,-1,0))
                head_region=JEWEL
                segment((k*.166,-.064,-.063),(k*.157,-.071,-.085),.039,.038,brass,6)
                head_region=HAIR
    else:
        # Receding silver widow's peak and a shorter, split jade crown.
        for i in range(-4,5):
            u=i/4
            curl((.128*u,-.144+.078*u*u,.062+.054*abs(u)),
                 (.181*u+.024,-.164+.092*u*u,.335-.126*u*u),
                 (.151*u-.034,.211,.227-.117*abs(u)+.022*(i%2)),
                 .047,hair,accent,(0,-1,.85))
        for k in (-1,1):
            if leaf:
                for j in range(3):
                    curl((.128*k,-.045,.08),(.174*k,.014+j*.046,.246-j*.037),
                         ((.211+j*.056)*k,.12+j*.057,.368-j*.098),.051,
                         0x188782 if j%2 else 0x38af91,0xa3efa2,(k*.62,-1,.4))
                    head_region=JEWEL
                    segment((.151*k,-.048,.118),((.21+j*.056)*k,.12+j*.057,.368-j*.098),.009,0,brass,5)
                    head_region=HAIR
            if blood:
                head_region=FIXED
                segment((.133*k,-.065,.099),(.207*k,.017,.217),.043,.028,0x562337,7)
                segment((.207*k,.017,.217),(.158*k,.112,.342),.033,0,0x341228,7)
                head_region=JEWEL
                for h in (.135,.183):
                    x=.133+.626*(h-.099)
                    y=-.065+.695*(h-.099)
                    r=.044-(h-.099)*.112
                    segment((x*k,y,h),((x+.009)*k,y+.01,h+.014),r,r-.002,brass,7)
                head_region=HAIR
            for j in range(3):
                curl((.035*k,-.087,.204),((.12+.03*j)*k,-.194+.016*j,.16),
                     ((.127+.019*j)*k,-.112+.012*j,.031-.049*j),
                     .043,tint(hair,.84 if j%2 else 1.04),accent,(k*.45,-1,.28))
            # Gilt brows turn up into the temples, following the swept locks.
            head_region=JEWEL
            for j in range(3):
                x=.043*j
                def brow(u):
                    return (u*k,-.192+u*u*3.46,.069+.54*u)
                segment(brow(x),brow(x+.043),.012,.011,brass,5)
                curl(brow(x),((x+.037)*k,-.191+x*x*3.1,.114+.47*x),
                     ((x+.05)*k,-.172+x*x*3.46,.162+.59*x),.017,
                     0x8d4829 if blood else 0x146664,0xffd76e)
            if blood:
                head_region=FIXED
                curl((.097*k,-.078,.172),(.206*k,-.086,.286),(.163*k,.014,.371),
                     .031,0x42152b,0xbe4864,(k*.36,-1,.3))
            head_region=HAIR
        head_region=JEWEL
        cabochon((0,-.207,.079),.037,.056,0xea1441 if blood else 0x23e3d1)
    # Converge at a clasp on the nape. The two outer locks fall clear of
    # the cape's collar and stay inside the silhouette of the shoulder pads.
    if blood or leaf:
        jewel=0xd32d51 if blood else 0x23edcd
        for k in (-1,1):
            head_region=HAIR
            curl((.13*k,.087,.138),(.151*k,.224,.071),
                 (.011*k,.248,-.044),.039,tint(hair,.83),accent,(.3*k,1,.31))
            curl((.034*k,.221,-.026),(.117*k,.241,-.118),
                 (.066*k,.236,-.241),.033,hair,accent,(0,1,0))
            head_region=JEWEL
            segment((.132*k,.191,.063),(.045*k,.253,-.021),.008,.011,brass,5)
            segment((.046*k,.253,-.021),(0,.265,-.035),.011,.009,brass,5)
        for z,r,c in ((-.031,.047,brass),(-.03,.033,jewel)):
            y=.265 if c==brass else .278
            segment((0,y-.012,z),(0,y+.009,z),r,r*.87,c,8)
        segment((0,.258,-.067),(0,.254,-.137),.014,.007,brass,6)
        segment((0,.253,-.107),(0,.253,-.183),.021,0,jewel,6)
    else:
        for i in range(4):
            x=flip*(.1-.063*i)
            curl((x,.049,.174),(x+.067*flip,.225,.196),
                 (x-.046*flip,.237,-.065+.026*i),.042,hair,accent,(0,1,.31))

def alternate_hair(key,hair,accent):
    """Two additional Slayer cuts and a separate female vampire silhouette.
    Roots tuck under a continuous scalp. The runtime can bend the lengths
    behind the nape while keeping the fringe and the part completely rigid.
    """
    global head_region
    blood=key=="nocturne"
    male=key=="ranger"
    # Tapered undercut or a neat blunt bob, with a diagonal fringe.
    if not blood:
        head_region=CROP
        shell([(.069,.139,.139,.005),(.129,.133,.136,.017),
               (.174,.103,.112,.025),(.198,.055,.071,.023)],tint(hair,.78))
        for i in range(-6,7):
            a=i*.252
            x,y=sin(a),cos(a)
            length=(-.092 if male else -.209)+(.09 if male else .055)*abs(x)
            curl((.042*x,.058+.034*y,.173),
                 ((.18 if male else .225)*x,.032+(.181 if male else .221)*y,.139),
                 ((.136 if male else .169)*x,.014+(.119 if male else .171)*y,length),
                 .044 if male else .065,tint(hair,.81+.1*(i%2)),accent,(x,y,0))
        for i in range(-4,5):
            u=i*.25
            if male:
                curl((.116*u,-.113+.053*u*u,.082+.025*abs(u)),
                     (.16*u-.021,-.184+.081*u*u,.202-.051*abs(u)),
                     (.128*u-.053,.014,.288-.109*abs(u)),
                     .047,hair,accent,(0,-1,.52))
            else:
                curl((.057*u-.042,.023,.189),
                     (.194*u-.015,-.207+.047*u*u,.239-.054*abs(u)),
                     (.122*u+.035,-.155+.076*u*u,.043+.032*u+.029*abs(u)),
                     .051,hair,accent,(0,-1,.52))
        if not male:
            for k in (-1,1):
                curl((k*.09,-.016,.162),(k*.195,-.067,.079),
                     (k*.127,-.118,-.142),.05,hair,accent,(k*.63,-1,0))
    # Swept temples converge at a high knot. The female profile has a
    # long swinging tail, the male profile a loop with a loose tip.
    head_region=TIED
    shell([(.061,.139,.136,.008),(.134,.14,.134,.015),
           (.182,.112,.131,.038),(.21,.074,.074,.054)],tint(hair,.73))
    for i in range(-5,6):
        a=i*.293
        x,y=sin(a),cos(a)
        curl((x*.067,.052+y*.043,.173),(.193*x,.034+.201*y,.082),
             (x*.143,.013+.152*y,(-.268 if blood else -.107)+.062*abs(x)),
             .056,tint(hair,.92),accent,(x,y,.07))
    for i in range(-4,5):
        u=i*.25
        curl((.129*u,-.133+.077*u*u,.057+.032*abs(u)),
             (.192*u,-.167+.089*u*u,.246-.107*u*u),
             (.053*u,.164,.185+.044*(1-u*u)),
             .059,hair,accent,(.38*u,-1,.77))
    for k in (-1,1):
        curl((k*.1,-.062,.134),(k*.167,-.131,.043),
             (k*.136,-.121,-.071 if male else -.157),.031,hair,accent,(.58*k,-1,.07))
        if blood:
            # Swept hook and an inner barb growing out of the temple.
            head_region=ALT_FIXED
            a=(k*.108,.022,.131)
            b=(k*.194,.081,.212)
            c=(k*.219,.061,.292)
            d=(k*.173,-.016,.363)
            segment(a,b,.055,.043,0x4d142d,8)
            segment(b,c,.045,.024,0x75203c,8)
            segment(c,d,.025,0,0xc13c51,7)
            segment(b,(k*.251,.132,.255),.031,0,0x60152d,6)
            head_region=TIED
            curl((.03*k,-.138,.104),(.129*k,-.164,.068),
                 (.146*k,-.091,.002),.036,hair,accent,(.52*k,-1,.4))
    if blood:
        for i in range(-4,5):
            u=i*.25
            curl((.088*u,.057,.188),(.219*u,.274,.101),
                 (.173*u,.226,-.425+.173*u*u),.059,
                 tint(hair,.83+i%2*.12),accent,(u,1,0))
    else:
        segment((0,.094,.151),(0,.189,.203),.088,.059,tint(hair,.58),10)
        for i in range(-3,4):
            u=i/3
            curl((u*.032,.156,.18),(.093*u,.322,.393-.12*u*u),
                 (.082*u,.201 if male else .289,.184 if male else -.372+.111*u*u),
                 .054,tint(hair,1.05-.12*(i%2)),accent,(u,1,.37))
        if male:
            curl((0,.173,.236),(-.031,.203,.337),(.111,.233,.304),
                 .044,hair,accent,(0,-.18,1))
        else:
            curl((.032,-.096,.128),(-.024,-.186,.104),(-.123,-.116,.021),
                 .036,hair,accent,(0,-1,.24))

for key,skin,hair,iris,accent in [
    ("warden",0xe8ac85,0x8b3b21,0x458f97,0xb65527),
    ("ranger",0xd4976d,0x583029,0x427576,0xb16a44),
    ("nocturne",0xc6b5b9,0xb0afcb,0xe8303f,0xe6e5ff),
    ("nocturne_f",0xe1c6d6,0xb0afcb,0xff4261,0xfce6ff),
    ("verdant",0xf2ba96,0x308881,0x26c3b3,0x82dfbd),
    ("ghoul",0x7a8363,0x332528,0xff5823,0x56332a),
    ("rebecca",0xdeb092,0xb77632,0x79a878,0xf7c46d)
]:
    # A continuous jaw, cheeks and temples. Recess eyes under a shaped
    # brow and paint in dark lower planes that remain legible at game scale.
    alt=key=="nocturne_f"
    if alt: key="nocturne"
    angular=key in ("ghoul","ranger","nocturne") and not alt
    head_region=ALT_SKIN if alt else SKIN
    complexion(skin,angular)
    head_region=ALT_FACE if alt else FACE
    outline=0x301b24 if key!="nocturne" else 0x441c38
    for k in (-1,1):
        def sym(x,y,z): return (x*k,y,z)
        def patch(coords,col):
            face([sym(*p) for p in coords],col)
        # A dark upper eyelid, a coloured lower iris and a single glint.
        # The eyebrow tilt changes the expression even at gameplay scale.
        patch([(.014,-.14,.018),(.084,-.119,.036),(.108,-.096,.007),
               (.065,-.125,-.025),(.026,-.14,-.017)],tint(skin,.71))
        patch([(.016,-.144,.003),(.049,-.14,.019),(.1,-.113,.018),(.077,-.128,-.015),
               (.05,-.14,-.021),(.023,-.144,-.012)],outline)
        patch([(.023,-.146,-.003),(.051,-.143,.01),(.086,-.127,.01),
               (.071,-.136,-.011),(.048,-.144,-.015)],0xffe7ce)
        segment(sym(.052,-.143,-.003),sym(.052,-.148,-.003),.015,.0145,outline,9)
        segment(sym(.052,-.149,-.004),sym(.052,-.15,-.004),.012,.012,iris,9)
        segment(sym(.052,-.151,-.001),sym(.052,-.152,-.001),.008,.007,outline,7)
        segment(sym(.052-.005*k,-.154,.003),sym(.052-.005*k,-.155,.003),.004,.004,0xfffbdd,5)
        lift=.01 if alt or key in ("verdant","warden","rebecca") else 0.
        patch([(.015,-.147,.015+lift),(.022,-.146,.033+lift),(.079,-.124,.051),
               (.107,-.101,.027),(.079,-.127,.035)],outline)
        patch([(.038,-.135,-.032),(.108,-.09,-.017),(.094,-.089,-.057)],tint(skin,1.06))
        patch([(.023,-.143,-.012),(.044,-.143,-.024),(.084,-.121,-.018),
               (.06,-.139,-.029)],tint(skin,.76))
        patch([(.074,-.136,.012),(.108,-.111,.027),(.08,-.132,.004)],outline)
        if key=="verdant":
            for j in range(2):
                x=.071+j*.018
                y=-.129+j*.014
                patch([(x,y,-.031),(x+.012,y+.006,-.026),
                       (x-.014,y-.003,-.071+j*.01)],0x148d89)
        if key=="nocturne":
            patch([(.068,-.138,-.022),(.085,-.125,-.02),(.078,-.13,-.059)],0x8e2149)
            if alt:
                patch([(.065,-.135,.009),(.123,-.108,.041),(.093,-.122,.005)],outline)
                patch([(.079,-.129,.005),(.105,-.121,.04),(.1,-.123,.008)],outline)
        patch([(.092,-.09,-.061),(.123,-.061,-.018),(.093,-.063,-.092)],tint(skin,.89))
        patch([(0,-.139,-.085),(.017,-.14,-.083),(.04,-.132,-.083 if lift else -.09),
               (.018,-.14,-.092),(0,-.142,-.092)],0x682736)
        patch([(0,-.142,-.094),(.03,-.138,-.092),(.012,-.141,-.1),
               (0,-.142,-.101)],0xd33763 if alt else 0xc2786c if key!="ghoul" else 0x755946)
        head_region=ALT_SKIN if alt else SKIN
        ear=.235 if key in ("verdant","nocturne") else .163
        patch([(.117,-.008,-.054),(ear,.044,.069),(.127,-.021,.024)],tint(skin,1.05))
        patch([(.128,-.019,-.04),(ear*.93,.029,.049),(.14,-.016,.004)],tint(skin,.66))
        if key not in ("ghoul","ranger") and not alt:
            head_region=JEWEL
            segment(sym(.136,-.021,-.028),sym(.141,-.03,-.082),.012,.009,brass,6)
            segment(sym(.141,-.03,-.079),sym(.142,-.033,-.115),.014,0,iris,5)
        head_region=ALT_FACE if alt else FACE
        if key=="ranger":
            patch([(.091,-.092,-.06),(.074,-.123,-.111),(.018,-.139,-.129),
                   (0,-.127,-.118),(0,-.122,-.156),(.076,-.088,-.14)],0x62372b)
            if k<0:
                patch([(.104,-.113,.059),(.089,-.133,.01),(.083,-.137,.012)],0x984737)
                patch([(.084,-.135,-.008),(.063,-.138,-.064),(.077,-.136,-.012)],0x984737)
        if key=="nocturne":
            segment(sym(.031,-.136,-.088),sym(.032,-.142,-.116),.008,0,0xfff3e2,5)
    head_region=ALT_SKIN if alt else SKIN
    face([(0,-.141,.008),(-.023,-.136,-.061),(0,-.166,-.054)],tint(skin,.82))
    face([(0,-.141,.008),(0,-.166,-.054),(.023,-.136,-.061)],tint(skin,1.08))
    face([(0,-.166,-.054),(-.023,-.136,-.061),(.023,-.136,-.061)],tint(skin,.6))
    if key=="ghoul":
        for k in (-1,1):
            # Prominent brow ridge and cheek ornaments for the cave dwellers.
            segment((.021*k,-.14,.031),(.108*k,-.089,.052),.021,.016,0x494438,6)
            segment((.102*k,-.086,.047),(.121*k,-.047,.147),.024,.007,0x666444,5)
            for z in (.137,.162):
                t=(z-.08)/.121
                x=(.086+.092*t)*k
                segment((x,.026*t,z),(x+.009*k,.026*t+.003,z+.013),
                        .075-.03*t,.069-.026*t,brass,7)
            segment((.05*k,-.122,-.108),(.062*k,-.146,-.061),.018,0,0xf5e9d0,5)
            segment((.086*k,0,.08),(.178*k,.026,.201),.072,.04,0x362832,7)
            segment((.178*k,.026,.201),(.149*k,.073,.337),.042,0,0xafa18a,7)
    elif key=="rebecca":
        shell([(.063,.133,.13,.005),(.134,.151,.15,.013),(.205,.143,.151,.054),
               (.251,.096,.116,.096),(.27,.025,.026,.096)],hair)
        for i in range(-6,7):
            a=i*.243
            curl((.121*sin(a),-.116*cos(a),.072+.03*abs(sin(a))),
                 (.193*sin(a),-.197*cos(a),.238),(.051*sin(a),.102,.271),
                 .039,hair if i%2 else tint(hair,1.15),accent,(sin(a),-cos(a),.75))
        for i in range(-4,5):
            a=i*.32
            curl((.088*sin(a),.071,.24),(.219*sin(a),.268*cos(a),.168),
                 (.128*sin(a),.199*cos(a),-.196+.049*cos(3*a)),.054,hair,accent,
                 (sin(a),cos(a),.21))
        for k in (-1,1):
            for i in range(3):
                curl((.026*k,-.122,.207),((.128+.019*i)*k,-.193,.181),
                     ((.094+.021*i)*k,-.136+.014*i,.044-.046*i),
                     .034,hair,accent,(.17*k,-1,.19))
            curl((.127*k,-.033,.114),(.205*k,-.064,-.06),(.108*k,-.093,-.26),
                 .049,hair,accent,(.59*k,-1,.19))
            segment((.135*k,-.029,-.068),(.14*k,-.034,-.112),.019,0,0x62e5c0,6)
            segment((0,-.125,-.089),(.041*k,-.115,-.084),.012,.002,0x3b1228,6)
        cabochon((0,-.176,.11),.03,.049,0x27bbac)
    elif alt:
        alternate_hair(key,hair,accent)
    else:
        headdress(key,hair,accent)
        if key=="nocturne":
            # Both heads share one GLB. Only one face is emitted per actor.
            continue
        if key in ("ranger","warden"):
            alternate_hair(key,hair,accent)
    head_region=FACE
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
