#include <algorithm>
#include <cmath>
#include <queue>
#include <vector>
#include <fstream>
#include <iostream>
#include <map>
#include <tuple>
using namespace std;
const int W=1960,H=1160,S=W*H,L=5;
short obs[S*L],via[S],goal[S*L];
int cost[S*L],pre[S*L];
int dirs[]={1,-1,W,-W,W-1,W+1,-W-1,-W+1};
void add(short &a,int n){if(!a)a=n;else if(a!=n)a=-1;}
int X(int p){return p%W;}
int Y(int p){return p%S/W;}
int dist(int a,int b){int x=abs(X(a)-X(b)),y=abs(Y(a)-Y(b));return 10*max(x,y)+4*min(x,y);}
int ok(int a,int n){return !a||a==n;}
map<int,vector<int>> pads;
vector<tuple<int,int,int,int>> jobs;
void init(){
 for(int i=0;i<S;i++){
 double t=hypot(max(0.,abs(X(i)*.05+114-162.8)-43),max(0.,abs(Y(i)*.05+79-108.2)-23));
 if(t>3.83)via[i]=-1;
 if(t>3.94)for(int l=0;l<L;l++)obs[i+l*S]=-1;
 }
 ifstream f("d2");int n,l,s; double x,y,w,h,d,r,ang;
 while(f>>n>>l>>x>>y>>w>>h>>s>>d>>r>>ang){
 x-=114;y-=79;
 double co=cos(ang*.01745329252),si=sin(ang*.01745329252);
 double ww=w*abs(co)+h*abs(si),hh=w*abs(si)+h*abs(co);
 int p=int(round(x*20))+W*int(round(y*20))+l*S;
 if(n>0&&n<9000&&!(d&&n<=2))pads[n].push_back(p);
 n=abs(n);
 for(int i=max(0,int((x-ww/2-.6)*20));i<=min(W-1,int((x+ww/2+.6)*20));i++)
 for(int j=max(0,int((y-hh/2-.6)*20));j<=min(H-1,int((y+hh/2+.6)*20));j++){
 int q=i+j*W;
 double t=hypot(max(0.,abs((i*.05-x)*co-(j*.05-y)*si)-w/2+r),max(0.,abs((j*.05-y)*co+(i*.05-x)*si)-h/2+r))-r;
 if(t<(n==9999?.21:.15)){
 if(d)for(int k=0;k<L;k++)add(obs[q+k*S],n);
 else add(obs[q+l*S],n);
 }
 if(t<(n==9999?.351:.262))add(via[q],(d||t<.171)?-1:n);
 }}
 for(auto &kv:pads){
 int n=kv.first;auto v=kv.second;
 if(n<=2){
 for(int i=0;i<v.size();i++){
 int a=v[i],b=-1,ds=208;
 for(int j=0;j<i;j++)if(v[j]/S==a/S&&dist(a,v[j])<ds)b=v[j],ds=dist(a,b);
 jobs.emplace_back(b==-1?330:ds,n,a,b);
 }continue;}
 for(int i=1;i<v.size();i++){
 int best=1e8,a,b;
 for(int j=0;j<i;j++)for(int k=i;k<v.size();k++){
 int z=dist(v[j],v[k])+(v[j]/S!=v[k]/S?260:0);
 if(z<best)best=z,a=j,b=k;}
 swap(v[i],v[b]);jobs.emplace_back(best,n,v[a],v[i]);
 }}
 sort(jobs.begin(),jobs.end());
}
