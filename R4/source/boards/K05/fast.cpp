#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <queue>
#include <cmath>
#include <iomanip>
using namespace std;
constexpr int W=1200,H=480,N=W*H,L=4,M=N*L;
constexpr double S=.05;
double X(int i){return 118.98+(i%W)*S;}
double Y(int i){return 93+(i%N/W)*S;}
int ind(double x,double y){return lround((x-118.98)/S)+W*lround((y-93)/S);}
struct Pad{int n;double x,y,w,h,r;int l,usb;int id(){return ind(x,y);}};
Pad p[500];int P;
short block[M],vb[N],usbB[M],usbV[N];
int d[M],prevv[M],par[510];bool done[M];
int root(int i){return par[i]==i?i:par[i]=root(par[i]);}
void put(short& a,int n){if(!a)a=n;else if(a!=n)a=-1;}
int mask(int l){return l==3?15:l;}
bool usb(int n){return n==34||n==37;}
double width(int n){return usb(n)?.125:.1;}
void paint(double x,double y,double w,double h,double r,int ls,int n,double noVia=0){
 int i0=ind(x,y),dx=int((w/2+.6)/S),dy=int((h/2+.6)/S);
 for(int yy=max(0,i0/W-dy);yy<=min(H-1,i0/W+dy);yy++)
 for(int xx=max(0,i0%W-dx);xx<=min(W-1,i0%W+dx);xx++){
 int i=yy*W+xx;
 double a=max(0.,abs(X(i)-x)-w/2+r),b=max(0.,abs(Y(i)-y)-h/2+r),ds=sqrt(a*a+b*b)-r;
 if(ds<noVia&&noVia>0)vb[i]=usbV[i]=-1;
 if(ds<.381)put(usbV[i],n);
 if(ds<(usb(n)?.381:.327))put(vb[i],n);
 if(ds>.271)continue;
 for(int z=0;z<L;z++)if((ls>>z)&1){
 int j=i+N*z;
 if(ds<.27)put(usbB[j],n);
 if(ds<(usb(n)?.258:.204))put(block[j],n);
 }
 }
}
ofstream out("out");
void wire(int i,int j,int n){
 int l=i/N==j/N?i/N:-1; double w=l<0?.35:width(n);
 out<<setprecision(9)<<n<<" "<<X(i)<<" "<<Y(i)<<" "<<X(j)<<" "<<Y(j)<<" "<<l<<" "<<w<<"\n";
}
struct State{int f,g,i;bool operator<(const State&s)const{return f==s.f?g<s.g:f>s.f;}};
int del[]={1,W+1,W,W-1,-1,-W-1,-W,-W+1};
vector<int> changed;
bool search(int u,int v,int limit){
 auto a=p[u],b=p[v];int n=a.n,T=b.id(),tl=mask(b.l);
 bool plane=v==499;
 auto B=usb(n)?usbB:block;auto V=usb(n)?usbV:vb;
 priority_queue<State> q;
 for(int i:changed)d[i]=0,done[i]=false;
 changed.clear();
 auto add=[&](int i,int g,int pr){
 if(done[i]||(d[i]&&d[i]<=g))return;
 if(!d[i])changed.push_back(i);
 d[i]=g;prevv[i]=pr;
 int x=abs(i%W-T%W),y=abs(i%N/W-T/W);
 int h=plane?0:((max(x,y)*10+min(x,y)*4)*13/10+(((tl>>(i/N))&1)?0:200));
 q.push({h+g,g,i});
 };
 for(int z=0;z<L;z++)if(mask(a.l)&(1<<z)){
 int i=a.id()+N*z;
 if(!B[i]||B[i]==n)add(i,1,-1);
 }
 int end=-1;
 while(q.size()&&--limit){
 auto [f,g,i]=q.top();q.pop();if(done[i])continue;done[i]=true;
 int k=i%N,z=i/N;
 if(!plane&&k==T&&(tl&(1<<z))){end=i;break;}
 if(!V[k]||V[k]==n){
 if(plane){end=i;break;}
 for(int l=0;l<L;l++)if(l!=z)add(k+l*N,g+213+(l==1?20:0),i);
 }
 for(int j=0;j<8;j++){
 int h=i+del[j];if(done[h]||(B[h]&&B[h]!=n))continue;
 add(h,g+10+(j%2)*4+(prevv[i]>=0&&i-prevv[i]!=del[j]?27:0),i);
 }
 }
 if(end<0)return false;
 vector<int> path;
 for(int i=end;i>=0;i=prevv[i])path.push_back(i);
 if(plane)path.insert(path.begin(),end+N);
 int st=0;
 for(int j=1;j<path.size();j++){
 int i=path[j];
 if(i/N!=path[j-1]/N)paint(X(i),Y(i),.35,.35,.175,31,n,.28);
 if(j==path.size()-1||path[j+1]-i!=i-path[j-1]){
 wire(path[st],i,n);st=j;
 }
 }
 for(int i:path)if(i<M)paint(X(i),Y(i),width(n),width(n),width(n)/2,1<<(i/N),n);
 return true;
}
struct Edge{double cost;int i,j;bool operator<(const Edge &e)const{return cost<e.cost;}};
bool isplane(int n){return n==1||n==28||n==5;}
int main(int argc,char**argv){
 ifstream in("data");vector<Edge> edges;
 for(int i=0;i<510;i++)par[i]=i;
 for(int i=0;i<N;i++){
 double x=X(i),y=Y(i);
 if(x<119.5||x>171.8||y<93.95||y>116.0||(x>171.2&&y>99.25&&y<110.7)){
 vb[i]=usbV[i]=-1;
 for(int l=0;l<L;l++)block[i+l*N]=usbB[i+l*N]=-1;
 }
 if(x>127.77&&x<129.45&&y>103.5&&y<106.45)vb[i]=usbV[i]=-1;
 }
 while(1){
 int i=P;auto &a=p[i];
 if(!(in>>a.n>>a.x>>a.y>>a.w>>a.h>>a.r>>a.l>>a.usb))break;
 P++;if(!a.l)continue;
 paint(a.x,a.y,a.w,a.h,a.r,mask(a.l),a.n,a.l==3?.23:(a.w>=2&&a.h>=2&&a.n==1?0:.19));
 if(a.n<1)continue;
 if(isplane(a.n)){
 if(a.l==3)par[i]=499;
 else edges.push_back({1.7,i,499});
 }
 for(int j=0;j<i;j++){
 auto b=p[j];if(a.n!=b.n||!b.l)continue;
 double x=abs(a.x-b.x),y=abs(a.y-b.y),len=hypot(x,y);
 if((a.l&b.l)&&x<(a.w+b.w)/2-.01&&y<(a.h+b.h)/2-.01){par[root(i)]=root(j);continue;}
 if(isplane(a.n)&&len>2.8)continue;
 edges.push_back({len+((a.l&b.l)?0:2),i,j});
 }
 }
 
 for(auto &e:edges){
 if(e.i==374)e.cost=3.7; if(usb(p[e.i].n))e.cost*=0.62;
 if(e.cost>6&&e.i>=342&&e.i<=346){e.cost*=.115;swap(e.i,e.j);}
 if(e.cost>6&&e.i>=209&&e.i<=220)e.cost*=.24;
 if(e.j!=499&&e.cost>10&&e.j<60)e.cost*=.24; if(e.j!=499&&e.cost>4&&p[e.i].l==3)swap(e.i,e.j);
 }
 sort(edges.begin(),edges.end());int ok=0;
 for(auto [cost,i,j]:edges){
 if(root(i)==root(j))continue;
 if(search(i,j,j==499?4500:130000)||(j!=499&&cost<45&&search(j,i,135000))){
 par[root(i)]=root(j);ok++;
 }else cerr<<"fail "<<i<<" "<<j<<" "<<cost<<"\n";
 }
 cerr<<"ok "<<ok<<"\n";
}




