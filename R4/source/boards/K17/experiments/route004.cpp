#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <queue>
#include <string>
#include <tuple>
using namespace std;
const int W=1601,H=981,S=W*H;
struct Pad{int n,l,x,y;double w,h; string ref,id;};
vector<Pad>P;
short t[7*S],v[S];
int d[8]={1,1+W,W,W-1,-1,-1-W,-W,1-W};
void add(short &c,int n){if(!c)c=n;else if(c!=n)c=-1;}
double X(int i){return 107.5+i%W*.05;}
double Y(int i){return 81.2+(i%S/W)*.05;}
ofstream fo("paths");
void init(){
 ifstream f("pads");
 int n,l,s;double x,y,w,h,r,a,b;string ref,id;
 while(f>>n>>l>>x>>y>>w>>h>>r>>a>>b>>ref>>id>>s){
 int u=round((x-107.5)*20),j=round((y-81.2)*20);
 if(ref=="C121"||ref=="R68"){w=h=.8;r=.1;}
 if(ref.substr(0,2)=="JP"){if(w==1)h=1.5;else w=1.5;}
 if(ref=="Q4"&&s==6){w+=.6;h+=.6;}
 P.push_back({n,l,u,j,w,h,ref,id});
 for(int yy=max(0,int(j-h*10-10));yy<=min(H-1,int(j+h*10+10));yy++)
 for(int xx=max(0,int(u-w*10-10));xx<=min(W-1,int(u+w*10+10));xx++){
 int i=yy*W+xx;
 double g=hypot(max(0.,abs(X(i)-x)-w/2+r),max(0.,abs(Y(i)-y)-h/2+r))-r;
 if(g<(l==2?.36:.294))add(v[i],(g<.13&&!(n==1&&(ref=="U1"&&id=="25"||(ref=="U16"||ref=="U17")&&id=="7")))||l==2||!n?-1:n);
 if(g<.145)for(int k=0;k<7;k++)if(l==k||l==2)add(t[i+S*k],n?n:-1);
 }}
 ifstream fg("gfx");string layer;
 while(fg>>ref>>layer>>x>>y>>w>>h){
 for(int i=0;i<S;i++){
 double g=hypot(max(0.,abs(X(i)-x-w/2)-w/2),max(0.,abs(Y(i)-y-h/2)-h/2));
 if(g<.3)v[i]=-1;
 if(g<.15)t[i+(layer=="B.Cu")*S]=-1;
 }}
 for(int i=0;i<S;i++){
 double g=3-hypot(max(0.,abs(X(i)-147.5)-37),max(0.,abs(Y(i)-105.7)-21.5));
 if(g<.45)v[i]=-1;
 if(g<.28)for(int k=0;k<7;k++)t[i+k*S]=-1;
 }
}
void mark(int i,int n,bool via){
 int m=via?10:7;
 for(int y=-m;y<=m;y++)for(int x=-m;x<=m;x++){
 int q=i+y*W+x;int a=y*y+x*x;
 if(a<(via?96:47))add(v[q%S],via?-1:n);
 if(a<(via?47:15)){
 if(via)for(int k=0;k<7;k++)add(t[q%S+k*S],n);
 else add(t[q],n);
 }
 }}
