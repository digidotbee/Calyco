// CALYCO | Burgundy glass study
// Local coordinates use a unit cap height. +Z faces the viewer.
#include <cmath>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <cstdint>
using namespace std;
using F=float;
constexpr F pi=3.14159265359f, rad=pi/180.f;
inline F sq(F x){return x*x;}
inline F sat(F x){return max(0.f,min(1.f,x));}
inline F smooth(F a,F b,F x){F k=sat((x-a)/(b-a));return k*k*(3-2*k);}
inline F soft(F x,F w){return 1/(1+sq(x/w));}
inline F gauss(F x,F w){F k=x/w;return expf(-k*k);}
inline F ramp(F a,F b,F p){return a+(b-a)*p;}
struct V{
 F x,y,z;
 V operator+(V b)const{return{x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return{x-b.x,y-b.y,z-b.z};}
 V operator-()const{return{-x,-y,-z};}
 V operator*(V b)const{return{x*b.x,y*b.y,z*b.z};}
 V operator*(F b)const{return{x*b,y*b,z*b};}
 V operator/(F b)const{return *this*(1/b);}
};
F dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V unit(V v){return v/sqrtf(dot(v,v)+1e-16f);}
V mix(V a,V b,F p){return a+(b-a)*p;}
F peak(V a){return max(a.x,max(a.y,a.z));}
V turn(V v,F ax,F ay,F az){
 V q={v.x,v.y*cosf(ax)-v.z*sinf(ax),v.y*sinf(ax)+v.z*cosf(ax)};
 V w={q.x*cosf(ay)+q.z*sinf(ay),q.y,q.z*cosf(ay)-q.x*sinf(ay)};
 return{w.x*cosf(az)-w.y*sinf(az),w.x*sinf(az)+w.y*cosf(az),w.z};
}
F smax(F a,F b,F r){
 F h=max(0.f,r-abs(a-b));return max(a,b)+h*h*(.25f/r);
}
F smin(F a,F b,F r){return -smax(-a,-b,r);}
F fillet(F a,F b,F r){
 F x=a+r,y=b+r;
 return x<0||y<0?max(a,b):sqrtf(x*x+y*y)-r;
}
// CALYCO | Fixed burgundy glass installation.
// Unit cap height, with a front-lit studio and a lightly raked wall behind the lettering.
constexpr F widths[]={1.000f,.978f,.635f,.969f,1.000f,1.029f};
struct Letter{
 V center,x,y,z; F scale,half; int id;
 V local(V v)const{return V{dot(v,x),dot(v,y),dot(v,z)};}
 V world(V v)const{return x*v.x+y*v.y+z*v.z;}
 F outline(F u,F v)const{
  F a=abs(u);
  if(id==0||id==4||id==5){
   F bowl=abs(sqrtf(a*a+v*v)-(.515f-.059f))-.059f;
   if(id!=5)bowl=fillet(bowl,min(u-.060f,.170f+.435f*(u-.32f)-abs(v)),.007f);
   return bowl;
  }
  if(id==1){
   F diagonal=(a+.424f*v-.277f)*.92f;
   F outer=fillet(diagonal,abs(v)-.5f,.006f);
   F counter=fillet((a+.414f*v-.137f)*.924f,-v-.102f,.0045f);
   F below=fillet((a+.414f*v-.137f)*.924f,v+.217f,.006f);
   return fillet(outer,-min(counter,below),.004f);
  }
  if(id==2){
   F outer=fillet(a-half,abs(v)-.5f,.007f);
   return fillet(outer,-fillet(.119f-half-u,-.39f-v,.006f),.006f);
  }
  F upper=(a-.721f*v-.124f)*.8112f;
  F outside=smin(upper,a-.066f,.009f);
  F d=fillet(outside,abs(v)-.5f,.006f);
  F inner=(a-.741f*v+.041f)*.803f;
  return fillet(d,-smax(inner,-v-.006f,.01f),.006f);
 }
 F sdf(V p)const{
  F a=outline(p.x,p.y),b=abs(p.z)-.116f;
  b+=.006f*(p.y*p.y*3.8f+p.x*p.x*3.4f);
  b+=.004f*sq(sat(1.f+a*14.f));
  return fillet(a,b,.019f);
 }
 V normal(V p)const{
  F e=.00035f; V dx={e,0,0},dy={0,e,0},dz={0,0,e};
  return world(unit({sdf(p+dx)-sdf(p-dx),sdf(p+dy)-sdf(p-dy),sdf(p+dz)-sdf(p-dz)}));
 }
};
struct Hit{F t=1e5f;int id=-1;V n{};V q{};};
const V white={1,1,1};
struct Studio{
 Letter ch[6]; F time,span;F light;
 void pose(F p){
  time=p;light=.25f;
  F gaps[6]={.132f,.168f,-.099f,.081f,.182f,0.f};
  F total=0;for(int i=0;i<6;i++)total+=widths[i]+gaps[i];
  F cursor=-total*.5f;
  span=7.86f;
  for(int j=0;j<6;j++){
   F half=widths[j]*.5f;
   F u=cursor+half;cursor+=widths[j]+gaps[j];
   F pitch=(4.0f)*rad, yaw=-5.8f*rad;
   ch[j]={{u,0,0},turn({1,0,0},pitch,yaw,0),turn({0,1,0},pitch,yaw,0),turn({0,0,1},pitch,yaw,0),1,half,j};
  }
 }
 // Tight bounding boxes keep refraction rays cheap.
 bool intersect(int j,V origin,V dir,bool inside,Hit &h)const{
  const auto& obj=ch[j];
  V o=obj.local(origin-obj.center)/obj.scale,d=obj.local(dir);
  V inv={1/(d.x+1.e-19f),1/(d.y+1.e-19f),1/(d.z+1.e-19f)};
  V ext={.530f,.518f,.119f};
  V aa=(-ext-o)*inv,bb=(ext-o)*inv;
  F start=max(max(0.f,min(aa.x,bb.x)),max(min(aa.y,bb.y),min(aa.z,bb.z)));
  F end=min(min(h.t/obj.scale,max(aa.x,bb.x)),min(max(aa.y,bb.y),max(aa.z,bb.z)));
  if(start>=end)return false;
  F t=start;
  for(int k=0;k<62 && t<end;k++){
   V q=o+d*t;
   F dist=obj.sdf(q)*(inside?-1:1);
   if(dist<.00012f){
    h.t=t*obj.scale;h.id=j;h.n=obj.normal(q);h.q=q;return true;
   }
   t+=dist*.944f;
  }
  return false;
 }
 V cards(V p,V d)const{
  // Luminous panels in a dark studio, with long narrow strips along the edges.
  F a=d.x+.15f*p.x-.09f*light,b=d.y+.12f*p.y;
  F c=a+.31f*b;
  V env={.026f,.015f,.023f};
  env=env+V{1,.90,.83}*(1.9f*smooth(.28,.75,b-.22f*a)*smooth(1.13,.97,b-.15f*a));
  env=env+white*(5.7f*smooth(.112,.016,abs(c+.68f))*smooth(-.87f,-.32f,b));
  env=env+white*(6.2f*smooth(.092f,.052f,abs(c-.7f)));
  env=env+white*(1.6f*smooth(.18f,.025f,abs(b-.61f*a+.66f)));
  env=env+V{1,.73f,.70f}*(2.8f*gauss(b-.26f*a-.1f*light-.34f,.051f));
  env=env+V{1,.995f,.96f}*(4.7f*gauss(c+.085f-.31f*light,.027f)*smooth(-.55f,.08f,b));
  env=env+white*(2.5f*gauss(b+.39f*a-.72f,.025f));
  env=env+V{1,.98f,.96f}*(3.55f*gauss(c+.38f-.18f*light,.025f)*smooth(.06f,-.15f,b));
  env=env+V{1,.89f,.87f}*gauss(b+.55f*c-.87f,.022f)*5.4f;
  env=env+white*(1.9f*gauss(c+.048f-.15f*light,.013f));
  return env;
 }
 V transmitted(V p,V d)const{
  if(d.z>.25f)return cards(p,d);
  F u=p.x+.85f*d.x-.34f*light,v=p.y+.91f*d.y;
  F lum=.42f+.51f*smooth(-.51f,.40f,v-.26f*u)+.82f*gauss(v+.42f*u-.19f,.35f);
  lum+=1.28f*gauss(u-.24f*v+.34f,.18f)+1.8f*gauss(u+.48f*v-1.75,.098f);
  lum=ramp(lum,.16f,.65f*gauss(u+.58f*v+1.36f,.31f));
  lum+=.83f*gauss(v-.21f*u+.32f+.08f*light,.098f);
  lum+=1.31f*gauss(u+.51f*v-1.19f+.4f*light,.038f);
  lum+=1.35f*smooth(-.77f,-.1f,d.z);
  return mix(white*lum,cards(p,d),smooth(-.69f,.25f,d.z));
 }
 V shade(V o,V d,int id,Hit hit)const{
  V col{},through=white;
  int medium=-1;
  V h=o+d*hit.t;
  
  for(int depth=0;depth<10;depth++){
   const bool inside=medium>=0;
   if(inside){
    F l=hit.t/ch[id].scale;
    through=through*V{expf(-8.0f*l),expf(-32.f*l),expf(-22.0f*l)};
   }
   if(peak(through)<.0016f)break;
   V n=inside?-hit.n:hit.n;
   F c=sat(-dot(d,n));
   V reflection=d+n*(2*c);
   F eta=inside?1.49f:1.f/1.49f;
   F sn=eta*eta*(1-c*c);
   if(sn>=1.f){
    d=reflection;h=h+n*.00045f;
   }else{
    F ct=sqrtf(1-sn);
    F fres=.5f*(sq((eta*c-ct)/(eta*c+ct))+sq((c-eta*ct)/(c+eta*ct)));
    if(!inside){
     V glare=cards(h,reflection);
     V edge=ch[id].local(n);
     F side=1.f-abs(edge.z);
     F stripe=(h.x-.51f*h.y+.69f*reflection.x-1.26f*reflection.y)-3.64f*sinf(2*pi*time+.22f);
     F flare=.48f*gauss(stripe,.24f);
     glare=glare+white*(flare*(1.3f+side));
     // Narrow glints at the transition from the face to each bevel.
     F cut=sq(gauss(side-.16f,.082f));
     glare=glare+V{1,.90f,.87f}*(cut*5.6f*sat(.44f+reflection.y*.66f-.2f*reflection.x));
     glare=glare*(1-.46f*side);
     col=col+through*glare*fres;
    }else{
     col=col+through*cards(h,reflection)*(fres*.26f);
    }
    through=through*(1-fres);
    d=d*eta+n*(eta*c-ct);
    h=h-n*.00045f; medium=inside?-1:id;
   }
   Hit next;
   if(medium>=0){
    if(!intersect(id,h,d,true,next))break;
   }else{
    if(abs(d.z)<.966f){
     for(int j=0;j<6;j++) if(j!=id)intersect(j,h,d,false,next);
    }
    if(next.id<0){col=col+through*transmitted(h,d);break;}
   }
   hit=next;id=next.id;h=h+d*hit.t;
  }
  return col;
 }
 V primary(F x,F y,bool& fg)const{
  V o{x,y,5},d{0,0,-1}; Hit h;
  for(int j=0;j<6;j++){
   const auto& c=ch[j];if(abs(x-c.center.x)>.69f*c.scale||abs(y-c.center.y)>.69f*c.scale)continue;
   intersect(j,o,d,false,h);
  }
  if(h.id<0){fg=false;return {};}
  fg=true;return shade(o,d,h.id,h);
 }
};
F output(F c){c=max(0.f,c); if(c>.83f)c=.83f+.17f*(1-expf(-(c-.83f)*5.882f));return sqrtf(c);}
void frame(int width,int aa){
 Studio s;s.pose(0);
 int height=width/4;
 vector<unsigned char> rgba(width*height*4),shadow(width*height*4);
 #pragma omp parallel for schedule(dynamic,8)
 for(int y=0;y<height;y++){
  for(int x=0;x<width;x++){
   V color{};
   bool fg=false;
   F x0=(x+.5f-width*.5f)*s.span/width, y0=(height*.5f-y-.5f)*s.span/width;
   int n=aa,num=0;
   for(int i=0;i<n;i++)for(int j=0;j<n;j++){
    V px=s.primary(x0+((j+.5f)/n-.5f)*s.span/width,y0+((i+.5f)/n-.5f)*s.span/width,fg);
    if(fg){color=color+V{output(px.x),output(px.y),output(px.z)};num++;}
   }
   color=color*(255.f/max(1,num));
   auto off=(y*width+x)*4;
   rgba[off]=clamp<int>(color.x+.5f,0,255);
   rgba[off+1]=clamp<int>(color.y+.5f,0,255);
   rgba[off+2]=clamp<int>(color.z+.5f,0,255);
   rgba[off+3]=clamp<int>(255.f*num/(n*n)+.5f,0,255);
   // Reflected light falls toward the lower right. Distance softens the edges of the shadow.
   F a=0,rose=0,ref=0;
   for(const auto& l:s.ch){
     F ux=x0-l.center.x,uy=y0-l.center.y;
     if(abs(ux)>.91f||abs(uy)>.95f)continue;
     F v=l.outline(ux-.010f,uy+.014f);
     F shadow1=l.outline(ux-.044f,uy+.074f);
     F shadow2=l.outline(ux-.084f,uy+.121f);
     a+=.26f*gauss(max(0.f,v),.024f)+.125f*gauss(max(0.f,shadow1),.084f)+.064f*gauss(max(0.f,shadow2),.187f);
     rose+=.066f*gauss(shadow2,.052f)*sat(.42f+.67f*cosf(ux*8+uy*10+.98f*l.id));
     ref+=.045f*gauss(shadow2+.03f,.019f)*sat(.36f+.52f*cosf(ux*10-uy*12));
   }
   V sh=mix(V{41,15,21},V{209,1,12},sat(rose*5.9f+ref*3.4f));
   shadow[off]=sh.x;
   shadow[off+1]=sh.y;
   shadow[off+2]=sh.z;
   shadow[off+3]=clamp<int>(255*sat(a+rose)+.5f,0,255);
  }
 }
 fwrite(rgba.data(),1,rgba.size(),stdout);
 fwrite(shadow.data(),1,shadow.size(),stdout);
}
int main(int argc,char**argv){
 if(argc!=3)return 2;
 int w=atoi(argv[1]),aa=atoi(argv[2]);
 if(w%4||w<8||w>8192||aa<1||aa>9)return 1;
 frame(w,aa);
}
