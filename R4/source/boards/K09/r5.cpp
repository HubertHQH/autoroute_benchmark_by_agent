#include <iostream>
#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>
#include <queue>
#include <map>
#include <set>
using namespace std;
const int W=1210,H=760,S=W*H,L=3,N=S*L;
const double step=.1;
int off[]={1,1+W,W,W-1,-1,-1-W,-W,1-W};
int X(int a){return a%W;}
int Y(int a){return a%S/W;}
double x(int a){return X(a)*step+60;}
double y(int a){return Y(a)*step+100;}
int id(double xx,double yy,int l){return l*S+int(round((xx-60)/step))+W*int(round((yy-100)/step));}
struct pad{double x,y,w,h,d;int s,l,n;string ref;};
vector<pad> pads[300];
struct tr{int n,l; double w,a,b,c,d;};
vector<tr> T;
short occ[N],via[S];
void put(short& a,int n){if(!a||a==n)a=n;else a=-1;}
double tw=.16;
void mark(int n,int mask,double a,double b,double c,double d,double w,double h,double cl,bool rect,bool pad=false){
 double R=max(w,h)*.5+.65;
 int i0=max(0,(int)floor((min(a,c)-R-60)/step)),i1=min(W-1,(int)ceil((max(a,c)+R-60)/step));
 int j0=max(0,(int)floor((min(b,d)-R-100)/step)),j1=min(H-1,(int)ceil((max(b,d)+R-100)/step));
 double dx=c-a,dy=d-b,z=dx*dx+dy*dy;
 for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
  int u=j*W+i;
  double p=x(u)-a,q=y(u)-b;
  if(z){ double t=clamp((p*dx+q*dy)/z,0.,1.);p-=t*dx;q-=t*dy; }
  if(rect){p=max(0.,abs(p)-w*.5);q=max(0.,abs(q)-h*.5);}
  double dist=sqrt(p*p+q*q)-(rect?0:w*.5);
  if(dist<cl+tw*.5+.012)for(int l=0;l<L;l++)if(mask>>l&1)put(occ[u+l*S],n);
  if(dist<cl+.345)put(via[u],(pad||mask==7)?-1:n);
 }
}
void add(tr t){
 T.push_back(t);mark(t.n,t.l==4?7:1<<t.l,t.a,t.b,t.c,t.d,t.w,t.w,.153,false);
}
void init(){
 fill(occ,occ+N,0);fill(via,via+S,0);
 for(auto &A:pads)for(auto &p:A)mark(p.n,p.l==3?7:p.l,p.x,p.y,p.x,p.y,p.w,p.h,p.w==.8636?.178:.153,p.s!=0,true);
 for(auto t:T)mark(t.n,t.l==4?7:1<<t.l,t.a,t.b,t.c,t.d,t.w,t.w,.153,false);
}
int G[N],par[N],vis[N],target[N],stamp;
struct node{int f,g,u;bool operator<(const node& b)const{return f!=b.f?f>b.f:g<b.g;}};
bool ok(int u,int n){return !occ[u]||occ[u]==n;}
vector<int> solve(int n,const vector<int>&start,const vector<int>&end,int cap=500000){
 stamp++;
 priority_queue<node> q;
 int x0=W,x1=0,y0=H,y1=0,m=0;
 for(int u:end){
  target[u]=stamp;x0=min(x0,X(u));x1=max(x1,X(u));y0=min(y0,Y(u));y1=max(y1,Y(u));m|=1<<(u/S);
 }
 auto push=[&](int u,int p,int g){
  if(vis[u]==stamp&&G[u]<=g)return;
  int a=max({x0-X(u),X(u)-x1,0}),b=max({y0-Y(u),Y(u)-y1,0});
  int h=10*max(a,b)+4*min(a,b)+((m>>(u/S)&1)?0:330);
  par[u]=p;vis[u]=stamp;G[u]=g;q.push({g+h*15/10,g,u});
 };
 for(int u:start)if(ok(u,n))push(u,-1,0);
 while(!q.empty()&&cap--){
  auto [f,g,u]=q.top();q.pop();if(g>G[u])continue;
  if(target[u]==stamp){
   vector<int> seq;
   for(;u!=-1;u=par[u])seq.push_back(u);
   return seq;
  }
  int l=u/S;
  if(X(u)<18||X(u)>1182||Y(u)<8||Y(u)>742)continue;
  for(int j=0;j<8;j++){
   int v=u+off[j];
   if(!ok(v,n))continue;
   if(l==2 && X(v)>470 && X(v)<855 && Y(v)<410 && n>=41 && n<=45)continue;
   int cost=(j%2?14:10)+(l==2?3:0);
   if(par[u]>=0&&par[u]/S==l&&u-par[u]!=off[j])cost+=28;
   push(v,u,g+cost);
  }
  if((!via[u%S]||via[u%S]==n)&&X(u)>=20&&X(u)<=1180&&Y(u)>=10&&Y(u)<=740){
   for(int k=0;k<L;k++)if(k!=l)push(u%S+k*S,u,g+350);
  }
 }
 return {};
}
vector<int> points(pad p){
 vector<int> r;
 for(int l=0;l<L;l++)if(p.l==3||p.l>>l&1)r.push_back(id(p.x,p.y,l));
 return r;
}
void commit(int n,vector<int> &s,vector<int>&tree){
 for(int u:s)tree.push_back(u);
 for(int i=0;i+1<s.size();){
  int j=i+1;
  int a=s[i];
  if(s[j]/S!=a/S){
   add({n,4,.6858,x(a),y(a),x(a),y(a)});
   for(int k=0;k<L;k++)tree.push_back(a%S+k*S);
  }else{
   while(j+1<s.size()&&s[j+1]-s[j]==s[j]-s[j-1])j++;
   int b=s[j];add({n,a/S,tw,x(a),y(a),x(b),y(b)});
  }
  i=j;
 }
}
void route(int n){
 auto A=pads[n];
 if(n<27)A.erase(A.begin());
 if(n==48||n==49||n==50||n==51||n==52||n==53||n==28||n==30||n==31||n==32||n==35||n==37||n==38||n==39)A.erase(A.begin()+1);
 if(n>=41&&n<=45)swap(A.back(),A[2]); if(n==40||n==36)swap(A.front(),A[2]);
 if(n==36||n==40||n==29||n==33)swap(A.back(),A.front());
 if(n==29||n==33||n==36||n==40)for(auto &p:A)if(p.x<66||p.x>174){p.x=p.x<66?65.2:174.8;p.l=3;}
 vector<int> tree=points(A.back());A.pop_back();
 while(A.size()){
  int best=1e9,j=0;
  for(int i=0;i<A.size();i++)for(int a:points(A[i]))for(int u:tree){
   int t=10*max(abs(X(a)-X(u)),abs(Y(a)-Y(u)))+4*min(abs(X(a)-X(u)),abs(Y(a)-Y(u)))+350*(a/S!=u/S);
   if(t<best)best=t,j=i;
  }
  auto dest=points(A[j]);
  if(A[j].x<63||A[j].x>177){
    dest.clear();
    for(auto t:T)if(t.n==n&&t.l==4&&abs(t.a-A[j].x)<1&&abs(t.b-A[j].y)<1)
      for(int k=1;k<L;k++)dest.push_back(id(t.a,t.b,k));
  }
  auto s=solve(n,tree,dest);if(s.empty())s=solve(n,dest,tree,170000);
  if(s.empty())cerr<<"fail "<<n<<" "<<A[j].ref<<endl;
  else{commit(n,s,tree);tree.insert(tree.end(),dest.begin(),dest.end());}
  A.erase(A.begin()+j);
 }
}
int main(){
 int len;cin>>len;
 while(len--){pad p;cin>>p.n>>p.x>>p.y>>p.w>>p.h>>p.s>>p.l>>p.d>>p.ref;pads[p.n].push_back(p);}
 cin>>len;
 while(len--){tr t;cin>>t.n>>t.l>>t.w>>t.a>>t.b>>t.c>>t.d;T.push_back(t);}
 tw=.16;init();
 for(int n:{28,30,31,32,35,37,38,39}){
  auto &A=pads[n];auto s=solve(n,points(A[3]),points(A[5]));vector<int> t;commit(n,s,t);A.erase(A.begin()+3);
 }
 tw=.25;init();
 for(int n:{4,6,8,10,12,14,16,18,19,20,21,22,24,26}){
  if(n>=19&&n<=22){auto s=solve(n,points(pads[n][0]),points(pads[n][1]));vector<int> t;if(s.empty())cerr<<"fail "<<n<<endl;else commit(n,s,t);}
  else route(n);
 }
 tw=.16;init();
 for(auto p:pads[1])if(p.ref=="U9.3"||p.ref=="U6.2"){
  int a=points(p)[0];int b=p.ref=="U9.3"?id(133.6,111.0,0):id(119.4,129.0,0);
  if(via[b])cerr<<"blocked "<<p.ref<<endl;
  add({1,0,.2,x(a),y(a),x(b),y(b)});
  add({1,4,.6858,x(b),y(b),x(b),y(b)});
 }
 for(int n:{28,30,31,32,35,37,38,39,51,52,49,50,48,54,53,55,56,57,59,58,60,61,62,63,46,47,42,44,41,43,45,40,36,29,33,27,34})route(n);
 for(auto p:pads[1])if(p.ref!="U9.3"&&p.ref!="U6.2"&&!p.d&&p.w<2&&p.ref.find("U1.")!=0&&p.ref!="U2.0"&&p.ref!="U3.0"){
   int u=points(p)[0]; vector<int> ends;
   for(int i=-20;i<=20;i++)for(int j=-20;j<=20;j++){
    int a=u+i+W*j;if(X(a)<20||X(a)>1180)continue;
    if(!via[a%S]||via[a%S]==1)ends.push_back(a);
   }
   auto s=solve(1,{u},ends,1000);
   if(s.empty()){cerr<<"no via "<<p.ref<<endl;continue;}
   vector<int> tree;commit(1,s,tree);
   int a=s[0];add({1,4,.6858,x(a),y(a),x(a),y(a)});
 }
 for(auto t:T){
 if(t.l==4&& (t.n==29||t.n==33||t.n==36||t.n==40) &&(t.a==65.2||t.a==174.8)){
  bool used=false;
  for(auto q:T)if(q.n==t.n&&q.l>0&&q.l!=4&&(hypot(q.a-t.a,q.b-t.b)<.1||hypot(q.c-t.a,q.d-t.b)<.1))used=true;
  if(!used)continue;
 }
 printf("%d %d %.4f %.6f %.6f %.6f %.6f\n",t.n,t.l,t.w,t.a,t.b,t.c,t.d);}
}

