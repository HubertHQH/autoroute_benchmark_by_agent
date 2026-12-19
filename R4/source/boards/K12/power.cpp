#include "grid.h"
struct P{
 double x,y;
 P operator-(P p)const{return {x-p.x,y-p.y};}
 P operator+(P p)const{return {x+p.x,y+p.y};}
 P operator*(double k)const{return {x*k,y*k};}
 double dot(P p)const{return x*p.x+y*p.y;}
 double cross(P p)const{return x*p.y-y*p.x;}
 double len()const{return sqrt(dot(*this));}
};
struct L{
 P a,b;
 double d(P p)const{
  P v=b-a,r=p-a;
  return (r-v*clamp(r.dot(v)/max(1e-20,v.dot(v)),0.,1.)).len();
 }
 double d(L l)const{
  P v=b-a,w=l.b-l.a;
  if(v.cross(l.a-a)*v.cross(l.b-a)<0&&w.cross(a-l.a)*w.cross(b-l.a)<0)return 0;
  return min({d(l.a),d(l.b),l.d(a),l.d(b)});
 }
 double len()const{return (b-a).len();}
};
struct Wire{
 int n,z;L l;double w=.127;
};
struct Barrier{int n,z;L l;double limit;};
vector<Wire> tracks;
vector<Barrier> obs;
double clearance(L line,int n,int z){
 double r=.36;
 for(auto p:{line.a,line.b})r=min({r,p.x-94.605,187.575-p.x,p.y-61.925,111.715-p.y});
 double x0=min(line.a.x,line.b.x),x1=max(line.a.x,line.b.x),y0=min(line.a.y,line.b.y),y1=max(line.a.y,line.b.y);
 for(const auto &o:obs){
  if(o.n==n||!(o.z>>z&1))continue;
  double safe=r+o.limit;
  if(min(o.l.a.x,o.l.b.x)>x1+safe||max(o.l.a.x,o.l.b.x)<x0-safe||min(o.l.a.y,o.l.b.y)>y1+safe||max(o.l.a.y,o.l.b.y)<y0-safe)continue;
  r=min(r,line.d(o.l)-o.limit);
 }
 for(const auto&w:tracks){
  if(n==w.n||z!=w.z)continue;
  auto l=w.l;
  if(min(l.a.x,l.b.x)>x1+.9||max(l.a.x,l.b.x)<x0-.9||min(l.a.y,l.b.y)>y1+.9||max(l.a.y,l.b.y)<y0-.9)continue;
  r=min(r,line.d(l)-.129-w.w/2);
 }
 return max(.127,r*2);
}
double cap(int n){
 switch(n){
 case 151:case 152:case 153:case 154:case 155:case 164:case 165:return .6;
 case 2:case 3:case 4:case 5:case 38:case 251:return .45;
 case 1:case 13:case 250:case 258:case 262:case 169:case 304:return .30;
 default:return .127;
 }
}
int main(int argc,char**argv){
 init();
 for(auto &p:a){
  double x=p.x,y=p.y,u=p.w/2-p.r,v=p.h/2-p.r;
  P corners[]={{x-u,y-v},{x-u,y+v},{x+u,y+v},{x+u,y-v}};
  for(int i=0;i<4;i++)obs.push_back({p.n,p.l,{corners[i],corners[(i+1)%4]},p.r+p.c+.003});
 }
 auto mask=[&](double x,double y,double u,double v,double r,int z){
  obs.push_back({-1,z,{{x-u,y-v},{x+u,y+v}},r+.07});
 };
 mask(152.281,97.361,0,1,.6,8);mask(149.472,78.311,0,1,.6,8);mask(109.809,80.532,0,1,.6,8);
 mask(164.854,73.9,2,0,.6,8);mask(160.155,67.1,0,2,.6,8);mask(155.68,67.1,0,2,.6,8);
 mask(138.48,87.8,0,.2,.06,1);mask(138.48,87.8,.2,0,.06,1);
 ifstream f(string(argv[1])+".tr");
 ofstream out(string(argv[2])+".tr");out<<fixed<<setprecision(6);
 string line;
 while(getline(f,line)){
  Wire w;
  if(sscanf(line.c_str(),"%d%d%lf%lf%lf%lf",&w.n,&w.z,&w.l.a.x,&w.l.a.y,&w.l.b.x,&w.l.b.y)!=6)continue;
  if(w.z<0){obs.push_back({w.n,15,{w.l.a,w.l.a},.353});out<<line<<"\n";}
  else tracks.push_back(w);
 }
 stable_sort(tracks.begin(),tracks.end(),[](Wire l,Wire r){return cap(l.n)>cap(r.n);});
 vector<Wire> result;
 for(auto &w:tracks){
  double c=cap(w.n);
  if((w.z==1||w.z==2)&&!(w.n==1&&w.z==1)&&!(w.n==5&&w.z==2))c=.127;
  if(c==.127){result.push_back(w);continue;}
  auto choose=[&](L l){
   double limit=min(c,clearance(l,w.n,w.z));
   for(double v:{.6,.5,.45,.4,.35,.30,.25,.2,.18,.15})if(limit>=v)return v;
   return .127;
  };
  double basic=choose(w.l);
  int count=int(w.l.len()/.6);
  if(count<3||basic>=.3||basic>=c*.78){w.w=basic;result.push_back(w);continue;}
  auto start=w.l.a,delta=(w.l.b-w.l.a)*(1./count);
  double last=0;
  for(int i=0;i<count;i++){
   L l{start+delta*i,start+delta*(i+1)};
   double width=choose(l);
   if(width<max(.2,basic*1.35))width=basic;
   if(width==last)result.back().l.b=l.b;
   else result.push_back({w.n,w.z,l,width});
   w.w=max(w.w,width);last=width;
  }
 }
 for(auto&w:result)
  out<<w.n<<" "<<w.z<<" "<<w.l.a.x<<" "<<w.l.a.y<<" "<<w.l.b.x<<" "<<w.l.b.y<<" "<<w.w<<"\n";
}
