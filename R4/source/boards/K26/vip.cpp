#define main base_main
#include "base3.cpp"
#undef main
#include <queue>
#include <set>
#include <unordered_map>
#include <memory>
#include <ctime>
using namespace std;
struct Shape {
 Point a,b;double r,space;int l,n,kind;
 double len2;
 int pad=-1,id=-1;
 double sqdist(Point p)const{
 if(kind==0){
 double x=max(0.,abs(p.x-a.x)-b.x),y=max(0.,abs(p.y-a.y)-b.y);
 return x*x+y*y;
 }
 if(len2<1e-10)return (p-a).sq();
 Point z=b-a;double t=clamp(((p.x-a.x)*z.x+(p.y-a.y)*z.y)/len2,0.,1.);
 return (p-(a+z*t)).sq();
 }
 bool near(Point p,double d)const{return sqdist(p)<(r+d)*(r+d);}
};
vector<Shape> shapes;
vector<int> bins[300][160];
int layers[]={1,2,8,64,256,1024};
void put(Shape s){
 double x0=s.kind==0?s.a.x-s.b.x:min(s.a.x,s.b.x),x1=s.kind==0?s.a.x+s.b.x:max(s.a.x,s.b.x);
 double y0=s.kind==0?s.a.y-s.b.y:min(s.a.y,s.b.y),y1=s.kind==0?s.a.y+s.b.y:max(s.a.y,s.b.y);
 double r=s.r+s.space+.24;
 s.len2=(s.b-s.a).sq();
 s.id=int(shapes.size());shapes.push_back(s);
 for(int x=max(0,int(x0-r));x<=min(299,int(x1+r));x++)for(int y=max(0,int(y0-r));y<=min(159,int(y1+r));y++)bins[x][y].push_back(s.id);
}
void track(int n,int l,Point p,Point q,double w,bool emit){
 put({p,q,w/2,.1003,l<0?13:l?l:4095,n,l>0?2:1});
 if(emit)out<<n<<" "<<l<<" "<<p.x<<" "<<p.y<<" "<<q.x<<" "<<q.y<<" "<<w<<"\n";
}
void load(string file,bool emit=true){
 init();
 for(int j=0;j<pads.size();j++){
 Ob a=pads[j];double r=min(min(a.a,a.b),.042);
 put({a.p,{a.a-r,a.b-r},a.r+r,a.gap>.105?a.gap:.1003,a.l,a.n,0,0,j});
 }
 string line;ifstream masks("extract.log");while(getline(masks,line))if(line.find("mask ")==0){
 istringstream ss(line);string s;int l;double x,y,X,Y;ss>>s>>l>>x>>y>>X>>Y;
 put({{(x+X)/2,(y+Y)/2},{(X-x)/2,(Y-y)/2},0,.05,l==1?1:2,-1,0});}
 ifstream in(file);
 int n,l;Point p,q;double w;
 while(in>>n>>l>>p.x>>p.y>>q.x>>q.y>>w)track(n,l,p,q,w,emit);
}
struct Q{int f,g,i;bool operator<(const Q& q)const{return f>q.f;}};
struct Node{int g=0,prev=-1;unsigned char flag=0;};
struct Tile{
 Node nodes[2][1024];
 unsigned char occ[1024]={};
};
const int W=8192,N=W*4096;
int ds[]={1,-1,W,-W,1+W,1-W,W-1,-W-1};
const double trackW=.07;
struct Route{
 int n,scale,allowed=6,extra=0;
 bool blind=true;double step,offx=0,offy=0;
 vector<unique_ptr<Tile>> tiles;
 Route(int n,int scale):n(n),scale(scale),step(1./scale),tiles(N*6/1024){}
 Point pos(int i){return {107+offx+i%W*step,46+offy+i%N/W*step};}
 int loc(Point p){return int(round((p.x-107-offx)*scale))+W*int(round((p.y-46-offy)*scale));}
 Tile& tile(int i){
 int t=(i/(32*W))*(W/32)+(i%W)/32;
 if(!tiles[t])tiles[t]=make_unique<Tile>();
 return *tiles[t];
 }
 int key(int i){return (i%32)+((i/W)%32)*32;}
 Node &get(int i,int side){return tile(i).nodes[side][key(i)];}
 int viaType(int i){
 if(test(i)==3)return 1;
 if(!blind||(i/N!=0&&i/N!=2))return 0;
 Point p=pos(i);
 if(p.x<169||p.x>199||p.y<75||p.y>104)return 0;
 for(int j:bins[int(p.x)][int(p.y)]){
 auto &s=shapes[j];if(!(s.l&13))continue;
 if(s.n==n){
 if(s.kind==1&&s.near(p,.23))return 0;
 if(s.kind==0&&s.near(p,.267)&&(s.a-p).len()>.012)return 0;
 continue;
 }
 if(s.near(p,.225+s.space))return 0;
 }
 return 2;
 }
 int test(int i){
 auto &a=tile(i).occ[key(i)];if(a)return a;
 Point p=pos(i);int layer=layers[i/N];
 if(p.x<107.15||p.y<46.15||p.x>259.73||p.y>135.85)return a=1;
 bool via=p.x>107.38&&p.y>46.38&&p.x<259.5&&p.y<135.62;
 double rad=trackW/2+.5*step*step/.135;
 for(int j:bins[int(p.x)][int(p.y)]){
 auto &s=shapes[j];
 if(s.n==n){
 if(s.kind==1&&s.near(p,.23))via=false;
 if(s.kind==0&&s.near(p,.269)&&((s.a-p).len()>.012||s.r<.249))via=false;
 continue;
 }
 if((s.l&layer)&&s.near(p,rad+s.space))return a=1;
 if(via&&s.near(p,.225+s.space))via=false;
 }
 return a=via?3:2;
 }
 vector<int> search(int a,int b,int limit,double weight){
 int src[]={loc(pads[a].p),loc(pads[b].p)};
 int ly[]={pads[a].l,pads[b].l};
 priority_queue<Q> hp[2];
 int best=1000000000,join=-1,count=0,extra=0;
 auto push=[&](int side,int u,int i,int g){
 Node &s=get(i,side);
 if(s.flag==2||(s.flag&&s.g<=g))return;
 if(test(i)==1)return;
 s={g,u,1};
 auto &t=get(i,1-side);
 if(t.flag&&t.g+g<best){best=t.g+g;join=i;}
 int d=src[1-side];
 int x=abs(d%W-i%W),y=abs(d%N/W-i%N/W);
 int h=int(weight*(10*max(x,y)+4*min(x,y)))+((ly[1-side]&layers[i/N])?0:scale*10);
 hp[side].push({g+h,g,i});
 };
 for(int side=0;side<2;side++)for(int j=0;j<6;j++)if(ly[side]&layers[j])push(side,-1,src[side]+j*N,0);
 if(n==13)for(auto &s:shapes)if(s.n==13&&s.kind==1&&(s.a-pads[a].p).len()<20){
 for(int j=0;j<6;j++)push(0,-1,loc(s.a)+j*N,0);}
 int holes[2]={};
 while(!hp[0].empty()&&!hp[1].empty()&&count<limit){
 int side=count%2;
 auto [f,g,i]=hp[side].top();hp[side].pop();
 auto &s=get(i,side);
 if(s.g!=g||s.flag==2)continue;
 s.flag=2;count++;
 if(join>=0&&++extra>220)break;
 int last=i-s.prev;
 for(int j=0;j<8;j++)push(side,i,i+ds[j],g+(j<4?10:14)+(last==ds[j]||abs(last)>=N||s.prev<0?0:scale*2));
 int vt=viaType(i);if(vt){
 holes[side]++;
 for(int j=0;j<allowed;j++)if(i/N!=j&&(vt==1||j==2||j==0))push(side,i,i%N+j*N,g+scale*(vt==1?30:45));
 }
 }
 cerr<<n<<" res "<<scale<<" visited "<<count<<" via "<<holes[0]<<" "<<holes[1]<<" q "<<hp[0].size()<<" "<<hp[1].size()<<" ";
 if(join<0){cerr<<"failed "<<clock()<<endl;return {};}
 vector<int> p;
 for(int i=join;i!=-1;i=get(i,0).prev)p.push_back(i);
 reverse(p.begin(),p.end());
 for(int i=get(join,1).prev;i!=-1;i=get(i,1).prev)p.push_back(i);
 vector<Point> v;
 for(int j=1;j<p.size();j++)if(p[j]/N!=p[j-1]/N){
 Point q=pos(p[j]);for(auto t:v)if((q-t).len()<.45){cerr<<"too close\n";return {};}
 v.push_back(q);}
 cerr<<"pass "<<v.size()<<" len "<<p.size()*step<<" time "<<clock()<<endl;
 return p;
 }
 void write(vector<int>&p){
 for(int j=0;j+1<p.size();){
 int k=j+1,d=p[k]-p[j];
 if(abs(d)>=N)track(n,viaType(p[j])==2?-2:0,pos(p[j]),pos(p[j]),.45,true);
 else{
 while(k+1<p.size()&&p[k+1]-p[k]==d)k++;
 track(n,layers[p[j]/N],pos(p[j]),pos(p[k]),trackW,true);}
 j=k;}
 }
};
#ifndef FINE_LIB
int main(int argc,char**argv){
 freopen("vip.log","w",stderr);out.open(argv[2]);out.precision(10);load(argv[1]);
 int a,b,n;ifstream in(argv[3]);ofstream fail("vfail.txt");
 while(in>>n>>a>>b){
 bool ok=false;
 for(int s:{10,20,40}){
 Route r(n,s);if(s==10){r.offx=.0355;r.offy=-.0395;}auto p=r.search(a,b,500000,1.3);
 if(p.size()){r.write(p);ok=true;break;}
 }
 if(!ok)fail<<n<<" "<<a<<" "<<b<<"\n";
 }
}
#endif

