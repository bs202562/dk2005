// These are silhouettes, selected from Creature.inf's actual sprite field.
// Keep sprite identity intact for animation, combat and selection.
enum class Form { Other, Bones, Demon, Veil, Shambler, Sentinel, Ogre, Harpy };
Form creatureForm(const Actor& a) {
    if(a.kind!=Beast || a.wolf || a.bat) return Form::Other;
    switch(a.sprite) {
        case 5: case 90: case 108: return Form::Bones;
        case 6: return Form::Demon;
        case 7: case 27: case 61: case 76: case 106: return Form::Veil;
        case 8: return Form::Shambler;
        case 9: case 47: case 71: case 88: case 89: return Form::Sentinel;
        case 41: case 42: case 62: case 64: case 68: case 69: return Form::Ogre;
        case 57: return Form::Harpy;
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
        default:break;
    }
}
// Head-space, forward +Z. Keep the major outlines in the shadow pass and
// at distance. Socket inlays, teeth and embroidery are close-up details.
bool creatureHead(Form form,Color skin,Color plate,Color cloth,bool nearView) {
    const Color deep=rgb(0x201723),ivory=rgb(0xe5d09c),brass=rgb(0xca8c42);
    bool veil=form==Form::Veil,guard=form==Form::Sentinel;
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
