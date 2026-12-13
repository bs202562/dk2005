// Negative u selects the atlas in the world shader. Orient the disc with
// two local radius vectors so the same fan works on a wall or on the floor.
void paintedSeal(V origin,V right,V down,bool portal) {
    if(!tracery.id || depthPass) return;
    auto emit=[&](float u,float v) {
        V p=Vector3Add(origin,Vector3Add(Vector3Scale(right,u),Vector3Scale(down,v)));
        vert(space(p),{-18.f+(portal?.75f:.25f)+u*.243f,.75f+v*.243f},WHITE);
    };
    for(int j=0;j<32;j++) {
        float a=j*tau/32,b=(j+1)*tau/32;
        emit(0,0);emit(cosf(a),sinf(a));emit(cosf(b),sinf(b));emit(0,0);
    }
}

enum class StreetPanel { Glass, Lantern, Notices, Hemp };
void streetPanel(StreetPanel tile,V a,V b,V c,V d,Color dye=WHITE,
                 float left=0,float right=1,float top=0,float bottom=1) {
    if(depthPass || !avenue.id) {face(a,b,c,d,dye);return;}
    auto emit=[&](V p,float u,float v) {
        float s=(int(tile)%2)*.5f+.014f+.472f*u;
        float t=(int(tile)/2)*.5f+.014f+.472f*v;
        vert(space(p),{-27.f+s,t},dye);
    };
    emit(a,left,top);emit(b,right,top);emit(c,right,bottom);emit(d,left,bottom);
}

enum class Plant { Oak, Ivy, Flowers, Fern };
// Bend a spray around a fixed axis in the model's local space. Only the
// free ends flutter, keeping the attachments still even during camera turns.
void spray(Plant kind,V base,float width,float height,float angle,float lean,Color tint,float phase) {
    if(depthPass || !bower.id) return;
    bool hanging=kind==Plant::Ivy;
    float x=cosf(angle),z=sinf(angle);
    float breeze=sinf(phase+clockTime*1.83f)*height*(hanging?.018f:.042f);
    auto put=[&](float u,float v) {
        float across=(u-.5f)*width+(hanging?v:1-v)*breeze;
        float normal=lean*(1-v)+width*(hanging?.047f:.12f)*(1-fabsf(u*2-1));
        V p{base.x+across*x-normal*z,base.y+height*(1-v),base.z+across*z+normal*x};
        U uv{-21.f+int(kind)%2*.5f+.003f+.494f*u,int(kind)/2*.5f+.003f+.494f*v};
        vert(space(p),uv,v>0 && !hanging?shade(tint,.73f):tint);
    };
    for(float u:{0.f,.5f}) {
        put(u,0);put(u+.5f,0);put(u+.5f,1);put(u,1);
    }
}

void groundPlant(Plant kind,float h,float phase) {
    for(int k=0;k<3;k++) {
        float a=phase+k*tau/3;
        float scale=k==0?1.f:.78f;
        spray(kind,{-.06f*h*sinf(a),-.026f,.06f*h*cosf(a)},h*1.35f,
            h*scale,a,h*(k==0?.21f:.69f),WHITE,phase+k);
    }
}
