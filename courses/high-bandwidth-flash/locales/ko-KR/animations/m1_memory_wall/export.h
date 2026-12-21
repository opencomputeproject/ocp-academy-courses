#include <fstream>
#include <mutex>
#include <condition_variable>
int main(int argc,char**argv){
 ifstream f("work/titles.bin",ios::binary);int size=0;f.read((char*)&size,4);
 for(int i=0;i<size;i++){int n;f.read((char*)&n,4);string key(n,' ');f.read(key.data(),n);auto& msk=masks[key];f.read((char*)&msk.w,4);f.read((char*)&msk.h,4);msk.pix.resize(msk.w*msk.h);f.read((char*)msk.pix.data(),msk.pix.size());}
 int w=atoi(argv[1]),h=w*9/16;
 if(!strcmp(argv[2],"preview")){
  Renderer film(w,h);
  for(int i=3;i<argc;i++){
   auto before=chrono::steady_clock::now();
   film.render(cue::sceneTime(atof(argv[i])));
   auto end=chrono::steady_clock::now();
   fprintf(stderr,"preview %s %.3fs\n",argv[i],chrono::duration<double>(end-before).count());
   FILE* out=fopen(("work/p"+string(argv[i])+".ppm").c_str(),"wb");fprintf(out,"P6\n%d %d\n255\n",w,h);fwrite(film.output.data(),1,w*h*3,out);fclose(out);
  }
  return 0;
 }
 int start=atoi(argv[2]),end=atoi(argv[3]),fps=atoi(argv[4]),threads=atoi(argv[5]),samples=atoi(argv[6]);
 int at=start;vector<thread> workers;mutex mu;condition_variable ready;
 auto began=chrono::steady_clock::now();
 for(int k=0;k<threads;k++){
  workers.emplace_back([&,k]{
   Renderer film(w,h);vector<uint16_t> accum(samples>1?w*h*3:0);
   for(int i=start+k;i<end;i+=threads){
    for(int j=0;j<samples;j++){
     film.render(cue::sceneTime((i+.54f*((j+.5f)/samples-.5f))/fps));
     if(samples>1)for(int m1=0;m1<w*h*3;m1++){if(!j)accum[m1]=film.output[m1];else accum[m1]+=film.output[m1];}
    }
    if(samples>1)for(int m1=0;m1<w*h*3;m1++)film.output[m1]=(accum[m1]+samples/2)/samples;
    unique_lock<mutex> lk(mu);ready.wait(lk,[&]{return at==i;});
    fwrite(film.output.data(),1,w*h*3,stdout);
    at++;
    if((at-start)%120==0||at==end)fprintf(stderr,"frame %d/%d  %.2fs  %.2ffps\n",at,end,chrono::duration<double>(chrono::steady_clock::now()-began).count(),(at-start)/chrono::duration<double>(chrono::steady_clock::now()-began).count());
    lk.unlock();ready.notify_all();
   }
  });
 }
 for(auto& th:workers)th.join();
}
