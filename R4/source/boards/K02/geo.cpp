#include <algorithm>
#include <vector>
#include <cmath>
#include <string>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <queue>
#include <random>
#include <numeric>
#include <chrono>
using namespace std;
const double pi=acos(-1.),INF=1e8;
struct V{
 double x,y;
 V operator+(V b)const{return {x+b.x,y+b.y};}
 V operator-(V b)const{return {x-b.x,y-b.y};}
 V operator*(double s)const{return {x*s,y*s};}
 double dot(V b)const{return x*b.x+y*b.y;}
 double cross(V b)const{return x*b.y-y*b.x;}
 double sq()const{return dot(*this);}
 double len()const{return sqrt(sq());}
 V unit()const{return *this*(1./len());}
};
struct Seg{
 V a,b,d;double lo,hi,bot,top,inv;
 Seg(V p,V q):a(p),b(q),d(q-p),lo(min(a.x,b.x)),hi(max(a.x,b.x)),bot(min(a.y,b.y)),top(max(a.y,b.y)),inv(d.sq()?1/d.sq():0){}
 V proj(V p)const{return a+d*clamp((p-a).dot(d)*inv,0.,1.);}
 double dsq(V p)const{return (proj(p)-p).sq();}
 bool hit(const Seg&t,double r)const{
 if(lo>t.hi+r||hi<t.lo-r||bot>t.top+r||top<t.bot-r)return false;
 double rr=r*r;
 if(dsq(t.a)<rr||dsq(t.b)<rr||t.dsq(a)<rr||t.dsq(b)<rr)return true;
 return d.cross(t.a-a)*d.cross(t.b-a)<0&&t.d.cross(a-t.a)*t.d.cross(b-t.a)<0;
 }
};
struct Pad{
 int n;string ref;V c;double w,h,r;V drill;double hole;string name;
 V mid()const{return drill+(c-drill)*.75;}
};
vector<Pad>P;
struct Obs{
 int n,l; Seg core;double rad;bool box;
 bool hit(const Seg&s,double gap)const{
 double r=rad+gap;
 if(!box)return core.hit(s,r);
 if(core.lo>s.hi+r||core.hi<s.lo-r||core.bot>s.top+r||core.top<s.bot-r)return false;
 V a=core.a,b=core.b,c{a.x,b.y},d{b.x,a.y};
 auto inside=[&](V p){return p.x>=a.x&&p.x<=b.x&&p.y>=a.y&&p.y<=b.y;};
 return inside(s.a)||inside(s.b)||s.hit({a,c},r)||s.hit({b,c},r)||s.hit({a,d},r)||s.hit({b,d},r);
 }
};
vector<Obs>obs;
struct Link{int a,b,n;double l;vector<V>path;int layer;int force=-1;};
vector<Link>L;
double width(int n){return n==1||n==2||n==11||n==12||n==33||n==40?.6:.4;}
int seed;
void init(){
 ifstream f("pads.txt");Pad p;
 while(f>>p.n>>p.ref>>p.c.x>>p.c.y>>p.w>>p.h>>p.r>>p.drill.x>>p.drill.y>>p.hole){
 getline(f,p.name);P.push_back(p);V d{p.w/2-p.r,p.h/2-p.r};
 obs.push_back({p.n,-1,{p.c-d,p.c+d},p.r,d.x*d.y>1.e-10});
 }
 vector<Link>A;
 for(int j=0;j<P.size();j++)for(int k=0;k<j;k++)if(P[j].n==P[k].n&&P[j].n!=11&&P[j].n){
 A.push_back({j,k,P[j].n,(P[j].mid()-P[k].mid()).len()});
 }
 sort(A.begin(),A.end(),[](auto&a,auto&b){return a.l<b.l;});
 vector<int>group(P.size());iota(group.begin(),group.end(),0);
 for(auto&e:A)if(group[e.a]!=group[e.b]){
 int g=group[e.a];for(int&h:group)if(h==g)h=group[e.b];
 if(e.n==12){
 string names=P[e.a].ref+" "+P[e.b].ref;
 if(names.find("P101")!=string::npos||names.find("C101")!=string::npos||names.find("Q202")!=string::npos||names.find("R304.1")!=string::npos&&names.find("Q302")!=string::npos){if(names.find("D301")!=string::npos)e.force=0; L.push_back(e);}
 }else L.push_back(e);
 }
 auto addNode=[&](string name,V c){Pad p{};p.n=12;p.ref=name;p.c=p.drill=c;P.push_back(p);};
 auto join=[&](string a,string b){
 int i=-1,j=-1;for(int k=0;k<P.size();k++){if(P[k].ref==a)i=k;if(P[k].ref==b)j=k;}
 if(i<0||j<0)abort();
 L.push_back({i,j,12,(P[i].c-P[j].c).len(),{},0,1});
 };
 addNode("H1",{139.827,85.55});addNode("H2",{139.827,105.92});
 join("D301.2","H1");join("H1","R304.1");join("H1","H2");join("D201.2","H2");join("H2","R204.1");
}
struct State{
 double f,g;int a,b;
 bool operator<(const State&v)const{return f>v.f;}
};
struct Sol{double price;vector<V>path;int l;};
double bend=.39,clearance=.38,gnd=.62,high=.70;
double gap(int n,const Obs&o){
 return width(n)*.5+(o.n==12||n==12?high:o.n==11?gnd:clearance);
}
bool front(int n){return n==5||n==9||n==45||n==47||n==30||n==26||n==21||n==17;}
Sol search(V a,V b,int n,int l,double bound,double slack){
 Seg line(a,b);double direct=line.d.len();
 if(direct>=bound)return {INF};
 vector<Obs>near;
 for(auto&o:obs)if(o.n!=n&&(o.l<0||o.l==l)){
 double r=gap(n,o);
 if(o.hit(line,slack+r)){
 near.push_back(o);near.back().rad+=r;
 }
 }
 auto visible=[&](V u,V v){
 Seg e(u,v);
 for(auto&o:near)if(o.hit(e,0))return false;
 return true;
 };
 if(visible(a,b))return {direct,{a,b},l};
 if(bound<=direct+bend)return {INF};
 vector<V>pts{a,b};
 vector<double>h{direct,0};
 auto add=[&](V p){
 if(p.x<88.95||p.x>187.55||p.y<52.9||p.y>130.75)return;
 double z=(p-b).len();
 if((p-a).len()+z+bend>=bound||line.dsq(p)>slack*slack||z<.48||(p-a).sq()<.48*.48)return;
 if(!visible(p,p))return;
 pts.push_back(p);h.push_back(z);
 };
 for(auto&o:near){
 auto&s=o.core;
 for(int k=0;k<16;k++){
 double t=(k+.5)*pi/8;V unit{cos(t),sin(t)};
 V c=o.box?V{unit.x>0?s.hi:s.lo,unit.y>0?s.top:s.bot}:unit.dot(s.d)>0?s.b:s.a;
 double r=o.rad*1.023+.012;
 add(c+unit*r);
 if(s.d.sq()>.0001||k%2==0)add(c+unit*(r+.29));
 }
 }
 vector<double>d(pts.size(),INF);vector<int>parent(pts.size(),-1);
 priority_queue<State>q;q.push({direct,0,-1,0});
 while(!q.empty()){
 auto [f,g,i,j]=q.top();q.pop();
 if(f>=bound)return {INF};
 if(d[j]<=g)continue;
 if(i>=0&&!visible(pts[i],pts[j]))continue;
 d[j]=g;parent[j]=i;
 if(j==1){
 vector<V>v;while(j!=-1){v.push_back(pts[j]);j=parent[j];}
 reverse(v.begin(),v.end());return {g,v,l};
 }
 V prev=i<0?V{0,0}:(pts[j]-pts[i]).unit();
 for(int k=1;k<pts.size();k++){
 if(d[k]<INF)continue;
 V step=pts[k]-pts[j];double dist=step.len();
 if(dist<.38||i>=0&&prev.dot(step)<.53*dist)continue;
 double v=g+dist+(k==1?0:bend);
 if(v+h[k]>=bound)continue;
 q.push({v+h[k],v,j,k});
 }
 }
 return {INF};
}
void route(Link&e){
 int n=e.n;V a=P[e.a].mid(),b=P[e.b].mid();
 int pref=front(n)?0:1;
 Sol best{INF};
 for(double slack:{2.35,5.,10.}){
 for(int l:{pref,1-pref}){
 if(e.force!=-1&&l!=e.force)continue;
 double bias=l==pref?0:min(1.8,.16+.024*e.l);
 auto r=search(a,b,n,l,min(best.price-bias,e.l+2*slack+2),slack);
 if(r.price+bias<best.price){best=r;best.price+=bias;}
 }
 if(best.price<INF)break;
 }
 e.path=best.path;e.layer=best.l;
 for(int j=1;j<e.path.size();j++)obs.push_back({n,e.layer,{e.path[j-1],e.path[j]},width(n)/2,false});
}
int main(int argc,char**argv){
 if(argc>1)seed=atoi(argv[1]);if(argc>2)bend=atof(argv[2]);if(argc>3)gnd=atof(argv[3]);if(argc>4)high=atof(argv[4]);if(argc>5)clearance=atof(argv[5]);
 init();
 mt19937 rng(seed);
 vector<pair<double,int>>order;
 for(int k=0;k<L.size();k++){
 auto&e=L[k];double z=e.l;
 if(e.n==5||e.n==9)z*=.065;
 else if(e.n==40||e.n==1)z*=.34;
 else if(e.n==12)z*=.042;
 if(e.n==1||e.n==40)z*=.42;
 if(e.n==45||e.n==47)z*=.23;
 if(e.n==10||e.n==6)z*=.45;
 if(seed)z*=.4+(rng()%1500)/1000.;
 order.emplace_back(z,k);
 }
 sort(order.begin(),order.end());
 ofstream f("tracks.txt");f<<fixed<<setprecision(6);
 int fail=0,segs=0;double total=0;
 for(auto [z,k]:order){
 Link&e=L[k];
 route(e);auto&v=e.path;
 if(v.empty()){cout<<k<<" FAILED"<<endl;cerr<<"failed "<<e.n<<" "<<P[e.a].ref<<" "<<P[e.b].ref<<endl;fail++;continue;}
 double len=0;
 for(int j=1;j<v.size();j++){
 V a=v[j-1],b=v[j];
 f<<e.n<<" "<<width(e.n)<<" "<<e.layer<<" "<<a.x<<" "<<a.y<<" "<<b.x<<" "<<b.y<<"\n";
 len+=(a-b).len();segs++;
 }
 total+=len;cout<<k<<" "<<e.n<<" "<<P[e.a].ref<<" "<<P[e.b].ref<<" "<<e.l<<" -> "<<len<<" "<<v.size()-1<<" "<<e.layer<<endl;
 }
 cerr<<L.size()<<" links, failed "<<fail<<" length "<<total<<" segments "<<segs<<endl;
}
