// Include inside a Studio-derived class. All dimensions use the pitch radius.
// Pair horizontal neighbours at centre distance r1+r2 and equal r/teeth.
// With both angles at zero the red marks point north. Driver (small=true)
// presents a tooth to the +X side, follower presents a gap to the -X side.
// Positive angles are clockwise seen from above. No animation clock here.
static float gearScale(int teeth,float radius){return 12.f*radius/(1.15f*teeth);}
static float gearCore(int teeth,float radius){return radius-1.40f*(2*radius/teeth);}
static V gearPin(V center,int teeth,float radius,float angle){
 return center+circ(angle)*(.853f*gearCore(teeth,radius))+Y*(.357f*gearScale(teeth,radius));
}
void gear(V center,int teeth,float radius,float angle,M face,bool small){
 if(teeth<8 || radius<=0) return;
 const float s=gearScale(teeth,radius),module=2*radius/teeth;
 const float pressure=25.f*pi/180,base=radius*cosf(pressure),tip=radius+.89f*module;
 const float root=radius-1.15f*module,core=gearCore(teeth,radius);
 const float phase=small?pi*.5f:pi*1.5f+pi/teeth,half=.119f*s,edgeSize=.010f*s;
 const float inv=tan(pressure)-pressure;
 auto angleAt=[&](float rad){
  float t=sqrtf(max(0.f,sq(rad/base)-1));
  return (pi*.5f-.045f)/teeth+inv-(t-atanf(t));
 };
 // Root web, recessed backplate and cut flanks. The 25-degree involute
 // leaves clearance in the 12:24 pair throughout the mesh cycle.
 disc(center-Y*(.26f*s),root-.09f*s,.167f*s,ink,96);
 disc(center-Y*(.146f*s),root-.018f*s,.11f*s,edge,96);
 disc(center,root,.238f*s,brass,max(96,teeth*10));
 for(int j=0;j<teeth;j++){
  float theta=angle+phase+tau*j/teeth;
  constexpr int K=9;V outline[2*K+2];float r0=max(root,base);
  for(int k=0;k<=K;k++){
   float rad=k?mix(r0,tip,(k-1.f)/(K-1)):root-.046f*s;
   float w=angleAt(rad);
   outline[k]=circ(theta-w)*rad;
   outline[2*K+1-k]=circ(theta+w)*rad;
  }
  Pt top=project(center+circ(theta)*(.52f*root+.48f*tip)+Y*half,Y);
  for(int i=0;i<2*K+1;i++){
   V pa=outline[i],pb=outline[i+1],normal=Y.cross(pb-pa).unit();
   V mid=circ(theta)*((tip+root)*.50f);
   if(normal.dot(pa-mid)<0)normal=-normal;
   auto bevel=[&](V p){return project(center+mix(p,mid,.048f)+Y*half,Y);};
   Pt a=project(center+pa-Y*half,normal),b=project(center+pb-Y*half,normal);
   Pt c=project(center+pb+Y*(half-edgeSize),normal),d=project(center+pa+Y*(half-edgeSize),normal);
   quad(a,b,c,d,brass);
   Pt A=bevel(pa),B=bevel(pb);quad(d,c,B,A,gold);tri(top,A,B,brass);
  }
  // Close the portion of the flat top at the base without a coplanar seam.
  tri(top,project(center+mix(outline[0],circ(theta)*((tip+root)*.5f),.048f)+Y*half,Y),
      project(center+mix(outline[2*K+1],circ(theta)*((tip+root)*.5f),.048f)+Y*half,Y),brass);
 }
 disc(center+Y*(.115f*s),core,.073f*s,edge,96);
 disc(center+Y*(.149f*s),core-.051f*s,.054f*s,face,96);
 tor(center+Y*(.183f*s),Y,core-.036f*s,.018f*s,gold,112);
 tor(center+Y*(.185f*s),Y,core*.806f,.0115f*s,brass,112);
 tor(center+Y*(.181f*s),Y,core*.775f,.006f*s,silk,112);
 for(int j=0;j<teeth;j++){
  float th=angle+tau*j/teeth;
  box(center+Y*(.182f*s)+circ(th)*(core*.882f),{.042f*s,.02f*s,core*.088f},j%3?gold:silk,.005f*s,rot(Y,-th));
 }
 int holes=small?4:8;
 for(int j=0;j<holes;j++){
  float th=angle+(j+.5f)*tau/holes;
  V h=center+circ(th)*(core*.537f);
  disc(h+Y*(.184f*s),core*.149f,.028f*s,edge,36);
  disc(h+Y*(.199f*s),core*.13f,.017f*s,black,36);
  tor(h+Y*(.198f*s),Y,core*.14f,core*.009f,gold,36,8);
  if(!small && j>0){
   V p=center+circ(angle+j*tau/holes)*(core*.68f)+Y*(.189f*s);
   disc(p,.06f*s,.06f*s,brass,16);
   box(p+Y*(.032f*s),{.089f*s,.005f*s,.025f*s},ink,0,rot(Y,th));
  }
 }
 float hub=core*(small?.29f:.19f);
 disc(center+Y*(.216f*s),hub,.13f*s,gold,56);
 disc(center+Y*(.287f*s),hub*.76f,.078f*s,black,48);
 disc(center+Y*(.337f*s),hub*.59f,.06f*s,brass,48);
 V nut=center+Y*(.364f*s);
 disc(nut,hub*.365f,.06f*s,brass,32);
 box(nut+Y*(.032f*s),{hub*.54f,.005f*s,.025f*s},ink,0,rot(Y,angle+.27f));
 rod(center+Y*(.229f*s)+circ(angle)*(hub*.92f),center+Y*(.229f*s)+circ(angle)*(core*.828f),.046f*s,gold);
 V pin=gearPin(center,teeth,radius,angle);
 disc(pin-Y*(.098f*s),.155f*s,.073f*s,black,32);
 tor(pin-Y*(.030f*s),Y,.129f*s,.023f*s,gold,36);
 orb(pin,.119f*s,M{0xee1409,2},44);
}
