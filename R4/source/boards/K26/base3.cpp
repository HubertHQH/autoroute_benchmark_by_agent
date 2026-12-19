#include <algorithm>
#include <cmath>
#include <vector>
#include <array>
#include <tuple>
#include <string>
#include <sstream>
#include <fstream>
#include <iostream>
#include <map>
using namespace std;
struct Point{
 double x,y;
 Point operator+(Point b)const{return {x+b.x,y+b.y};}
 Point operator-(Point b)const{return {x-b.x,y-b.y};}
 Point operator*(double b)const{return {x*b,y*b};}
 double sq()const{return x*x+y*y;}
 double len()const{return sqrt(sq());}
};
struct Ob{
 Point p; double a,b,r; int n,l; double gap; int kind;
 bool intersect(Point q,double d)const{
 double x=max(0.,abs(q.x-p.x)-a),y=max(0.,abs(q.y-p.y)-b);
 return x*x+y*y<(r+d)*(r+d);
 }
};
vector<Ob> cells[300][160],pads;
map<int,vector<int>> nets;
ofstream out;
void add(Ob o){
 for(int x=int(o.p.x-o.a-o.r-.62);x<=int(o.p.x+o.a+o.r+.62);x++)
 for(int y=int(o.p.y-o.b-o.r-.62);y<=int(o.p.y+o.b+o.r+.62);y++)
 if(x>=0&&y>=0&&x<300&&y<160)cells[x][y].push_back(o);
}
bool ok(Point p,double r,int n,int l,bool via=false){
 if(p.x<107.2+r||p.x>259.68-r||p.y<46.2+r||p.y>135.8-r)return false;
 for(auto &o:cells[int(p.x)][int(p.y)]){
 if(!(o.l&l))continue;
 if(o.n==n){
 if(!via||o.kind==2)continue;
 if(o.intersect(p,r+(o.kind==1?.03:.055)))return false;
 }else if(o.intersect(p,r+o.gap))return false;
 }
 return true;
}
bool seg(Point a,Point b,int n,int l,double w,bool commit=false){
 int k=max(1,int(ceil((b-a).len()/.06)));
 for(int j=0;j<=k;j++){
 Point q=a+(b-a)*(double(j)/k);
 if(commit)add({q,0,0,w/2,n,l,.106,2});
 else if(!ok(q,w/2+.004,n,l))return false;
 }
 if(commit&&(b-a).len()>1e-6)out<<n<<" "<<l<<" "<<a.x<<" "<<a.y<<" "<<b.x<<" "<<b.y<<" "<<w<<"\n";
 return true;
}
void putvia(Point q,int n){
 add({q,0,0,.225,n,4095,.103,1});
 out<<n<<" 0 "<<q.x<<" "<<q.y<<" "<<q.x<<" "<<q.y<<" 0.45\n";
}
void init(){
 ifstream in("pads");
 string s;
 while(getline(in,s)){
 istringstream ss(s);
 int n,l,sh;double x,y,u,v,X,Y,t,d,e;string ref;
 ss>>n>>x>>y>>u>>v>>X>>Y>>sh>>t>>d>>e>>l>>ref;
 double a=(X-u)/2,b=(Y-v)/2,r=(sh==0||sh==2)?min(a,b):0;
 if(!l) continue;
 Ob o={{(u+X)/2,(v+Y)/2},a-r,b-r,r,n,l==3?4095:l,(n==0?.505:.103),0};
 if(d>0&&n==0)o.gap=.18;
 if(n)nets[n].push_back(int(pads.size()));
 pads.push_back(o);add(o);
 }
}
bool done[5000]={};
const int rails[]={9,143,77,147,144,306,307,103};
bool plane(int n){for(int m:rails)if(m==n)return true;return false;}
bool power(int n){return plane(n)||n==1||n==3||n==8||n==50||n==52||n==104||(n>=176&&n<=179)||(n>=184&&n<=186)||(n>=299&&n<=304)||n==360||n==381||n==604||n==626||n==864;}
bool goodplane(Point p,int n){
 if(n==9&&(p-Point{254.675,84.626}).len()<.48)return false;
 if(n==77&&(p-Point{180.536,84.161}).len()<.52)return false;
 return true;
}
int pa[5000];
int root(int i){return pa[i]==i?i:pa[i]=root(pa[i]);}
int main(){
 out.open("base3.txt");out.precision(10);init();
 vector<tuple<double,int,int>> pairs;
 for(auto &[n,v]:nets)for(int i:v){
 pa[i]=i;
 for(int j:v)if(j<i){
 double d=(pads[i].p-pads[j].p).len();
 if(d<(plane(n)?(pads[i].p.x>170&&pads[i].p.x<198?1.55:1.35):4.))pairs.emplace_back(d,i,j);
 }}
 sort(pairs.begin(),pairs.end());int cnt=0;
 for(auto [d,i,j]:pairs){
 if(root(i)==root(j))continue;
 Ob a=pads[i],b=pads[j];int l=a.l&b.l;
 if(!(l&3))continue;if(d<0.51&&(a.intersect(b.p,0)||b.intersect(a.p,0))){pa[root(i)]=root(j);continue;}
 l=l&1?1:2;
 double w=power(a.n)?(d>1.4?.25:.19):.12;
 Point p=a.p,q=b.p,h=q-p;double z=min(abs(h.x),abs(h.y));
 Point t={copysign(z,h.x),copysign(z,h.y)};
 for(Point m:{p+t,q-t}){
 if(seg(p,m,a.n,l,w)&&seg(m,q,a.n,l,w)){
 seg(p,m,a.n,l,w,true);seg(m,q,a.n,l,w,true);
 pa[root(i)]=root(j);cnt++;break;
 }
 }
 }
 cerr<<"shorts "<<cnt<<endl;
 vector<Point> delta;
 for(int i=-18;i<=18;i++)for(int j=-18;j<=18;j++)if(i*i+j*j>=25&&i*i+j*j<=324)delta.push_back({i*.1,j*.1});
 sort(delta.begin(),delta.end(),[](Point a,Point b){auto cost=[](Point a){return a.len()+((a.x*a.y==0||abs(a.x)==abs(a.y))?0.:.18);};return cost(a)<cost(b);});

 for(int n:rails)for(int i:nets[n])if(pads[i].l==4095)done[root(i)]=true;
 cnt=0;
 for(int n:rails)for(int i:nets[n]){
 Ob a=pads[i];if(done[root(i)])continue;
 if(n==9&&a.a>1.4&&a.b>1.4){
 int cntthermal=0;
 for(double x:{-.6,.6})for(double y:{-.6,.6}){
 Point q=a.p+Point{x,y};bool clear=true;
 for(auto &o:cells[int(q.x)][int(q.y)])if((o.n!=9||o.kind==1)&&o.intersect(q,.225+o.gap))clear=false;
 if(clear){putvia(q,n);cntthermal++;}
 }
 if(cntthermal){done[root(i)]=true;continue;}
 }
 for(Point t:delta){
 Point q=a.p+t;
 if(a.p.x>170&&a.p.x<198&&a.p.y<104&&a.p.y>76){
 bool used=false;
 for(auto &o:cells[int(q.x)][int(q.y)])if(o.n==n&&o.kind==1&&(o.p-a.p).len()<1.48&&seg(a.p,o.p,n,a.l,.14)){
 seg(a.p,o.p,n,a.l,.14,true);done[root(i)]=true;used=true;break;}
 if(used)break;
 }
 if(!goodplane(q,n)||!ok(q,.225,n,4095,true))continue;
 double w=q.x>170&&q.x<198?.13:.20;
 if(!seg(a.p,q,n,a.l,w))continue;
 seg(a.p,q,n,a.l,w,true);putvia(q,n);done[root(i)]=true;cnt++;break;
 }
 }
 cerr<<"fans "<<cnt<<endl;return 0;
}

