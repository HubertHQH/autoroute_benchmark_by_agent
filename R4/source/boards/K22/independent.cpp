#include <algorithm>
#include <fstream>
#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <ctime>
#include <array>
#include <iomanip>
#include <string>
using namespace std;
const int W=1450,H=1080,S=W*H,K=6,N=S*K;
int layers[]={0,11,2,4,6,9};
int xx(double x){return round((x-64.975)*10);}
int yy(double y){return round((y-108)*10);}
double X(int i){return i%W*.1+64.975;}
double Y(int i){return i%S/W*.1+108;}
int loc(double x,double y,int l){
 for(int z=0;z<K;z++)if(layers[z]==l)return xx(x)+yy(y)*W+z*S;
 return -1;
}
constexpr int B=8;
const double margin[B]={.05,.065,.074,.09,.11,.15,.15,.25};
short bl[B][N],vb[2][S];
void mark(short &a,int n){if(a&&a!=n)a=-1;else a=n;}
struct Shape{
 int n,l;double x,y,u,v,r,g;int pad;
 void put(){
 double a=pad==1?u:0,b=pad==1?v:0;
 if(pad)u=x,v=y;
 double R=r+g+.37,dx=u-x,dy=v-y,h=dx*dx+dy*dy;
 int zlo=l<0?0:loc(x,y,l)/S,zhi=l<0?K-1:zlo;
 int xmin=max(0,xx(min(x,u)-a-R)),xmax=min(W-1,xx(max(x,u)+a+R));
 int ymin=max(0,yy(min(y,v)-b-R)),ymax=min(H-1,yy(max(y,v)+b+R));
 double jitter=pad==1?.015:.00001;
 bool aligned=!pad&&abs(X(loc(x,y,l))-x)<1e-5&&abs(Y(loc(x,y,l))-y)<1e-5;
 if(!pad&&!aligned)jitter=.014;
 if(pad==2)jitter=.007;
 for(int j=ymin;j<=ymax;j++){
 int lo=xmin,hi=xmax;
 if(abs(dy)>.01&&abs(dx)>.01){
 double x0=x+(Y(j*W)-y)*dx/dy,ex=R*(1+abs(dx/dy));
 lo=max(lo,xx(x0-ex));hi=min(hi,xx(x0+ex));
 }
 for(int i=lo;i<=hi;i++){
 int q=j*W+i;double rx=X(q)-x,ry=Y(q)-y;
 if(h>1e-12){
 double t=clamp((rx*dx+ry*dy)/h,0.,1.);
 rx-=t*dx;ry-=t*dy;
 }else{rx=max(0.,abs(rx)-a);ry=max(0.,abs(ry)-b);}
 double d=sqrt(rx*rx+ry*ry)-r;
 if(d<max(g,.2)+.225-1e-7){
 int nv=(pad&&d<.24)?-1:n;
 if(d<g+.225-1e-7)mark(vb[0][q],nv);
 mark(vb[1][q],nv);
 }
 for(int k=B-1;k>=0;k--){
 double cut=margin[k]+(k>=6?max(g,.2):g);
 if(d>=cut+jitter-1.1e-5)break;
 for(int z=zlo;z<=zhi;z++)mark(bl[k][q+z*S],n);
 }
 }
 }
 }
};
int del[]={1,1+W,W,W-1,-1,-1-W,-W,1-W};
struct State{int g,p,t;};
State states[2][N];int tick;
struct Cell{int f,g,i;bool operator<(const Cell&b)const{return f>b.f||(f==b.f&&g<b.g);}};
struct Job{int id,n;double x,y;int l;double u,v;int o;double w,g;};
ofstream out("result"),lg("bi.log");
inline bool ok(short a,int n){return !a||a==n;}
int metric(int a,int b){
 int dx=abs(a%W-b%W),dy=abs(a%S/W-b%S/W);
 return 10*max(dx,dy)+4*min(dx,dy);
}
bool tap(int n,int i){
 if(n==1)return Y(i)<208.1;
 if(n==38)return (X(i)>184&&Y(i)<139.5&&Y(i)>131.5)||(X(i)>196.5&&Y(i)<200.8)||(X(i)>168.4&&Y(i)>191.4&&Y(i)<200.8)||(X(i)>116.4&&Y(i)>197.3&&Y(i)<200.8);
 return false;
}
int counts;
bool search(Job t,int k,int limit,int fac,int pv){
 auto [id,n,x,y,l,u,v,o,w,g]=t;
 int e[]={loc(x,y,l),o<0?-1:loc(u,v,o)};
 auto block=bl[k];auto vi=vb[g>.15];
 if(e[0]<0||!ok(block[e[0]],n)||(o>=0&&(e[1]<0||!ok(block[e[1]],n))))return false;
 ++tick;
 priority_queue<Cell> q[2];
 int best=1<<29,meet=-1,first=0,steps=0;
 auto push=[&](int s,int i,int c,int p){
 State&a=states[s][i];if(a.t==tick&&a.g<=c)return;
 a={c,p,tick};
 if(o<0){
 if(ok(vi[i%S],n)&&tap(n,i)&&c<best)best=c,meet=i;
 q[s].push({c,c,i});return;
 }
 State&other=states[1-s][i];
 if(other.t==tick){
 int cost=c+other.g;
 if(a.p>=0&&other.p>=0&&i-a.p!=other.p-i)cost+=23;
 if(cost<best){
 best=cost;meet=i;
 if(!first)first=steps+1;
 }
 }
 int tar=e[1-s];
 int h=metric(i,tar)*fac/10;
 if(i/S!=tar/S)h+=pv*2/3;
 q[s].push({c+h,c,i});
 };
 push(0,e[0],0,-1);if(o>=0)push(1,e[1],0,-1);
 for(;steps<limit;steps++){
 int s=o==-1?0:steps&1;
 if(q[s].empty()||(first&&steps>first+min(1500,first/5+48)))break;
 auto [f,c,i]=q[s].top();q[s].pop();
 if(o<0&&c>=best)break;
 auto &a=states[s][i];
 if(a.g!=c||c>=best)continue;
 int dir=a.p<0?0:i-a.p,z=i/S;
 for(int j=0;j<8;j++){
 int b=i+del[j];if(!ok(block[b],n))continue;
 int cost=c+10+(j&1)*4+(z<2?1:0);
 if(dir&&abs(dir)<S&&dir!=del[j]){
 cost+=20;
 if(dir!=del[(j+1)&7]&&dir!=del[(j+7)&7])cost+=27;
 }
 push(s,b,cost,i);
 }
 if(o>=0&&ok(vi[i%S],n)&&(!dir||abs(dir)<S)){
 for(int j=0;j<K;j++)if(z!=j)push(s,i%S+j*S,c+pv,i);
 }
 }
 counts+=steps;
 if(meet<0)return false;
 vector<int> path,vias;
 for(int i=meet;i!=-1;i=states[0][i].p)path.push_back(i);
 reverse(path.begin(),path.end());
 if(o>=0)for(int i=states[1][meet].p;i!=-1;i=states[1][i].p)path.push_back(i);
 else path.push_back(meet%S+((meet/S+1)%K)*S);
 for(int j=1;j<path.size();j++)if(path[j]/S!=path[j-1]/S){
 for(int a:vias)if(metric(a,path[j])<48)return false;
 vias.push_back(path[j]);
 }
 for(int j=1;j<path.size();){
 int a=path[j-1],b=path[j++],d=b-a;
 while(j<path.size()&&path[j]-b==d&&abs(d)<S)b=path[j++];
 int z=a/S==b/S?layers[a/S]:-1;
 double width=z<0?.45:k>=6?2*(margin[k]-.1):margin[k]*2;
 if(false)Shape{n,z,X(a),Y(a),X(b),Y(b),width/2,g,z==-1?2:0}.put();
 out<<id<<" "<<n<<" "<<z<<" "<<X(a)<<" "<<Y(a)<<" "<<X(b)<<" "<<Y(b)<<" "<<width<<"\n";
 }
 lg<<"ok "<<id<<" "<<n<<" "<<steps<<" "<<path.size()<<" "<<vias.size()<<" "<<k<<"\n";
 return true;
}
void init(){
 for(int q=0;q<S;q++){
 double x=X(q),y=Y(q);
 bool base=x<69.4||x>206.35||y<112.1||(x<82.65&&y<125)|| (x<114.4&&y>200.3);
 bool edge=y>201.02&&(x<114.42||x>147.63||(y>205.3&&x>124.52&&x<127.53));
 if(base||edge||y>209.2)for(int k=0;k<B;k++)for(int z=0;z<K;z++)bl[k][q+z*S]=-1;
 if(base||edge||x<74.3||y>=208.38)vb[0][q]=vb[1][q]=-1;
 }
 ifstream geo("geom");
 Shape a;while(geo>>a.n>>a.l>>a.x>>a.y>>a.u>>a.v>>a.r>>a.g>>a.pad)a.put();
}
int main(int argc,char**argv){
 init();
 ifstream jobs("jobs");Job t;int num=0,good=0;
 int lim=argc>1?atoi(argv[1]):100000;
 out<<setprecision(10);
 while(jobs>>t.id>>t.n>>t.x>>t.y>>t.l>>t.u>>t.v>>t.o>>t.w>>t.g){
 num++;counts=0;
 int k=0;while(k<5&&margin[k]*2<t.w-.0001)k++;
 if(t.g>.15)k=7;
 bool success=search(t,k,min(40000,lim),13,360);
 if(!success)success=search(t,t.g>.15?6:0,lim,16,270);
 if(success)good++;
 else lg<<"fail "<<t.id<<" "<<t.n<<" "<<counts<<"\n";
 if(num%20==0){lg<<num<<" "<<good<<" "<<clock()<<endl;out.flush();}
 }
 cout<<num<<" "<<good<<" "<<clock()<<endl;
}
