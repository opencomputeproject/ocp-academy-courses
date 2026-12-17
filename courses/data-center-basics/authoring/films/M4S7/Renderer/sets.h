// Academy Cinema CPU renderer, adapted from Market Impact / Authoring / Cinema / Source.
void studio(Renderer& R,V center,float strength){
 // Studio cyclorama with contact falloff
 V e=R.eye;int w=R.W,h=R.H;
 for(int y=0;y<h;y++){
  V d=R.fwd+R.up*((R.tilt-y)/R.focal);
  for(int x=0;x<w;x++){
   V ray=d+R.rt*((x-R.shift)/R.focal);
   if(ray.y>=-.0001)continue;
   float dist=-e.y/ray.y;
   V p=e+ray*dist;
   V rel=p-center;
   float shade=1/(1+1.85f*(sq(rel.x)+sq(rel.z)));
   float dim=s(.05,4,dist);
   V lights=mist*.028f+aqua*(.026f*gauss((rel.z+1.f)*1.27f));
   float contact=1.f-.91f/(1+34*(sq(max(0.f,abs(rel.x)-.62f))+sq(max(0.f,abs(rel.z)-.465f))));
   float n=hash32((int)floorf(p.x*8000)+(int)floorf(p.z*9000)*937u)&255;
   V col=(V{.003,.007,.013}+lights*(.28f+shade*2.98f+strength*.5f))*contact*(.89f+.22f*n/255.f);
   int idx=y*w+x;
   R.beauty[idx]=mix(R.beauty[idx],col,s(24,4,dist));
   R.depth[idx]=1/dist;
  }
 }
}
void reflection(Renderer& R,float mult,float z0){
 // soft reflection below the equipment footprint
 if(R.eye.y<=.06||R.fwd.z>-.44)return;
 int w=R.W,h=R.H;
 for(int y=h-1;y>=0;y--){
  V d=R.fwd+R.up*((R.tilt-y)/R.focal);
  for(int x=0;x<w;x++){
   V ray=d+R.rt*((x-R.shift)/R.focal);
   if(ray.y>=-.0001)continue;
   float dist=-R.eye.y/ray.y;V pt=R.eye+ray*dist;
   int j=y*w+x;
   if(pt.z<z0||R.depth[j]>1.001f/dist)continue;
   V mid=R.eye+ray*((z0-R.eye.z)/ray.z);
   P sm=R.project(V{mid.x,-mid.y,mid.z});
   float q=abs(mid.y);if(q>1.45f||sm.y>h-8||sm.y<8||sm.x<9||sm.x>w-9)continue;
   int idx=(int)sm.y*w+int(sm.x);V col=O;
   for(int n=0;n<7;n++){
    int ox=(r(n+17)*2-1)*7,oy=(r(n+35)*2-1)*6;
    col+=R.beauty[idx+ox+oy*w];
   }
   R.beauty[j]+=col*(.14285f*mult*gauss(q*2.68f));
  }
 }
}
