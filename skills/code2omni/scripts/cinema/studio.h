// Miniature studio | camera, geometry, lighting, lens and post-processing.
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <array>
#include <vector>
#include <string>
#include <thread>
#include <atomic>
#include <mutex>
#include <condition_variable>
#include <cstring>
#pragma once
using namespace std;
const float pi=3.14159265359f, tau=2*pi;
struct V{
 float x=0,y=0,z=0;
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator-()const{return {-x,-y,-z};}
 V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
 V operator*(float b)const{return{x*b,y*b,z*b};}
 V operator/(float b)const{return *this*(1/b);}
 float dot(V b)const{return x*b.x+y*b.y+z*b.z;}
 float l2()const{return dot(*this);}
 V unit()const{return *this*(1/sqrtf(1.e-22f+l2()));}
 V cross(V b)const{return {y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x};}
};
const V X{1},Y{0,1},Z{0,0,1},one{1,1,1};
V col(int hex){return V{float(hex>>16),float((hex>>8)&255),float(hex&255)};}
float sat(float x){return max(0.f,min(1.f,x));}
float sq(float z){return z*z;}
float sm(float a,float b,float t){t=sat((t-a)/(b-a));return t*t*(3-2*t);}
float saw(float a,float b,float t){return sat((t-a)/(b-a));}
template<class T>T mix(T a,T b,float p){return a+(b-a)*p;}
float random01(unsigned x){x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;x^=x>>16;return x*2.3283064e-10f;}
float fract(float v){return v-floorf(v);}
V spin(V v,V n,float a){return v*cosf(a)+n.cross(v)*sinf(a)+n*(v.dot(n)*(1-cosf(a)));}
V circ(float a){return {sinf(a),0,-cosf(a)};}
struct Basis{V u=X,v=Y,w=Z;V operator()(V p)const{return u*p.x+v*p.y+w*p.z;}};
Basis rot(V n,float a){return {spin(X,n,a),spin(Y,n,a),spin(Z,n,a)};}
const int mint=0x62ffdd,honey=0xffc45b,ivory=0xfff2d8,rust=0xf54722;
struct M{int c; int type=0;float power=1;}; // clay, brass, enamel, wood, led, rubber, key, marble, paper
const M brass{0xd4a161,1},gold{0xf5c780,1},edge{0x8f5930,1},steel{0x8eabb3,1},copper{0xbf5728,1},red{0xe12e16,2},dark{0x152a31,2},teal{0x126061,2},sea{0x147778,2},wood{0x975432,3},oak{0x693e2d,3},ink{0x101a20,5},black{0x061318,5},silk{0xffe9c6},porcelain{0xfff0d0,2},jade{mint,4},sun{honey,4},lamp{0xff6136,4};
struct Pt{float x,y,q;V n;};struct Pixel{float z; V n;M m;};
struct Studio{
 int W,H,F;float S,T,L,focus,ap=.25,roll=0;V eye,ax,ay,az,bg{13,26,33},lit{},tint{};float watt=0;V shadowAt;float shadowRadius=0;vector<Pixel> px;vector<V> img,small,med,low;vector<unsigned char> bytes;
 Studio(int w,int h):W(w),H(h),S(w/1280.f),px(w*h),img(w*h),small(w*h/4),med(w*h/16),low(w*h/64),bytes(w*h*3){}
 void camera(V a,V b,float lens=1.06,float r=0,float blur=.45){
  eye=a;az=(b-a).unit();ax=spin(az.cross(Y).l2()<1e-10?X:az.cross(Y).unit(),az,r);ay=ax.cross(az);L=lens*W;focus=(b-a).dot(az);ap=blur;
 }
 Pt project(V p,V n={}){p=p-eye;float d=p.dot(az);if(d<.112f)return {0,0,-1,n};float k=L/d;return {W*.5f+p.dot(ax)*k,H*.5f-p.dot(ay)*k,1/d,n};}
 void tri(Pt a,Pt b,Pt c,M m){
  if(min({a.q,b.q,c.q})<.0001f||max({a.q,b.q,c.q})>9)return;
  float ux=b.x-a.x,uy=b.y-a.y,vx=c.x-a.x,vy=c.y-a.y,det=ux*vy-vx*uy;
  if(fabsf(det)<.001)return;
  if(max({fabsf(a.x),fabsf(b.x),fabsf(c.x),fabsf(a.y),fabsf(b.y),fabsf(c.y)})>1.e8f)return;
  int l=max(0,(int)ceilf(min({a.x,b.x,c.x}))),r=min(W-1,(int)max({a.x,b.x,c.x})),t=max(0,(int)ceilf(min({a.y,b.y,c.y}))),d=min(H-1,(int)max({a.y,b.y,c.y}));
  if(r<l||d<t)return;
  float du=vy/det,dv=-uy/det,au=-vx/det,av=ux/det;
  for(int y=t;y<=d;y++){
   float u=du*(l-a.x)+au*(y-a.y),v=dv*(l-a.x)+av*(y-a.y);
   Pixel*p=&px[y*W+l];
   for(int x=l;x<=r;x++,p++,u+=du,v+=dv){
    float k=1-u-v;if(u<-.00008||v<-.00008||k<-.00008)continue;
    float q=k*a.q+u*b.q+v*c.q;
    if(q>p->z){p->z=q;p->n=a.n*(k*a.q)+b.n*(u*b.q)+c.n*(v*c.q);p->m=m;}
   }
  }
 }
 void quad(Pt a,Pt b,Pt c,Pt d,M m){tri(a,b,c,m);tri(a,c,d,m);}
 void box(V p,V dim,M m,float e=0,Basis B={}){
  V h=dim*.5f;e=min(e,min({h.x,h.y,h.z})*.99f);
  for(int f=0;f<6;f++){
   int a=f%3,b=(a+1)%3,c=(b+1)%3;float r[]={h.x,h.y,h.z};V D[]={B.u,B.v,B.w},N=D[a]*(f<3?1:-1);
   if(N.dot(eye-p)<r[a]-e&&e==0)continue;
   Pt vs[4][4];int k=e?3:1;
   for(int j=0;j<=k;j++)for(int i=0;i<=k;i++){
    int x=i==0?-1:i==k?1:0,y=j==0?-1:j==k?1:0;
    V n=(N+D[b]*x+D[c]*y).unit();
    V v=p+N*(r[a]-e)+D[b]*((i*2<k?-1:1)*(r[b]-e))+D[c]*((j*2<k?-1:1)*(r[c]-e))+n*e;
    vs[j][i]=project(v,n);
    if(i&&j)quad(vs[j-1][i-1],vs[j-1][i],vs[j][i],vs[j][i-1],m);
   }
  }
 }
 void rod(V a,V b,float r,M m,int N=16,float bevel=.0){
  V axis=(b-a).unit(),s=axis.cross(fabsf(axis.y)>.96?X:Y).unit(),v=s.cross(axis);
  Pt A=project(a,-axis),B=project(b,axis),old[4],q[4];float e=min(bevel,r*.8f);
  for(int i=0;i<=N;i++){
   float w=tau*i/N;V u=s*cosf(w)+v*sinf(w);
   q[0]=project(a+u*(r-e),-axis);q[3]=project(b+u*(r-e),axis);
   q[1]=project(a+u*r+axis*e,u);q[2]=project(b+u*r-axis*e,u);
   if(i){tri(A,q[0],old[0],m);tri(B,q[3],old[3],m);
    for(int j=e?0:1;j<(e?3:2);j++)quad(old[j],old[j+1],q[j+1],q[j],m);}
   memcpy(old,q,sizeof q);
  }
 }
 void disc(V p,float r,float h,M m,int N=48,V n=Y){rod(p-n*(h*.5),p+n*(h*.5),r,m,N,min(.025f,h*.22f));}
 void tor(V p,V axis,float radius,float r,M m,int N=48,int K=8,float stop=tau,float angle=0){
  V a=fabsf(axis.y)>.97?-Z:axis.cross(Y).unit(),b=a.cross(axis);Pt buf[2][32];
  for(int i=0;i<=N;i++){float w=angle+stop*i/N;V u=a*cosf(w)+b*sinf(w);auto&q=buf[i%2];auto&o=buf[1-i%2];
   for(int j=0;j<=K;j++){float h=tau*j/K;V n=axis*sinf(h)+u*cosf(h);q[j]=project(p+u*radius+n*r,n);if(j&&i)quad(o[j-1],q[j-1],q[j],o[j],m);}
  }
 }
 void orb(V p,float r,M m,int N=24,Basis B={}){
  Pt buf[2][130];int Hn=N/2;
  for(int j=0;j<=Hn;j++){float t=pi*(float(j)/Hn-.5f);Pt*q=buf[j%2],*o=buf[1-j%2];for(int i=0;i<=N;i++){
   V n=B(circ(tau*i/N)*cosf(t)+Y*sinf(t));q[i]=project(p+n*r,n);
   if(j&&i)quad(o[i-1],q[i-1],q[i],o[i],m);
  }}
 }
 void path(vector<V> vs,float r,M m,int k=10){for(int i=1;i<vs.size();i++){rod(vs[i-1],vs[i],r,m,k);if(i+1<vs.size())orb(vs[i],r,m,k);}}
 void cog(V p,float r,float a,M m,int cnt=28){
  disc(p,r*.90,.14,m,60);disc(p+Y*.067,r*.76,.015,ink);disc(p+Y*.084,r*.71,.028,edge);
  tor(p+Y*.097,Y,.68*r,.017,brass);disc(p+Y*.10,.31*r,.09,m);disc(p+Y*.157,.15*r,.04,steel);
  for(int i=0;i<cnt;i++){float q=a+i*tau/cnt;auto B=rot(Y,-q);
   box(p+circ(q)*r*.936f,{2.99f*r/cnt,.118f,r*.16f},m,.012,B);
   if(i%4==0){disc(p+circ(q)*r*.505+Y*.101,r*.106,.012,ink,16);}}
 }
 V shade(int x,int y,int idx){
  Pixel &p=px[idx];float sx=(x-W*.5f)/L,sy=(H*.5f-y)/L;
  if(p.z<=0)return bg+V{12,16,13}*sat(.5-sy);
  float d=1/p.z;V v=az+ax*sx+ay*sy,P=eye+v*d,N=p.n.unit();v=-v.unit();
  if(v.dot(N)<0)N=-N;
  float nv=max(0.f,N.dot(v)),fr=sq(sq(1-nv));
  V R=N*(2*nv)-v;
  V C=col(p.m.c);int typ=p.m.type;
  V key={-.466f,.8f,.38f},rim={.355f,.726f,-.59f};
  float k=N.dot(key),b=N.dot(rim);float dir=.36+.16*N.y+.48*max(k,0.f)+.13*max(0.f,b);
  // Apertures of a virtual product-photo studio in reflection space
  float a=R.x+.26f*R.z,c=R.z-.26f*R.x;
  float soft=sm(.37,.97,R.y);
  float panel=sm(.30,.14,fabsf(a+.46f))*sm(.38,.57,R.y)*sm(-.48,-.32,c);
  float bar=sm(.13,.045,fabsf(c+.57f))*sm(.12,.46,R.y);
  float edgeLight=sm(.94,1,R.x)*sm(-.18,.04,R.y);
  float glint=sm(.975,.999,R.dot(key));
  V refl=V{12,18,24}+V{80,91,97}*soft+V{230,212,179}*panel+V{161,207,220}*bar+V{240,167,101}*edgeLight+V{270,222,164}*glint;
  float g=random01(idx+173)-.5;
  if(typ==3){
   float s=P.z*57+P.y*52+1.07f*sinf(P.x*.96+P.z*3)+.43f*sinf(P.z*9.5+P.x*4.3)+.34f*sinf(P.y*19-P.x*2);
   C=C*(.94f+.087f*sinf(s)+.042f*sinf(s*1.7)+.055f*sinf(.234*s)+.08f*g);
  }
  if(typ==7){float z=N.dot(spin(V{.26f,.52f,.815f}.unit(),Z,-roll));float p=abs(z);
   C=col(0xee2e13);if(p>.67&&p<.72||p>.78&&p<.813||p>.975)C=col(0xffcb68);
   C=C*(.86+.31*max(0.f,-R.z));}
  // Screen-space contact darkening. View-normal test rejects points on the same plane.
  float occ=0;
  if(typ!=4){
    const int ix[12]={1,-2,3,-1,-5,7,2,-10,14,-1,-17,19},iy[12]={-1,-1,2,4,-2,-3,9,7,4,-16,-12,-13};
    float scale=.84*S*(.86+g*.25);
    for(int i=0;i<12;i++){
     int dx=roundf(ix[i]*scale),dy=roundf(iy[i]*scale),xx=x+dx,yy=y+dy;
     if(unsigned(xx)>=W||unsigned(yy)>=H)continue;
     float q=px[yy*W+xx].z,delta=q-p.z;if(q<.00001f||delta<=.000005f)continue;
     float off=delta*d*L; if(off>160*S)continue;
     V vec=v*off+ax*dx-ay*dy;
     occ+=sat(N.dot(vec)/sqrtf(.1f+vec.l2())-.09f)*(1-off/(160*S));
    }
  }
  float ao=max(.41f,1-occ*.104f);
  V out=C*V{1.05f,1,.93f}*dir+V{5,10,13}*(1-dir);
  if(typ==4)out=C*(1.32f*p.m.power)+one*14;
  if(typ==1||typ==6){
    float h=R.y*.82f+R.x*.39f-.13f*R.z;
    float strips=sm(.09,.018,fabsf(h-.19f))*1.18+sm(.15,.04,fabsf(h+.34f))*.6+sm(.32,.015,fabsf(h-.6f))*.3;
    if(typ==6){strips*=.42;strips+=.27f*sq(sinf(P.x*.8+P.z*1.54));}
    out=C*(.24+.37*dir+.3*soft+strips*.49+.075*g)+refl*(C/255.f+one*.16f)*.64f+V{7,12,17}*(1-soft);
  }else if(typ!=4){
    float sp=typ==2?.35:typ==7?.91:typ==3?.074:.038;
    out=out+refl*(sp*(.55+fr*.88))+V{88,124,134}*(fr*(typ==5?.12f:.34f));
    if(typ==7)out=out+V{140,103,66}*(panel+.65f*bar+edgeLight+.42f*fr);
  }
  if(watt>0){V to=lit-P;float d2=to.l2();out=out+tint*(watt*(typ==7?.33f:1.f)*(.14f+.54f*max(0.f,to.dot(N)/sqrtf(.03f+d2)))/(.32f+d2*2));}
  if(shadowRadius>0&&typ!=7&&typ!=4&&P.y<shadowAt.y){
   V t=P-shadowAt;V d=t-key*t.dot(key);
   float r=shadowRadius*.84f+.16f*abs(t.y);
   float contact=sm(shadowRadius,0,sqrtf(sq(t.x)+sq(t.z)))*sm(2*shadowRadius,shadowRadius,-t.y);
   out=out*(1-.5f*sm(r*1.5f,r*.21f,sqrtf(d.l2()))/(1+abs(t.y))-.34f*contact);
  }
  float haze=sm(focus*1.8,focus*3.8,d);
  return mix(out*ao,bg+V{8,13,14},haze*.60);
 }
 void down(vector<V>&from,vector<V>&to,int w,int h){for(int j=0;j<h/2;j++)for(int i=0;i<w/2;i++){
  int k=(j*w+i)*2;to[j*(w/2)+i]=(from[k]+from[k+1]+from[k+w]+from[k+w+1])*.25;
 }}
 V sample(vector<V>&v,int w,int h,float x,float y){
  int i=min(w-2,max(0,int(x))),j=min(h-2,max(0,int(y))),k=j*w+i;
  x=sat(x-i);y=sat(y-j);
  return mix(mix(v[k],v[k+1],x),mix(v[k+w],v[k+w+1],x),y);
 }
 void finish(){
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){int idx=j*W+i;img[idx]=shade(i,j,idx);}
  down(img,small,W,H);down(small,med,W/2,H/2);down(med,low,W/4,H/4);
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   int idx=j*W+i;float def=sat(abs(1-focus*px[idx].z)*ap*3.4f-.08f);
   V p=img[idx];
   V q=sample(low,W/8,H/8,(i-3.5f)/8,(j-3.5f)/8);
   if(def>0){
    if(def<.4)p=mix(p,sample(small,W/2,H/2,(i-.5f)/2,(j-.5f)/2),def*2.5f);
    else if(def<.70)p=mix(sample(small,W/2,H/2,(i-.5f)/2,(j-.5f)/2),sample(med,W/4,H/4,(i-1.5f)/4,(j-1.5f)/4),(def-.4f)*3.333f);
    else p=mix(sample(med,W/4,H/4,(i-1.5f)/4,(j-1.5f)/4),q,(def-.7f)*3.333f);
   }
   float rad=sq((i-W*.5f)/W)+sq((j-H*.5f)/H)*.55;
   float v=1.035f-.71f*rad;
   p=p*v+q*sm(128,232,max({q.x,q.y,q.z}))*.14f;
   auto grade=[](float x){x=max(0.f,x*1.065f-5);if(x<202.f)return x;float s=x-202;return 202+s/(1+s*.016f);};
   img[idx]=V{grade(p.x)*1.015f,grade(p.y),grade(p.z)*.97f}+V{2.5,5,7};
  }
 }
 void save(){
  // Deterministic fine grain, indexed by sample and pixel.
  for(int i=0;i<W*H;i++){float gr=(random01(i+F*153127u)-.50)*5;V c=img[i]+one*gr;
   bytes[i*3]=(unsigned char)clamp(c.x,0.f,255.f);bytes[i*3+1]=(unsigned char)clamp(c.y,0.f,255.f);bytes[i*3+2]=(unsigned char)clamp(c.z,0.f,255.f);}
 }
 void screw(V p,float r,float a=0){
  disc(p,r,.06,brass,16);box(p+Y*.032,{r*1.48f,.005f,.025f},ink,0,rot(Y,a));
 }
 void table(float w=15,float h=9){
  box({0,-.895,0},{34,.54,24},oak,.07);
  for(int i=-10;i<10;i++)box({0,-.62f,i*1.26f},{30,.015,.012},ink);
  box({0,-.46f,0},{w+.44f,.34f,h+.44f},wood,.14);
  box({0,-.327f,0},{w+.23f,.12f,h+.23f},gold,.055);
  box({0,-.19f,0},{w,.269f,h},dark,.104);
  box({0,-.051f,0},{w-.25f,.04f,h-.25f},M{0x123338},.02);
  for(int i=-(int)w;i<=w;i++)box({i*.45f,-.027f,0},{.007,.003f,h-.45f},M{0x275156});
  for(int i=-(int)h;i<=h;i++)box({0,-.027f,i*.45f},{w-.45f,.003f,.007},M{0x275156});
  for(int i:{1,-1})for(int j:{1,-1})screw({i*(w*.5f-.29f),-.01f,j*(h*.5f-.29f)},.094,i*j*.73f);
 }
};
