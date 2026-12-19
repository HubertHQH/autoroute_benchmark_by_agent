#include "base.h"
#include <numeric>
#include <set>
#include <array>
constexpr int V=S*L;
struct Space{
 int n=0,d=2000,d2=2000;
 void mark(int net,int distance){
 if(distance<d){
 if(n!=net)d2=d;
 d=distance;n=net;
 }else if(n!=net)d2=min(d2,distance);
 }
 int width(int net){return n==net?d2:d;}
};
Space lim[V];
int padRoom[S];
struct Item{int n,a,b,w;};
int widths[10000];
vector<Item> items;
vector<tuple<int,int,int>> off;
void mark(int p,int n,int w,int mode){
 for(auto [delta,d,t]:off){
 if(t>w+800)break;
 if(mode==0)lim[p+delta].mark(n,d-w);
 else for(int i=0;i<L;i++)lim[p%S+i*S+delta].mark(n,d-w);
 }}
void initSpace(){
 for(int i=0;i<S;i++){
 double t=hypot(max(0.,abs(X(i)*.05+114-162.8)-43),max(0.,abs(Y(i)*.05+79-108.2)-23));
 padRoom[i]=int((3.999-t)*2000);
 if(t>3.6)for(int l=0;l<L;l++)lim[i+l*S].mark(9999,padRoom[i]);
 }
 ifstream f("d2");int n,l,s; double x,y,w,h,d,r,ang;
 while(f>>n>>l>>x>>y>>w>>h>>s>>d>>r>>ang){
 x-=114;y-=79;
 double co=cos(ang*.01745329252),si=sin(ang*.01745329252);
 double ww=w*abs(co)+h*abs(si),hh=w*abs(si)+h*abs(co);
 n=abs(n);
 for(int i=max(0,int((x-ww/2-.6)*20));i<=min(W-1,int((x+ww/2+.6)*20));i++)
 for(int j=max(0,int((y-hh/2-.6)*20));j<=min(H-1,int((y+hh/2+.6)*20));j++){
 int q=i+j*W;
 double t=hypot(max(0.,abs((i*.05-x)*co-(j*.05-y)*si)-w/2+r),max(0.,abs((j*.05-y)*co+(i*.05-x)*si)-h/2+r))-r;
 int b=int(2000*t)-((n==9999)?329:210);
 if(d)for(int k=0;k<L;k++)lim[q+k*S].mark(n,b);
 else lim[q+l*S].mark(n,b);
 padRoom[q]=min(padRoom[q],int(2000*t)-32);
 }}
 for(int i=-13;i<=13;i++)for(int j=-13;j<=13;j++){
 int t=i*i+j*j;
 int d=int(100*sqrt(max(0.,t-.52)))-201;
 // Exact separation for parallel straight traces on the grid
 if(t==16)d=200;
 off.emplace_back(i+j*W,d,int(100*sqrt(double(t))));
 }
 sort(off.begin(),off.end(),[](auto x,auto y){return get<2>(x)<get<2>(y);});
}
ofstream out;
int choices[]={90,100,120,140,180,225,260,320,375,450};
int used[1001];
void sizeTrack(Item t){
 int n=t.n,a=t.a,b=t.b;
 int len=max(abs(X(a)-X(b)),abs(Y(a)-Y(b))),inc=(b-a)/len;
 int target=widths[n];
 // Select a constant width for signals. Minimize the resistance of power necks under a taper penalty
 int top=0;while(top<9&&choices[top+1]<=target)top++;
 vector<array<int,10>> parent(len);
 array<double,10> prev={},cur={};
 double delta=abs(inc)==1||abs(inc)==W?1:1.4142;
 for(int i=0;i<len;i++){
 int p=a+i*inc;
 int maxW=min(lim[p].width(n),lim[p+inc].width(n));
 for(int j=0;j<=top;j++){
 int w=choices[j];cur[j]=1e10;
 if(w>maxW&&j!=0)continue;
 for(int k=0;k<=top;k++){
 double cost=prev[k]+delta*100./w+(j==k?0:target<180?1e6:6.+.012*abs(choices[k]-w));
 if(cost<cur[j])cur[j]=cost,parent[i][j]=k;
 }
 }
 prev=cur;
 }
 int at=int(min_element(prev.begin(),prev.begin()+top+1)-prev.begin());
 int end=b;
 for(int i=len-1;i>=0;i--){
 int p=a+i*inc,w=choices[at];
 used[w]++;
 mark(p,n,w,0);mark(p+inc,n,w,0);
 if(!i||parent[i][at]!=at){
 out<<n<<" "<<p<<" "<<end<<" "<<w*.001<<"\n";
 end=p;
 }
 at=parent[i][at];
 }}
int main(int argc,char**argv){
 initSpace();int n,a,b;
 ifstream fw("widths");while(fw>>n>>a)widths[n]=a;
 ifstream in(argv[1]);
 while(in>>n>>a>>b){
 items.push_back({n,a,b,b<0?300:90});
 if(b<0){mark(a,n,320,1);continue;}
 int len=max(abs(X(a)-X(b)),abs(Y(a)-Y(b))),inc=(b-a)/len;
 for(int i=0;i<=len;i++)mark(a+inc*i,n,90,0);
 }
 out.open(argv[2]);
 stable_sort(items.begin(),items.end(),[](Item a,Item b){return widths[a.n]>widths[b.n];});
 for(auto t:items)if(t.b>=0)sizeTrack(t);
 int cap=atoi(argv[3]);
 for(auto t:items)if(t.b<0){
 int pa=t.a;
 int w=min(padRoom[pa],cap);
 for(int i=0;i<L;i++)w=min(w,lim[pa+i*S].width(t.n));
 int sel=w>=400?400:w>=350?350:w>=320?320:300;
 if(!cap)sel=300;
 mark(pa,t.n,sel,1);
 out<<t.n<<" "<<pa<<" -1 "<<sel*.001<<"\n";
 }
 for(int w:choices)cerr<<w<<"="<<used[w]<<" ";
 cerr<<endl;
}
