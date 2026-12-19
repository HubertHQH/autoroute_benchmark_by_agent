#define _CRT_SECURE_NO_WARNINGS
#include <algorithm>
#include <cmath>
#include <vector>
#include <queue>
#include <iostream>
#include <fstream>
#include <string>
#include <map>
using namespace std;
constexpr int W=1100,H=850,S=W*H;
int off[]={1,W+1,W,W-1,-1,-1-W,-W,1-W};
int X(int p){return p%W;}
int Y(int p){return p%S/W;}
double x(int p){return 55+.1*X(p);}
double y(int p){return 52+.1*Y(p);}
int pos(double x,double y){return round((x-55)*10)+W*int(round((y-52)*10));}
struct Pad{int i,n;double x,y,w,h;int s,l;double c;string ref;
int p(){return pos(x,y)+(l==2?S:0);}
};
Pad a[1000];vector<int> nets[200];
int obs[3][2*S],via[3][S],own[2*S];
double rad[]={.08,.10,.12},clr[]={.2,.23,.25};
int group(int n){return n==1||n==10||n==12?1:n==2||n==14?2:0;}
void mergeo(int &v,int n){if(!v)v=n;else if(v!=n)v=-1;}
void mark(int n,double u,double v,double h,double k,double r,int l,double c,int pad=0){
 int p=pos(u,v);
 for(int j=-int(11+r*10+k*10);j<=int(11+r*10+k*10);j++)for(int i=-int(11+r*10+h*10);i<=int(11+r*10+h*10);i++){
 int q=p+j*W+i;if(q<0||q>=S)continue;
 double dx=max(0.,abs(x(q)-u)-h),dy=max(0.,abs(y(q)-v)-k);
 double d=sqrt(dx*dx+dy*dy)-r;
 for(int g=0;g<3;g++){
 double need=max(c,clr[g]);
 if(d<need+rad[g]+.008){
 if(l&1)mergeo(obs[g][q],n);
 if(l&2)mergeo(obs[g][q+S],n);}
 if(d<need+.25+.005)mergeo(via[g][q],n);
 if(pad&&d<.32)via[g][q]=-1;
 }}
}
int gdist[2*S],prevp[2*S];
struct Node{int p,g,f;bool operator<(const Node&o)const{return f!=o.f?f>o.f:g<o.g;}};
int dist(int a,int b){int i=abs(X(a)-X(b)),j=abs(Y(a)-Y(b));return 10*max(i,j)+4*min(i,j);}
ofstream out("route.txt");
void print(int n,int p,int q,double w,bool v=false){
 out<<n<<" "<<(v?"v":p>=S?"B":"F")<<" "<<x(p)<<" "<<y(p)<<" "<<x(q)<<" "<<y(q)<<" "<<w<<"\n";
}
bool route(int ia,int ib){
 Pad A=a[ia],B=a[ib];int n=A.n,g=group(n);
 bool pw=ib<0+1;int t=B.p();
 priority_queue<Node> qu;vector<int> touched;
 auto push=[&](int p,int d,int pr){
 if(obs[g][p]&&obs[g][p]!=n)return;
 if(gdist[p]&&gdist[p]<=d)return;
 if(!gdist[p])touched.push_back(p);
 gdist[p]=d;prevp[p]=pr;
 qu.push({p,d,d+(pw?0:dist(p,t)*15/10)});};
 int st=A.p()%S;
 if(A.ref=="U6"&&A.w+A.h<1.5){
 int t=A.w>A.h?(A.x<82?-1:1):(A.y<114?-W:W);
 push(st+t*4,1,-1);push(st-t*4,1,-1);
 }
 for(int z=0;z<2;z++)if(A.l>>z&1){
 int h=int(A.w*5-.35),k=int(A.h*5-.35);
 for(int i=-h;i<=h;i++)for(int j=-k;j<=k;j++)
 if((!i||!j)&& (A.s!=0||(!i&&!j))) push(st+i+j*W+z*S,1+2*(abs(i)+abs(j)),-1);
 }
 int end=-1,best=10000000;
 while(!qu.empty()&&touched.size()<(pw?8000:280000)){
 auto b=qu.top();qu.pop();int p=b.p,d=b.g;
 if(d!=gdist[p])continue;
 if(d>=best&&pw)break;
 if(pw){
 if(own[p]==n){end=p;break;}
 if((!via[g][p%S]||via[g][p%S]==n)&&d+70<best){best=d+70;end=p;}
 }else if(B.ref=="U6"&&B.w+B.h<1.5&&abs(p-B.p())==(B.w>B.h?4:W*4)){end=p;break;}else if((B.l>>(p/S)&1)&&abs(x(p)-B.x)<B.w*.30&&abs(y(p)-B.y)<B.h*.30){end=p;break;}
 for(int j=0;j<8;j++){
 int q=p+off[j];
 push(q,d+10+4*(j%2)+(prevp[p]!=-1&&p-prevp[p]!=off[j]?26:0),p);}
 if(!pw&&(!via[g][p%S]||via[g][p%S]==n))push((p+S)%(2*S),d+450,p);
 }
 for(int p:touched)gdist[p]=0;
 if(end<0)return false;
 auto putvia=[&](int p){
 print(n,p,p,.5,true);mark(n,x(p),y(p),0,0,.25,3,clr[g],1);
 own[p%S]=own[p%S+S]=n;};
 if(pw&&own[end]!=n)putvia(end);
 int last=end;
 for(int p=end;p!=-1;p=prevp[p]){
 own[p]=n;mark(n,x(p),y(p),0,0,rad[g],1<<(p/S),clr[g]);
 int q=prevp[p];
 if(q==-1||p-q!=prevp[last]*-1+last){
 if(last!=p)print(n,last,p,rad[g]*2);
 last=p;}
 if(q!=-1&&abs(p-q)==S){putvia(p);last=q;}
 }
 return true;
}
int main(){
 ifstream in("in.txt");Pad b;
 for(int p=0;p<S;p++)if((x(p)>79.5&&x(p)<90&&y(p)<60.7)||x(p)<57.3||x(p)>160.2||y(p)<54.6||y(p)>133.7||hypot(max(0.,abs(x(p)-108.75)-49.25),max(0.,abs(y(p)-94)-37.5))>2.25)
 for(int j=0;j<3;j++)obs[j][p]=obs[j][p+S]=via[j][p]=-1;
 while(in>>b.i>>b.n>>b.x>>b.y>>b.w>>b.h>>b.s>>b.l>>b.c>>b.ref){
 int i=++b.i;a[i]=b;if(b.n)nets[b.n].push_back(i);
 if(b.ref=="U6")b.c=.18;double r=(b.s==0||b.s==2)?min(b.w,b.h)*.5:0.;
 mark(b.n?b.n:-1,b.x,b.y,b.w/2-r,b.h/2-r,r,b.l,b.c,1);
 if(b.l==3)own[b.p()]=own[b.p()+S]=b.n;
 }
 mark(-1,67.5,116.4,.25,.06,0,1,.2,1); int ok=0,fail=0;
 for(int n:{1,10})for(int i:nets[n])if(a[i].l!=3){
 if(route(i,0))ok++;else fail++;}
 cerr<<"power "<<ok<<" "<<fail<<endl;
 struct Pair{int d,i,j;bool operator<(const Pair&o)const{return d<o.d;}};
 vector<Pair> edges;
 for(int n=1;n<200;n++)if(n!=1&&n!=10){
 auto todo=nets[n];if(todo.empty())continue;
 vector<int> tree{todo.back()};todo.pop_back();
 while(!todo.empty()){
 Pair best{1000000};
 for(int i:todo)for(int j:tree){
 int d=dist(a[i].p(),a[j].p());
 if(d<best.d)best={d,i,j};}
 if(best.d>0&&!(a[best.i].ref==a[best.j].ref&&a[best.i].ref.substr(0,2)=="JP"&&best.d<100))edges.push_back(best);
 tree.push_back(best.i);todo.erase(find(todo.begin(),todo.end(),best.i));}}
 for(auto &e:edges){
 int n=a[e.i].n;
 if(n==83||n==84)e.d=e.d/100;
 else if(a[e.i].ref=="U6"||a[e.j].ref=="U6")e.d=e.d*2/3;
 }
 sort(edges.begin(),edges.end());
 for(auto e:edges){
 if(route(e.i,e.j))ok++;else {cerr<<"fail "<<a[e.i].n<<" "<<e.i<<" "<<e.j<<endl;fail++;}}
 cerr<<"total "<<ok<<" "<<fail<<endl;
}
