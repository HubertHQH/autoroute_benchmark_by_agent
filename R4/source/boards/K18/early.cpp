#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <vector>
#include <algorithm>
#include <queue>
#include <map>
#include <tuple>
#include <string>
#include <ctime>
using namespace std;
const int W=1101,H=901,M=W*H,L=6,N=L*M;
const double X=107.036328,Y=45.997157,S=.1;
int xx(int a){return a%W;}
int yy(int a){return a%M/W;}
double fx(int a){return X+xx(a)*S;}
double fy(int a){return Y+yy(a)*S;}
int cell(double x,double y){return int(round((y-Y)/S))*W+int(round((x-X)/S));}
struct Pad{
 int n,l,k;string r,num,name;
 double x,y,a,b,rad,drill;
 int c;
};
map<int,vector<Pad>> pads;
short obs[N],vo[M],goal[N];
int dista[N],prevv[N];
void mark(short &v,int n){if(v&&v!=n)v=-1;else v=n;}
void stamp(Pad &p){
 double a=p.a-p.rad,b=p.b-p.rad;
 for(int i=max(0,xx(p.c)-int(p.a/S)-7);i<=min(W-1,xx(p.c)+int(p.a/S)+7);i++)
 for(int j=max(0,yy(p.c)-int(p.b/S)-7);j<=min(H-1,yy(p.c)+int(p.b/S)+7);j++){
  int c=i+j*W;
  double u=abs(fx(c)-p.x),v=abs(fy(c)-p.y);
  double d=hypot(max(0.,u-a),max(0.,v-b))-p.rad;
  if(d<.184||p.drill&&hypot(u,v)<p.drill/2+.305){
   for(int l=0;l<L;l++)if(l==p.l||p.drill)mark(obs[c+l*M],p.n);
  }
  if(d<.351||p.drill&&hypot(u,v)<p.drill/2+.476)mark(vo[c],(d<.14||p.drill)?-1:p.n);
 }
}
void readpads(){
 ifstream in("pads.txt");string line;
 while(getline(in,line)){
  Pad p; double th,dy,rr; int side;
  istringstream ss(line);
  ss>>p.n>>p.r>>p.num>>p.x>>p.y>>p.a>>p.b>>th>>p.k>>p.drill>>dy>>side>>rr>>p.name;
  if(int(th)%180)swap(p.a,p.b);
  p.drill=max(p.drill,dy);
  p.a/=2;p.b/=2;
  p.rad=(p.k==0||p.k==2)?min(p.a,p.b):(p.k==4?rr/1e6:0.);
  p.l=side==0?0:1;
  p.c=cell(p.x,p.y);
  if(!p.n)p.n=-1;
  stamp(p);
  if(p.n>0)pads[p.n].push_back(p);
 }
 for(int i=0;i<M;i++){
  int t=min({xx(i),W-1-xx(i),yy(i),H-1-yy(i)});
  if(t<3)for(int l=0;l<L;l++)obs[i+l*M]=-1;
  if(t<5)vo[i]=-1;
 }
}
void wire(int a,int n,bool via){
 int c=a%M;
 int r=via?6:4;
 for(int i=-r;i<=r;i++) for(int j=-r;j<=r;j++){
  int q=c+i+j*W,d=i*i+j*j;
  if(q<0||q>=M)continue;
  if(via){
   if(d<=16)for(int l=0;l<L;l++)mark(obs[q+l*M],n);
   if(d<=33)mark(vo[q],d<22?-1:n);
  }else{
   if(d<=5)mark(obs[a+i+j*W],n);
   if(d<=16)mark(vo[q],n);
  }
 }
}
int dirs[]={-1,1,W,-W,W+1,W-1,-W+1,-W-1};
struct Item{int f,g,c;bool operator<(const Item&b)const{return f!=b.f?f>b.f:g<b.g;}};
ofstream out("route.txt"),logf1("route.log");
int vias=0,good=0,bad=0;
void seg(int a,int b,int n){
 out<<n<<" "<<(b<0?-1:a/M)<<" "<<fx(a)<<" "<<fy(a);
 if(b>=0)out<<" "<<fx(b)<<" "<<fy(b)<<" 0.1";
 out<<"\n";
}
vector<int> search(Pad p,Pad t,bool plane){
 int n=p.n;priority_queue<Item> heap;
 vector<int> visited;
 auto add=[&](int a,int b,int g){
  if(obs[b]&&obs[b]!=n||dista[b]&&dista[b]<=g)return;
  if(!dista[b])visited.push_back(b);
  dista[b]=g;prevv[b]=a;
  int dx=abs(xx(b)-xx(t.c)),dy=abs(yy(b)-yy(t.c));
  int h=plane?0:(12*max(dx,dy)+5*min(dx,dy)+(b/M!=t.l&&!t.drill?230:0));
  heap.push({g+h,g,b});
 };
 for(int l=0;l<L;l++)if(p.drill||l==p.l)add(-1,p.c+l*M,1);
 int end=-1,best=10000000;bool usevia=false;
 while(!heap.empty()&&visited.size()<(plane?10000:165000)){
  Item e=heap.top();heap.pop();
  int a=e.c,c=a%M;
  if(dista[a]!=e.g)continue;
  if(e.g>=best)break;
  if(plane?goal[a]==n:(c==t.c&&(t.drill||a/M==t.l))){end=a;usevia=false;break;}
  if(!vo[c]||vo[c]==n){
   if(plane){
    if(e.g+118<best)end=a,best=e.g+118,usevia=true;
   }else for(int l=0;l<L;l++)if(a/M!=l)add(a,c+l*M,e.g+310+max(0,l-3)*30);
  }
  for(int i=0;i<8;i++){
   int dir=dirs[i],b=a+dir;
   int cost=(i<4?10:14)+(prevv[a]>=0&&a/M==prevv[a]/M&&dir!=a-prevv[a]?24:0);
   add(a,b,e.g+cost);
  }
 }
 for(int a:visited)dista[a]=0;
 vector<int> path;
 if(end<0)return path;
 for(int a=end;a>=0;a=prevv[a])path.push_back(a);
 if(usevia){wire(end,n,true);seg(end,-1,n);vias++;for(int l=0;l<L;l++)goal[end%M+l*M]=n;}
 for(int a:path){wire(a,n,false);goal[a]=n;}
 for(int i=1;i<path.size();){
  int a=path[i-1],b=path[i++];
  if(a/M!=b/M){
   wire(a,n,true);seg(a,-1,n);vias++;continue;
  }
  int dir=b-a;
  while(i<path.size()&&path[i]-b==dir)b=path[i++];
  seg(a,b,n);
 }
 return path;
}
int main(){
 readpads();
 out<<fixed<<setprecision(6);
 vector<tuple<double,int,int,int>> edges;
 for(auto &it:pads){
  int n=it.first; auto &v=it.second;
  if(n==5||n==459){
   for(auto &p:v)if(p.drill)for(int l=0;l<L;l++)goal[p.c+l*M]=n;
   for(auto &p:v)if(!p.drill){
    if(search(p,p,true).empty()){bad++;logf1<<"miss "<<n<<" "<<p.r<<" "<<p.num<<endl;}
    else good++;
   }
   continue;
  }
  vector<int> used(v.size());used[0]=1;
  for(int k=1;k<v.size();k++){
   int a=-1,b=-1;double best=1e9;
   for(int i=0;i<v.size();i++)if(used[i])for(int j=0;j<v.size();j++)if(!used[j]){
    double d=hypot(v[i].x-v[j].x,v[i].y-v[j].y)+(v[i].l==v[j].l?0:2);
    if(d<best)best=d,a=i,b=j;
   }
   used[b]=1;
   if(n==43||n>=519&&n<=527||n==498)best*=.14;
   if(n==8||n==9||n==14||n==19||n==208||n==210||n==213||n==21)best*=.3;
   edges.push_back({best,n,a,b});
  }
 }
 sort(edges.begin(),edges.end());
 for(auto [d,n,i,j]:edges){
  auto p=pads[n][i],q=pads[n][j];
  if(search(p,q,false).empty() && search(q,p,false).empty()){bad++;logf1<<"miss "<<n<<" "<<p.name<<" "<<p.r<<" "<<p.num<<" "<<q.r<<" "<<q.num<<" "<<d<<endl;}
  else good++;
 }
 cout<<good<<" "<<bad<<" vias "<<vias<<" time "<<clock()<<endl;
}
