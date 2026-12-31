// Only fixed renderer code is compiled. stdin carries one numeric frame per line.
// Each worker owns a reusable z-buffer. Emit frames in the order received.
#include "studio.h"
#include <sstream>
#include <iostream>

istream& operator>>(istream &in,V &v){return in>>v.x>>v.y>>v.z;}
struct CameraRig: Studio {
 using Studio::Studio;
 #include "gear.h"
 void paint(const string &line){
  istringstream in(line);
  in.exceptions(ios::failbit|ios::badbit);
  fill(px.begin(),px.end(),Pixel{});
  V eyePos,target;float lens,tilt,blur;int count;
  in>>F>>eyePos>>target>>lens>>tilt>>blur>>count;
  camera(eyePos,target,lens,tilt,blur);
  shadowRadius=0;watt=0;roll=0;
  for(int j=0;j<count;j++){
   int type;V p;M m;float angle;
   in>>type>>p>>m.type>>m.c>>angle;
   switch(type){
    case 1:{float radius;in>>radius;
     if(m.type==7){shadowAt=p;shadowRadius=radius;roll=angle;}
     orb(p,radius,m,48);break;}
    case 2:{V dim;float bevel;in>>dim>>bevel;box(p,dim,m,bevel,rot(Y,-angle));break;}
    case 3:case 4:{V axis;float r,h;in>>axis>>r>>h;
     if(type==3)disc(p,r,h,m,72,axis);else tor(p,axis,r,h,m,90,14);
     break;}
    case 5:{float radius;int teeth,driver;in>>teeth>>radius>>driver;gear(p,teeth,radius,angle,m,driver);break;}
    case 6:{float w,h;in>>w>>h;table(w,h);break;}
    case 7:{in>>watt;lit=p;tint=col(m.c);break;}
    default:throw runtime_error("bad primitive");
   }
  }
  finish();save();
 }
};
int main(int argc,char**argv){
 if(argc!=4)return 2;
 const int w=atoi(argv[1]),h=atoi(argv[2]),n=atoi(argv[3]);
 if(n<1||n>8||w<16||h<16||w%8||h%8||w>4096||h>4096)return 2;
 ios::sync_with_stdio(false);cin.tie(nullptr);
 mutex m;condition_variable cv;vector<thread> threads;
 int next=0,turn=0;
 for(int i=0;i<n;i++)threads.emplace_back([&]{
  CameraRig s(w,h);
  string line;
  while(true){
   int id;
   {lock_guard<mutex> g(m);if(!getline(cin,line))return;id=next++;}
   s.paint(line);
   unique_lock<mutex> g(m);cv.wait(g,[&]{return id==turn;});
   cout.write((const char*)s.bytes.data(),s.bytes.size());
   if(!cout)exit(3);
   turn++;g.unlock();cv.notify_all();
  }
 });
 for(auto &t:threads)t.join();
}
