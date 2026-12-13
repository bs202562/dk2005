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

def tint(c,f):
    return sum(min(255,round(((c>>i)&255)*f))<<i for i in (0,8,16))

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
                    segment((.151*k,-.048,.118),((.21+j*.056)*k,.12+j*.057,.368-j*.098),.009,0,brass,5)
            if blood:
                segment((.133*k,-.065,.099),(.207*k,.017,.217),.043,.028,0x562337,7)
                segment((.207*k,.017,.217),(.158*k,.112,.342),.033,0,0x341228,7)
                for h in (.135,.183):
                    x=.133+.626*(h-.099)
                    y=-.065+.695*(h-.099)
                    r=.044-(h-.099)*.112
                    segment((x*k,y,h),((x+.009)*k,y+.01,h+.014),r,r-.002,brass,7)
            segment((0,-.18,.052),(.139*k,-.081,.111),.012,.009,brass,5)
            face([(0,-.195,.098),(.027*k,-.184,.065),(0,-.196,.019),
                  (0,-.21,.061)],tint(0xeb1640 if blood else 0x25ebc5,1. if k>0 else .68))

for key,skin,hair,iris,accent in [
    ("warden",0xe8ac85,0x8b3b21,0x458f97,0xb65527),
    ("ranger",0xd4976d,0x583029,0x427576,0xb16a44),
    ("nocturne",0xc6b5b9,0xb0afcb,0xe8303f,0xe6e5ff),
    ("verdant",0xf2ba96,0x308881,0x26c3b3,0x82dfbd),
    ("ghoul",0x7a8363,0x332528,0xff5823,0x56332a),
    ("rebecca",0xdeb092,0xb77632,0x79a878,0xf7c46d)
]:
    # A continuous jaw, cheeks and temples. Recess eyes under a shaped
    # brow and paint in dark lower planes that remain legible at game scale.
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
        lift=.01 if key in ("verdant","warden","rebecca") else 0.
        patch([(.015,-.147,.015+lift),(.022,-.146,.033+lift),(.079,-.124,.051),
               (.107,-.101,.027),(.079,-.127,.035)],outline)
        patch([(.038,-.135,-.032),(.108,-.09,-.017),(.094,-.089,-.057)],tint(skin,1.015))
        patch([(.092,-.09,-.061),(.123,-.061,-.018),(.093,-.063,-.092)],tint(skin,.89))
        patch([(0,-.139,-.085),(.017,-.14,-.083),(.04,-.132,-.083 if lift else -.09),
               (.018,-.14,-.092),(0,-.142,-.092)],0x682736)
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
            if k<0:
                patch([(.104,-.113,.059),(.089,-.133,.01),(.083,-.137,.012)],0x984737)
                patch([(.084,-.135,-.008),(.063,-.138,-.064),(.077,-.136,-.012)],0x984737)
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
        headdress(key,hair,accent)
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
