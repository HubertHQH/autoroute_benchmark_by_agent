#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <queue>
#include <numeric>
#include <string>
#include <sstream>
#include <iomanip>
#include <chrono>
using namespace std;
struct P {
 double x,y;
 P operator+(P p) const{return {x+p.x,y+p.y};}
 P operator-(P p) const{return {x-p.x,y-p.y};}
 P operator*(double a) const{return {x*a,y*a};}
 double dot(P p) const{return x*p.x+y*p.y;}
 double norm() const{return dot(*this);}
 double len() const{return sqrt(norm());}
};
ostream& operator<<(ostream&o,P a){return o<<a.x<<" "<<a.y;}
double sq(double a){return a*a;}
double pointseg(P p,P a,P b){
 P d=b-a; double k=d.dot(p-a);if(k<=0)return (p-a).norm();if(k>=d.norm())return (p-b).norm();
 return (p-a-d*(k/d.norm())).norm();
}
double cross(P a,P b,P c){return (b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);}
double segseg(P a,P b,P c,P d){
 if(cross(a,b,c)*cross(a,b,d)<0 && cross(c,d,a)*cross(c,d,b)<0)return 0;
 return min({pointseg(a,c,d),pointseg(b,c,d),pointseg(c,a,b),pointseg(d,a,b)});
}
double boxdist(P p,P h){return sq(max(0.,abs(p.x)-h.x))+sq(max(0.,abs(p.y)-h.y));}
double boxseg(P a,P b,P h){
 double r=min(boxdist(a,h),boxdist(b,h));
 if(r==0|| (a-b).norm()==0)return r;
 if(min(a.x,b.x)<=h.x&&max(a.x,b.x)>=-h.x&&min(a.y,b.y)<=h.y&&max(a.y,b.y)>=-h.y&&abs(cross(a,b,{0,0}))<=abs(a.x-b.x)*h.y+abs(a.y-b.y)*h.x)return 0;
 for(double x:{-h.x,h.x})for(double y:{-h.y,h.y})r=min(r,pointseg({x,y},a,b));return r;
}
constexpr int ALL=4095;
constexpr double V=.2032,D=.1016,C=.10175,H=.25012,R=.04445;
struct Ob{
 int n,l;P a,b;double r,d; P h;int type;
 double dist(P u,P v)const{
 if(h.x||h.y)return boxseg(u-a,v-a,h);
 if(a.x==b.x&&a.y==b.y)return pointseg(a,u,v);
 return segseg(a,b,u,v);
 }
 bool bad(int net,int m,P u,P v,double rad,double hole)const{
 if(!(m&l))return false;
 if(net==n){
 if(!hole)return false;
 if(d)return (u-a).norm()<sq(d+hole+H);
 return type==0&&dist(u,v)<sq(r+hole+.075);
 }
 double lim=r+rad+C;
 if(hole)lim=max(lim,hole+H+r);
 if(d&&pointseg(a,u,v)<sq(d+H+rad))return true;
 return dist(u,v)<sq(lim);
 }
};
vector<Ob> obs;
vector<int> bins[135][135];
int np;vector<string> refs;
vector<int> nets[1000];
template<class F>bool each(P a,P b,double r,F f){
 for(int i=int(min(a.x,b.x)-r);i<=int(max(a.x,b.x)+r);i++)
 for(int j=int(min(a.y,b.y)-r);j<=int(max(a.y,b.y)+r);j++)if(f(bins[i][j]))return true;return false;
}
int add(Ob ob){
 int k=obs.size();obs.push_back(ob);
 each(ob.a,ob.b,ob.r+max(ob.h.x,ob.h.y),[&](auto&v){v.push_back(k);return false;});
 return k;
}
bool inside(P p,double r){
 double a=r+.501;
 return p.x>=30+a&&p.x<=125.89-a&&p.y>=30+a&&p.y<=120.17-a&&
 (p.x<=87.6935-a||p.x>=104.775+a||p.y<=109.7915-a);
}
bool ok(int n,int l,P a,P b,double r,double hole=0){
 if(!inside(a,r)||!inside(b,r))return false;
 if((l&ALL-3)&&min(a.x,b.x)<39.21+r&&min(a.y,b.y)<32.01+r)return false;
 if(max(a.y,b.y)>109.2&&min(a.x,b.x)<105.5&&max(a.x,b.x)>87&&boxseg(a-P{96.23425,120},b-P{96.23425,120},{8.54075,10.2085})<sq(r+.501))return false;
 return !each(a,b,r+H,[&](auto&v){for(int k:v)if(obs[k].bad(n,l,a,b,r,hole))return true;return false;});
}
void readpads(){
 obs.reserve(200000);string line;ifstream f("pads");
 while(getline(f,line)){
 istringstream s(line);int n,l,sh; P a;double w,h,d,ang;string name;
 s>>n>>a.x>>a.y>>w>>h>>d>>l>>sh>>ang>>name;
 double r=sh==1?0:min(w,h)/2;
 if(n>=784&&n<=787)r=2.01; nets[n].push_back(obs.size());refs.push_back(name);
 add({n,l==2?ALL:1<<l,a,a,r,d/2,{max(0.,w/2-r),max(0.,h/2-r)},0});
 }
 np=obs.size();
}
void track(int n,int l,P a,P b,double r=R){if((a-b).norm()>1e-12)add({n,l,a,b,r,0,{},1});}
void via(int n,P a){add({n,ALL,a,a,V,D,{},2});}
void save(string name){
 ofstream o(name);o<<fixed<<setprecision(6);
 for(int i=np;i<obs.size();i++){
 auto &g=obs[i];if(g.type>0)o<<g.n<<" "<<g.l<<" "<<g.a<<" "<<g.b<<" "<<2*g.r<<"\n";
 }
}
P bend(P a,P b,int style){
 if(style)return bend(b,a,0);P d=b-a;double m=min(abs(d.x),abs(d.y));return a+P{copysign(m,d.x),copysign(m,d.y)};
}
bool link2(int n,int l,P a,P b,double r){
 for(int i=0;i<2;i++){P p=bend(a,b,i);
 if(ok(n,l,a,p,r)&&ok(n,l,p,b,r)){track(n,l,a,p,r);track(n,l,p,b,r);return true;}
 }return false;
}
