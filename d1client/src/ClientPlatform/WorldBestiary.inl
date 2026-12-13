// These are silhouettes, selected from Creature.inf's actual sprite field.
// Keep sprite identity intact for animation, combat and selection.
enum class Form { Other, Bones, Demon, Veil, Shambler, Sentinel, Ogre, Harpy, Idol, Stonekin, Gargoyle, Gorgon, Stalker, Oracle };
Form creatureForm(const Actor& a) {
    if((a.kind!=Beast && a.kind!=Remains) || a.wolf || a.bat) return Form::Other;
    switch(a.sprite) {
        case 5: case 90: case 108: return Form::Bones;
        case 6: return Form::Demon;
        case 7: case 27: case 61: case 76: case 106: return Form::Veil;
        case 8: return Form::Shambler;
        case 9: case 47: case 71: case 88: case 89: return Form::Sentinel;
        case 41: case 42: case 62: case 64: case 68: case 69: return Form::Ogre;
        case 57: return Form::Harpy;
        case 40: return Form::Idol;
        case 60: return Form::Stalker;
        case 103: return Form::Oracle;
        case 107: return Form::Stonekin;
        case 132: return Form::Gargoyle;
        case 133: return Form::Gorgon;
        default: return Form::Other;
    }
}
float actorScale(const Actor& a, Form form) {
    if(a.kind!=Beast) return a.female?.97f:1.04f;
    switch(form) {
        case Form::Bones: return a.sprite==5?.95f:1.23f;
        case Form::Demon: return 1.13f;
        case Form::Shambler: return 1.02f;
        case Form::Veil: return 1.03f;
        case Form::Idol: return 1.06f;
        case Form::Stonekin: return 1.25f;
        case Form::Gargoyle: return 1.07f;
        case Form::Gorgon: return 1.14f;
        case Form::Stalker: return 1.11f;
        case Form::Oracle: return 1.10f;
        case Form::Sentinel: return 1.14f;
        case Form::Ogre: return 1.27f;
        default: return .91f+.39f*rand01(a.style);
    }
}
void hideColors(Form form,Color& skin,Color& plate,Color& cloth,Color& trim) {
    switch(form) {
        case Form::Bones:
            skin=rgb(0xd6bb83);plate=rgb(0x745346);cloth=rgb(0x462932);trim=rgb(0x8f2c1e);break;
        case Form::Veil:
            skin=rgb(0x7598a7);plate=rgb(0x273660);cloth=rgb(0x312352);trim=rgb(0x9772ae);break;
        case Form::Shambler:
            skin=rgb(0x899952);plate=rgb(0x58603c);cloth=rgb(0x435641);trim=rgb(0xaca579);break;
        case Form::Sentinel:
            skin=rgb(0x72727b);plate=rgb(0x475770);cloth=rgb(0x301932);trim=rgb(0xb72630);break;
        case Form::Demon:
            skin=rgb(0x9e6356);plate=rgb(0x873326);cloth=rgb(0x462039);trim=rgb(0xcb5823);break;
        case Form::Ogre:
            skin=rgb(0xa56842);plate=rgb(0x733a28);cloth=rgb(0x352631);trim=rgb(0x48261e);break;
        case Form::Harpy:
            skin=rgb(0x80729d);plate=rgb(0x4b375e);cloth=rgb(0x261430);trim=rgb(0xc64577);break;
        case Form::Oracle:
            skin=rgb(0xac8056);plate=rgb(0x9e703c);cloth=rgb(0x183d41);trim=rgb(0xb05a37);break;
        case Form::Stonekin: case Form::Gargoyle:
            skin=rgb(0x838279);plate=rgb(0x31404b);cloth=rgb(0x586779);break;
        case Form::Idol:
            skin=rgb(0xcdad88);plate=rgb(0xac7547);cloth=rgb(0x733c25);break;
        case Form::Stalker:
            skin=rgb(0x6597a0);plate=rgb(0x384163);cloth=rgb(0x211c30);break;
        case Form::Gorgon:
            skin=rgb(0x9dc988);plate=rgb(0x286551);cloth=rgb(0x293955);break;
        default:break;
    }
}
#include "WorldMenagerie.inl"
// Remains are static props. Keep these cheaper than the full moving rig
// because many of them can accumulate in a single sector of the map.
void fallenBody(const VisualActor& a,V root) {
    Form form=creatureForm(a);
    bool bones=form==Form::Bones,large=form==Form::Ogre || form==Form::Demon;
    float scale=large?1.16f:a.bat?.72f:1.f;
    float side=(hash(a.id)&1)?1.f:-1.f;
    float angle=a.turn+PI*.5f+.37f*(rand01(a.id)-.5f);
    bool nearView=distance2(a.x,a.z)<sq(8);
    Color skin=rgb(0xbb9677),gear=rgb(0x695244),cloth=rgb(0x573448),trim=rgb(0xc39353);
    hideColors(form,skin,gear,cloth,trim);
    Color hide=rgb(0x342834),dark=rgb(0x231e28);
    shadow(root.x,root.z,.59f*scale,.46f*scale);
    place(root,angle,scale);
    if(Menagerie::relic(form,skin,gear,cloth,side)) return;
    if(a.wolf || a.bat) {
        Color fur=rgb(a.wolf?0x545165:0x512b4a);
        shaft({-.32f,.114f,0},{.23f,.131f,0},.101f,.159f,fur,7);
        shaft({.19f,.138f,0},{.47f,.087f,.063f},.126f,.056f,shade(fur,1.28f),6);
        for(int k:{-1,1}) {
            shaft({.27f,.16f,k*.057f},{.29f,.23f,k*.164f},.064f,0,fur,4);
            if(a.bat) {
                face({.17f,.133f,0},{.06f,.071f,k*.37f},{-.26f,.068f,k*.29f},
                     {-.16f,.104f,0},rgb(0x783350));
                shaft({.18f,.152f,0},{.06f,.082f,k*.37f},.041f,.019f,dark,4);
            } else {
                for(float x:{-.236f,.18f})
                    shaft({x,.092f,k*.059f},{x+.093f,.05f,side*.26f+.059f*k},.046f,.029f,fur,5);
            }
        }
        if(a.wolf) shaft({-.28f,.108f,0},{-.56f,.071f,-side*.082f},.085f,.039f,fur,6);
        return;
    }
    shaft({-.152f,.131f,0},{.21f,.146f,0},.124f,.175f,cloth,7);
    shaft({-.135f,.13f,0},{-.07f,.13f,0},.139f,.15f,hide,7);
    shaft({.249f,.131f,0},{.419f,.135f,side*.049f},.083f,.132f,skin,7);
    shaft({.416f,.135f,side*.049f},{.503f,.129f,side*.065f},.133f,.077f,
        bones?skin:form==Form::Shambler?dark:gear,7);
    for(int k:{-1,1}) {
        float s=side*k;
        V knee{-.319f,k<0?.144f:.081f,s*(k<0?.158f:.084f)};
        V foot{-.509f,.062f,s*.117f};
        shaft({-.117f,.106f,s*.061f},knee,bones?.041f:.077f,.057f,bones?skin:cloth,5);
        shaft(knee,foot,.058f,.041f,bones?skin:hide,5);
        V elbow{.107f,.074f,s*(k<0?.279f:.19f)};
        V hand=k<0?V{-.047f,.053f,s*.322f}:V{-.052f,.227f,s*.076f};
        shaft({.206f,.138f,s*.132f},elbow,.083f,.054f,gear,5);
        shaft(elbow,hand,.056f,.033f,skin,5);
        if(nearView) {
            shaft(foot,{foot.x,.073f,foot.z+s*.101f},.054f,.04f,hide,5);
            box(hand,{.078f,.063f,.075f},skin);
            shaft({.12f,.15f,s*.142f},{.235f,.15f,s*.142f},.092f,.085f,gear,6);
            box({.387f,.257f,side*.037f+k*.048f},{.024f,.013f,.048f},dark);
            if(large) shaft({.423f,.165f,s*.085f},{.56f,.119f,s*.207f},.057f,0,trim,5);
        }
    }
    if(nearView) {
        box({-.104f,.267f,0},{.053f,.038f,.065f},trim);
        if(bones) for(int j=0;j<4;j++) {
            float x=j*.064f;
            shaft({x,.205f,-.117f},{x,.205f,.117f},.029f,.029f,skin,5);
        }
        if(form==Form::Shambler) for(int j=-1;j<=1;j++)
            shaft({.452f,.151f,.074f*j},{.567f,.099f,.095f*j},.052f,.005f,dark,4);
    }
}

