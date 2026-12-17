// Shared studio lighting. Origin is at the central point of interest.
void lightBox(Renderer& f, V center, float size, bool textLeft = false) {
    f.bg1 = midnight * .37f;
    f.bg2 = {.025,.066,.119};
    f.cx = textLeft ? .73f : .5f;
    f.cy = .4f;
    f.background();
    f.light(center+V{-.9,1.4,1.4}*size, mist*.93f, size);
    f.light(center+V{1.4,.26,-.5}*size, ice*.86f,size*.84f);
    f.light(center+V{-.63,.29,-.38}*size, leaf*.31f,size*.47f);
    f.glare=.27f;
    f.bloom=.395f;
    f.exposure=.8f;
    f.copyShade=textLeft?.9f:0.f;
    f.dust(180,.10f);
}
void floorGrid(Renderer& f, float span, float step){
    f.box({0,-.052f,0},{4*span,.1,4*span},Mat(V{.005,.014,.026},.042f));
    for(int i=-14;i<=14;i++){
        f.line({step*i,.002,-span},{step*i,.002,span},ice*.061f,-.89f);
        f.line({-span,.002,step*i},{span,.002,step*i},ice*.061f,-.89f);
    }
}
