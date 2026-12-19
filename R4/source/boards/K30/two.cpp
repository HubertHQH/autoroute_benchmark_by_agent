#include <algorithm>
#include <cstdio>
#include <vector>
#include <cmath>
#include <queue>
#include <ctime>
using namespace std;
const int W=1230,H=1750,S=W*H,N=S*4;
const double g=.2;
int X(int p){return p%W-W/2;}
int Y(int p){return (p%S)/W-H/2;}
int id(int x,int y){return (y+H/2)*W+x+W/2;}
struct Pad{int n; double x,y,w,h;int s;double d;int l;int p;};
vector<Pad>A;vector<int> grp[1000];
int blk[N],vb[S],cost[N],pre[N],closed[N],seen[N],stamp;
void add(int &b,int n){if(!b)b=n;else if(b!=n)b=-1;}
void mark(int n,int p,bool via){
 if(via)vb[p%S]=-1;
 for(int i=-3;i<=3;i++)for(int j=-3;j<=3;j++){
 int q=p+i+j*W,d=i*i+j*j;
 if(d<(via?8:4)){
 if(via){for(int z=0;z<4;z++)add(blk[q%S+z*S],n);}
 else add(blk[q],n);
 }
 if(d<(via?13:8))add(vb[q%S],via?-1:n);
 }
}
void load(){
 FILE*f=fopen("p.txt","r");Pad a;
 while(fscanf(f,"%d%lf%lf%lf%lf%d%lf%d",&a.n,&a.x,&a.y,&a.w,&a.h,&a.s,&a.d,&a.l)==8){
 int x=round(a.x/g),y=round(a.y/g);a.p=id(x,y);
 grp[a.n].push_back(A.size());A.push_back(a);
 int n=a.n?a.n:-1;
 for(int i=-int(a.w/g/2+5);i<=int(a.w/g/2+5);i++)for(int j=-int(a.h/g/2+5);j<=int(a.h/g/2+5);j++){
 double dx=abs((x+i)*g-a.x),dy=abs((y+j)*g-a.y);
 double r=hypot(dx,dy);
 double d=a.s?hypot(max(0.,dx-a.w/2),max(0.,dy-a.h/2)):r-a.w/2;
 int p=id(x+i,y+j);if(p<0||p>=S)continue;
 if(d<.335 || (a.d&&r<a.d/2+.38))for(int l=0;l<4;l++)if(a.l>>l&1)add(blk[p+l*S],n);
 if(d<.55 || (a.d&&r<a.d/2+.4))add(vb[p],d<.34?-1:n);
 }
 }
}
FILE*o;
void seg(int n,int l,int p,int q){
 fprintf(o,"%d %d %.4f %.4f %.4f %.4f\n",n,l,X(p)*g,Y(p)*g,X(q)*g,Y(q)*g);
}
struct Item{int f,p,c;bool operator<(const Item&a)const{return f>a.f;}};
int dx[]={1,1,0,-1,-1,-1,0,1},dy[]={0,1,1,1,0,-1,-1,-1};
int vias=0,steps=0;
bool route(Pad a,Pad b,int lim,int layers=2){
 int n=a.n;bool power=n<=2;
 int tx=X(b.p),ty=Y(b.p);
 priority_queue<Item> Q;
 ++stamp;
 auto push=[&](int p,int c,int par){
 if(blk[p]&&blk[p]!=n)return;
 if(seen[p]==stamp&&cost[p]<=c)return;
 seen[p]=stamp;cost[p]=c;pre[p]=par;
 int x=abs(X(p)-tx),y=abs(Y(p)-ty);
 int h=power?0:((max(x,y)*22+min(x,y)*8)+((b.l>>(p/S)&1)?0:130));
 Q.push({c+h,p,c});
 };
 for(int i=0;i<layers;i++)if(a.l>>i&1)push(a.p+i*S,0,-1);
 while(!Q.empty()&&lim-->0){
 int p=Q.top().p;Q.pop();if(closed[p]==stamp)continue;closed[p]=stamp;steps++;
 int l=p/S,r=p%S,c=cost[p];
 bool ok=(!vb[r]||vb[r]==n)&&abs(X(p))<=603&&abs(Y(p))<=860;
 if(power?ok:(r==b.p&&(b.l>>l&1))){
 if(power){seg(n,-1,p,p);mark(n,p,true);vias++;}
 int end=p;
 while(true){
 mark(n,p,false);
 int q=pre[p];if(q<0)break;
 if(p/S!=q/S){
 seg(n,-1,p,p);mark(n,p,true);vias++;end=q;
 }else if(pre[q]<0||q-pre[q]!=p-q){seg(n,l,p==end?p:end,q);end=q;}
 p=q;l=p/S;
 }
 return true;
 }
 if(ok&&!power)for(int i=0;i<layers;i++)if(i!=l)push(r+S*i,c+155,p);
 for(int i=0;i<8;i++){
 int q=p+dx[i]+dy[i]*W;
 if(abs(X(q))>604||abs(Y(q))>861||closed[q]==stamp)continue;
 int d=(i%2?14:10)+(pre[p]>=0&&p-pre[p]!=q-p?17:0);
 if(!power)d+=(l%2?abs(dx[i]):abs(dy[i]))*2+(l>1?3:0);
 push(q,c+d,p);
 }
 }
 return false;
}
struct Link{double d;int a,b;bool operator<(Link e)const{return d<e.d;}};
int main(int argc,char**argv){
 load();o=fopen("two.txt","w");
 int ok=0,bad=0;
 for(auto a:A)if(a.n&&a.n<=2&&a.l==1){if(route(a,a,300,1))ok++;else bad++;}
 printf("planes %d %d\n",ok,bad);fflush(stdout);fflush(o);
 vector<Link>E;
 for(int n=3;n<1000;n++){
 auto v=grp[n];if(v.empty())continue;
 vector<int>tree={v.back()};v.pop_back();
 while(v.size()){
 Link e={1e9,0,0};
 for(int i:tree)for(int j:v){
 double d=hypot(A[i].x-A[j].x,A[i].y-A[j].y);
 if(d<e.d)e={d,i,j};
 }
 tree.push_back(e.b);v.erase(find(v.begin(),v.end(),e.b));E.push_back(e);
 }
 }
 sort(E.begin(),E.end());
 for(auto e:E){
 if(e.d>atof(argv[1]))break;
 if(route(A[e.a],A[e.b],atoi(argv[2]),atoi(argv[3])))ok++;else bad++;
 if((ok+bad)%200==0){printf("%.1f %d %d %d %d %d\n",e.d,ok,bad,vias,steps,int(clock()));fflush(stdout);fflush(o);}
 }
 printf("total %d %d %d %d %d\n",ok,bad,vias,steps,int(clock()));fclose(o);
}
