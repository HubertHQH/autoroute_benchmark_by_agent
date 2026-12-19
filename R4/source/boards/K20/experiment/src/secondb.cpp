#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cmath>
#include <string>
#include <tuple>
using namespace std;
const int W=1500,H=1150,S=W*H,L=6,N=S*L;
const double g=.08125;
int idx(double x,double y){return int(round((x-89.05)/g))+W*int(round((y-10.075)/g));}
double X(int i){return 89.05+(i%W)*g;}
double Y(int i){return 10.075+(i%S/W)*g;}
short block[N],via[S];int d[N],from[N];
void mark(short &a,int n){if(!a)a=n;else if(a!=n)a=-1;}
void obstacle(double x,double y,double w,double h,int circ,int mask,double cl,int n,double drill=0){
 double r=circ?w:0;w-=r;h-=r;
 double b=r+max(.8,cl+.25);
 for(int j=max(0,int((y-h-b-10.075)/g));j<=min(H-1,int((y+h+b-10.075)/g));j++)
 for(int i=max(0,int((x-w-b-89.05)/g));i<=min(W-1,int((x+w+b-89.05)/g));i++){
 int p=i+j*W;
 double a=hypot(max(abs(X(p)-x)-w,0.),max(abs(Y(p)-y)-h,0.))-r;
 if(a<cl+.059)for(int l=0;l<L;l++)if(mask==3||(!l&&mask==1)||(l==5&&mask==2))mark(block[p+l*S],n);
 if(a<max(cl+.201,.351))mark(via[p],a<.14&&!(circ&&r<.251&&a+r<.06)?-1:n);
 }
}
struct Pad{int n,m,p;double x,y,w,h;};vector<Pad>A;
vector<int>nets[600];
int mv[]={1,W+1,W,W-1,-1,-W-1,-W,1-W};
struct Node{int f,u,c;bool operator<(Node a)const{return f>a.f;}};
bool done[N];vector<int> search(Pad a,Pad b,int limit){
 int n=a.n;bool ground=n==2&&b.n==0;
 int tar=b.p;
 priority_queue<Node>q;vector<int>seen;
 auto add=[&](int u,int c,int v){
 if(d[u]&&d[u]<=c)return;
 if(!d[u])seen.push_back(u);
 from[u]=v;d[u]=c;
 int x=abs(tar%W-u%W),y=abs(tar/W-u%S/W);
 int t=ground?0:max(x,y)*18+min(x,y)*7+((b.m&(u/S==0?1:u/S==5?2:0))||b.m==3?0:335);
 q.push({t+c,u,c});};
 for(int l=0;l<L;l++)if(l!=1&&(a.m==3||(!l&&a.m==1)||(l==5&&a.m==2))){
 int u=a.p+l*S;if(!block[u]||block[u]==n)add(u,1,-1);}
 vector<int>path;
 while(!q.empty()&&limit-->0){
 auto [f,u,c]=q.top();q.pop();if(d[u]!=c)continue;
 int p=u%S,l=u/S;
 if(ground?l==1||done[u]:p==tar&&(b.m==3||(l==0&&b.m==1)||(l==5&&b.m==2))){
 for(;u>=0;u=from[u])path.push_back(u);break;}
 for(int k=0;k<8;k++){int v=u+mv[k];
 if(block[v]&&block[v]!=n)continue;
 add(v,c+10+4*(k%2)+(from[u]>=0&&u-from[u]!=mv[k]?24:0),u);}
 if(!via[p]||via[p]==n)for(int z=0;z<L;z++)if(z!=l&&(ground?z==1:z!=1))add(p+z*S,c+(ground?0:325),u);
 }
 for(int u:seen)d[u]=0;return path;
}
ofstream out("res2");
void save(vector<int> &v,int n){
 for(int i=0;i+1<v.size();){
 int u=v[i],j=i+1;while(j+1<v.size()&&v[j+1]-v[j]==v[i+1]-u)j++;
 out<<n<<" "<<X(u)<<" "<<Y(u)<<" "<<u/S<<" "<<X(v[j])<<" "<<Y(v[j])<<" "<<v[j]/S<<"\n";i=j;}
 for(int i=0;i<v.size();i++){
 int u=v[i],p=u%S;if(n==2)done[u]=true;bool hole=i&&abs(v[i-1]-u)>=S;
 for(int y=-7;y<=7;y++)for(int x=-7;x<=7;x++){
 int r=x*x+y*y,t=p+x+W*y;
 if(hole){
 if(r<25)for(int l=0;l<L;l++)mark(block[t+l*S],n);
 if(r<46)via[t]=-1;
 }else{
 if(r<=8)mark(block[u+x+W*y],n);
 if(r<25)mark(via[t],n);}
 }
 }
}
int main(){out.precision(10);
 ifstream in("pad");int n,m,c;double x,y,w,h,cl,dr;string ref,num;
 while(in>>n>>x>>y>>w>>h>>c>>m>>cl>>dr>>ref>>num){
 obstacle(x,y,w,h,c,m,m==3?max(.26,cl):cl,n?n:-1,dr);
 if(n){nets[n].push_back(A.size());A.push_back({n,m,idx(x,y),x,y,w,h});}}
 obstacle(114.6,50,1.3,2,0,2,.14,-1);
 obstacle(114.6,65.6,1.3,2,0,2,.14,-1);
 ifstream em("mask");while(em>>x>>y>>w>>h)obstacle((x+w)/2,(y+h)/2,abs(x-w)/2+.51,abs(y-h)/2+.51,0,2,.1,-1);ifstream e("edge");while(e>>x>>y>>w>>h)obstacle((x+w)/2,(y+h)/2,abs(x-w)/2,abs(y-h)/2,0,3,.505,-1);
 vector<tuple<double,int,int>>tasks;
 for(auto &v:nets)if(v.size()>1){
 if(A[v[0]].n==2){for(int i:v)if(A[i].m!=3)tasks.emplace_back(3,i,-1);continue;}
 vector<int>tree{v.back()};v.pop_back();
 while(v.size()){
 double best=1e5;int a,b;
 for(int i:tree)for(int j:v){
 double dist=hypot(A[i].x-A[j].x,A[i].y-A[j].y)+((A[i].m&A[j].m)?0:1);
 if(dist<best)best=dist,a=i,b=j;}
 tree.push_back(b);v.erase(find(v.begin(),v.end(),b));
 if(best>.09)tasks.emplace_back(best,a,b);
 }}
 sort(tasks.begin(),tasks.end());
 int ok=0,count=0;
 for(auto [len,i,j]:tasks){
 if(j>=0&&A[j].x>=135&&A[j].x<=151&&A[j].y>53&&A[j].y<69)swap(i,j);auto v=search(A[i],j<0?Pad{}:A[j],j<0?1500:58000);
 if(v.empty()&&j>=0)v=search(A[j],A[i],40000);if(v.size()){save(v,A[i].n);ok++;}
 if(++count%200==0)cerr<<count<<" "<<ok<<endl;
 }
 cerr<<count<<" "<<ok<<endl;
}