int prevv[7*S];
int plane(int n,int q){
 double x=X(q),y=Y(q);
 if(n==1||n==2)return 1;
 if(n==7)return x>138.5&&x<164&&y>92&&y<119;
 if(n==176)return x>116&&x<138&&y>93&&y<114;
 return 0;
}
short anchor[S];
void power(){
 int cnt=0;
 for(auto p:P){
 int n=p.n;if(p.l==2||!(n==1||n==2||n==7||n==176))continue;
 int st=p.l*S+p.y*W+p.x;
 vector<int>q={st};prevv[st]=-1;
 for(int a=0;a<q.size()&&a<2000;a++){
 int i=q[a];
 if(anchor[i%S]==n || (!v[i%S]||v[i%S]==n)&&plane(n,i)){
 if(!anchor[i%S]){anchor[i%S]=n;fo<<n<<" "<<i%S<<" "<<i%S<<" -1\n";
 mark(i,n,true);}
 while(i!=st){
 int j=i,di=prevv[i]-i;
 do{mark(j,n,false);j+=di;}while(j!=st&&prevv[j]-j==di);
 mark(j,n,false);
 fo<<n<<" "<<i%S<<" "<<j%S<<" "<<p.l<<"\n";
 i=j;}
 cnt++;break;
 }
 for(int h:d){
 int j=i+h;if(prevv[j]||(t[j]&&t[j]!=n))continue;
 prevv[j]=i;q.push_back(j);}
 }
 for(int i:q)prevv[i]=0;
 }
 cout<<cnt<<endl;
}
int cost[7*S];
int pos(Pad p){return p.x+W*p.y;}
int distance2(int i,int j){int x=abs(i%W-j%W),y=abs(i%S/W-j%S/W);return max(x,y)*10+min(x,y)*4;}
int layers=6;
bool search1(Pad a,Pad b,int limit){
 int n=a.n,goal=pos(b);
 using E=tuple<int,int,int>;
 priority_queue<E,vector<E>,greater<E>>heap;
 vector<int> q;
 auto push=[&](int i,int g,int p){
 if(cost[i]&&cost[i]<=g)return;
 if(!cost[i])q.push_back(i);
 cost[i]=g;prevv[i]=p;
 int h=distance2(i,goal)+(b.l==2||b.l==i/S?0:160);
 heap.emplace(g+h*15/10,g,i);
 };
 for(int k=0;k<layers;k++)if(a.l==2||a.l==k)push(pos(a)+k*S,1,-1);
 bool ok=false;
 while(!heap.empty()&&q.size()<limit){
 auto [f,g,i]=heap.top();heap.pop();if(cost[i]!=g)continue; cost[i]=-1;
 if(i%S==goal&&(b.l==2||b.l==i/S)){
 vector<int>vias;
 for(int j=i;prevv[j]!=-1;j=prevv[j]){
 if(j/S!=prevv[j]/S){
 for(int z:vias)if(distance2(j,z)<100)goto done;
 vias.push_back(j);
 }}
 while(prevv[i]!=-1){
 int j=i,di=prevv[i]-i;
 if(abs(di)>=S){
 fo<<n<<" "<<i%S<<" "<<i%S<<" -1\n";mark(i,n,true);i+=di;continue;
 }
 do{mark(j,n,false);j+=di;}while(prevv[j]-j==di);
 mark(j,n,false);
 fo<<n<<" "<<i%S<<" "<<j%S<<" "<<i/S<<"\n";
 i=j;
 }
 ok=true;break;
 }
 for(int k=0;k<8;k++){
 int j=i+d[k];if(t[j]&&t[j]!=n)continue;
 int c=(k%2?14:10)+(prevv[i]!=-1&&i-prevv[i]!=d[k]?23:0);
 push(j,g+c,i);
 }
 if((!v[i%S]||v[i%S]==n)&&(prevv[i]==-1||prevv[i]/S==i/S))
 for(int k=0;k<layers;k++)if(k!=i/S)push(i%S+k*S,g+195,i);
 }
 done:for(int i:q)cost[i]=0;
 return ok;
}
int parent[3000];
int getp(int x){return parent[x]==x?x:parent[x]=getp(parent[x]);}
void signalroutes(){
 vector<tuple<int,int,int>> pairs;
 for(int a=0;a<P.size();a++){
 parent[a]=a;
 int n=P[a].n;
 if(!n||n==1||n==2||n==7||n==176||P[a].ref=="NT1")continue;
 for(int b=0;b<a;b++)if(P[b].n==n&&P[b].ref!="NT1"){
 int dist=distance2(pos(P[a]),pos(P[b]));
 if(P[a].l+P[b].l==1)dist+=200;
 pairs.emplace_back(dist,a,b);
 }}
 sort(pairs.begin(),pairs.end());
 int hit=0,fail=0;
 for(auto [di,a,b]:pairs){
 int u=getp(a),w=getp(b);if(u==w)continue;
 parent[u]=w;
 if(search1(P[a],P[b],65000)||search1(P[b],P[a],80000))hit++;
 else fail++;
 }
 cout<<hit<<" "<<fail<<endl;
}
int main(){init();power();signalroutes();}