// Head-space, forward +Z. Keep the major outlines in the shadow pass and
// at distance. Socket inlays, teeth and embroidery are close-up details.
bool creatureHead(Form form,Color skin,Color plate,Color cloth,bool nearView) {
    const Color deep=rgb(0x201723),ivory=rgb(0xe5d09c),brass=rgb(0xca8c42);
    bool veil=form==Form::Veil || form==Form::Oracle,guard=form==Form::Sentinel;
    bool ogre=form==Form::Ogre,dead=form==Form::Shambler,skull=form==Form::Bones;
    if(!veil && !guard && !skull && !dead && !ogre && form!=Form::Harpy) return false;
    if(veil) {
        shaft({0,-.178f,0},{0,.108f,-.016f},.247f,.199f,cloth,10);
        shaft({0,.106f,-.016f},{0,.276f,-.155f},.199f,.052f,cloth,10);
        shaft({0,.261f,-.155f},{0,.179f,-.327f},.065f,.009f,cloth,6);
        shaft({0,-.15f,.193f},{0,.076f,.171f},.14f,.094f,rgb(0x10112b),7,Plain,.42f);
        for(int s:{-1,1}) {
            V brow={s*.116f,.057f,.203f};
            V hem={s*.205f,-.188f,.168f};
            shaft({0,.136f,.221f},brow,.029f,.019f,brass,5);
            shaft(brow,hem,.024f,.015f,brass,5);
            face({0,.136f,.221f},brow,hem,{s*.204f,.053f,-.041f},shade(cloth,1.28f));
            if(nearView) shaft({s*.022f,-.018f,.239f},{s*.101f,.014f,.221f},.017f,.009f,rgb(0x4bfffa),5,Lit);
        }
        return true;
    }
    if(guard) {
        shaft({0,-.159f,.016f},{0,.135f,0},.164f,.204f,plate,10);
        shaft({0,.132f,0},{0,.235f,-.024f},.205f,.061f,plate,10);
        shaft({0,.069f,0},{0,.095f,0},.212f,.21f,brass,10);
        shaft({0,.205f,-.022f},{0,.346f,-.065f},.071f,.111f,rgb(0xba2232),7,Plain,.52f);
        shaft({0,.328f,-.068f},{0,.187f,-.291f},.111f,.017f,rgb(0x731932),7,Plain,.63f);
        for(int i:{-1,1}) {
            shaft({0,.015f,.192f},{i*.159f,.045f,.105f},.048f,.032f,deep,5);
            shaft({i*.033f,.014f,.234f},{i*.123f,.036f,.18f},.013f,.006f,rgb(0xff6a2a),5,Lit);
            shaft({i*.125f,.022f,.113f},{i*.104f,-.198f,.114f},.058f,.024f,plate,5);
        }
        shaft({0,.173f,.152f},{0,-.12f,.235f},.038f,.021f,brass,5);
        return true;
    }
    float r=ogre?.219f:skull?.171f:.182f;
    shaft({0,-.097f,.044f},{0,.066f,-.01f},r*.72f,r,skin,9);
    shaft({0,.065f,-.01f},{0,.159f,-.038f},r,r*.71f,shade(skin,1.12f),9);
    shaft({0,.157f,-.038f},{0,.19f,-.045f},r*.71f,.037f,skin,9);
    if(dead || form==Form::Harpy) {
        Color mane=dead?rgb(0x333026):rgb(0x26162f);
        for(int j=-2;j<=2;++j) {
            float d=(2-std::abs(j))*.035f;
            shaft({j*.058f,.112f,-.038f},{j*.084f,.203f+d,-.15f-d*2},.074f,.009f,mane,5);
            shaft({j*.064f,.096f,-.092f},{j*.081f,-.143f-d,-.15f},.063f,.007f,mane,5);
        }
    }
    for(int i:{-1,1}) {
        if(ogre || form==Form::Harpy)
            shaft({r*.69f*i,.01f,0},{i*(r+.162f),.192f,-.13f},.083f,0,skin,5,Plain,.48f);
        if(!nearView) continue;
        float f=r*.88f;
        shaft({i*.032f,-.019f,f},{i*.125f,.021f,f-.042f},.05f,.044f,deep,6);
        shaft({i*.011f,.016f,f+.015f},{i*.144f,.065f,f-.036f},.024f,.035f,shade(skin,1.1f),5);
        if(!dead || i<0)
            shaft({i*.045f,-.01f,f+.05f},{i*.094f,.003f,f+.026f},.022f,.008f,
                rgb(skull?0xffac17:dead?0xbafd3e:0xff4049),5,Lit);
    }
    if(!nearView) return true;
    float f=ogre?.191f:.144f;
    shaft({0,-.14f,f-.057f},{0,-.081f,f-.028f},ogre?.132f:.098f,.09f,deep,8,Plain,.85f);
    shaft({0,-.177f,f-.073f},{0,-.136f,f-.061f},ogre?.136f:.078f,ogre?.137f:.094f,skin,7);
    shaft({0,-.05f,f+.009f},{0,-.091f,f+.06f},.019f,.032f,skull?deep:skin,5);
    if(ogre) {
        for(int s:{-1,1}) shaft({s*.086f,-.158f,.206f},{s*.145f,.001f,.248f},.05f,0,ivory,6);
    } else for(int j=-2;j<=2;++j) {
        if(dead && j==1) continue;
        shaft({j*.027f,-.087f,.203f},{j*.026f,-.123f-.01f*(j%2),.2f},.015f,.009f,ivory,4);
    }
    return true;
}
