
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <vector>
#include <string>
#include <queue>
#include <ctime>
using namespace std;
constexpr double H=2.54/12, X=44.7228-50*H,Y=370.1184-1650*H;
constexpr int W=2016,R=1710,S=W*R;
int pos(double x,double y){return lround((x-X)/H)+W*lround((y-Y)/H);}
int xx(int i){return i%W;} int yy(int i){return i%S/W;}
double px(int i){return X+H*xx(i);} double py(int i){return Y+H*yy(i);}
struct Pad {int n,i,rect,smd,power; double x,y,w,h; string ref,num;};
vector<Pad> pads;
vector<int> nets[900];
struct Edge{int a,b,d;vector<int> path;};
vector<Edge> E;
struct Cell {int id,g;short block,via; int prev;int target;};
Cell c[S*2];
int run,n;
void mark(short &s,int k){s=s==0||s==k?k:-1;}
int root[5000];
int findr(int i){return root[i]==i?i:root[i]=findr(root[i]);}
int oct(int x,int y){return 10*max(x,y)+4*min(x,y);}
int dist(int a,int b){return oct(abs(xx(a)-xx(b)),abs(yy(a)-yy(b)));}
void init(){
 for(int i=0;i<S;i++){
 double x=px(i),y=py(i);
 if(x<40.6||x>455.7||y<29.8||y>374.4||(x<191.2&&y<46.3)) c[i].block=c[i+S].block=c[i].via=-1;
 if(x>71.8&&x<110.2&&y>358) c[i].block=c[i].via=-1;
 }
 ifstream in("pads");Pad p;
 while(in>>p.n>>p.x>>p.y>>p.w>>p.h>>p.rect>>p.smd>>p.power>>p.ref>>p.num){
 p.i=pos(p.x,p.y);
 int j=pads.size();root[j]=j;nets[p.n].push_back(j); pads.push_back(p);
 double r=p.rect?0:min(p.w,p.h)/2;
 for(int y=-26;y<=26;y++)for(int x=-26;x<=26;x++){
 int i=p.i+y*W+x;if(i<0||i>=S)continue;
 double d=hypot(max(0.,abs(px(i)-p.x)-p.w/2+r),max(0.,abs(py(i)-p.y)-p.h/2+r))-r;
 if(d<.50)c[i].via=-1;
 if(d<(p.rect?.337:.316))for(int k=0;k<=!p.smd;k++)mark(c[i+k*S].block,p.n?p.n:-1);
 }
 }
 vector<Edge> all;
 for(int k=1;k<900;k++)for(int i:nets[k])for(int j:nets[k])if(i<j)all.push_back({i,j,dist(pads[i].i,pads[j].i)});
 sort(all.begin(),all.end(),[](auto &a,auto &b){return a.d<b.d;});
 for(auto &a:all)if(findr(a.a)!=findr(a.b)){root[findr(a.a)]=findr(a.b);E.push_back(a);}
}
struct Item{int i,g,f;bool operator<(const Item&o)const{return f==o.f?g<o.g:f>o.f;}};
int D[]={1,-1,W,-W,W-1,W+1,-W+1,-W-1};
long long pops;
vector<int> tree[5000];
void reset(){
 for(int j=0;j<pads.size();j++){
 root[j]=j;auto &p=pads[j];
 tree[j]={p.i};if(!p.smd)tree[j].push_back(p.i+S);
 }
}
struct Queue{
 static const int M=200000;
 int head[M],minf,last,size;
 struct B{int i,g,next;} data[13500000];
 Queue(){fill_n(head,M,-1);minf=M;last=size=0;}
 void push(Item a){
 int f=a.f/3;minf=min(minf,f);data[last]={a.i,a.g,head[f]};head[f]=last++;size++;
 }
 int pop(){
 while(head[minf]<0)minf++;
 auto a=data[head[minf]];head[minf]=a.next;size--;return a.i;
 }
 void clear(){
 if(minf<M) fill(head+minf,head+min(M,minf+3000),-1);
 if(size)fill_n(head,M,-1);
 minf=M;last=size=0;
 }
}q;
int weight=17;
bool route(Edge &e,int limit){
 auto &a=pads[e.a], &b=pads[e.b];
 n=a.n;run++;
 int A=findr(e.a),B=findr(e.b);
 int tx=xx(b.i),ty=yy(b.i);
 q.clear();
 for(int i:tree[B])c[i].target=run;
 for(int i:tree[A]){
 c[i].prev=-1;c[i].g=0;c[i].id=run;
 q.push({i,0,dist(i,b.i)*weight/10});
 }
 while(q.size&&limit-->0){
 int u=q.pop();if(c[u].id==-run)continue;
 c[u].id=-run;int g=c[u].g;pops++;
 int l=u>=S,base=u-l*S;
 if(c[u].target==run){
 for(int i=u;i!=-1;i=c[i].prev)e.path.push_back(i);
 root[A]=B;
 tree[B].insert(tree[B].end(),tree[A].begin(),tree[A].end());
 tree[B].insert(tree[B].end(),e.path.begin(),e.path.end());
 tree[A].clear();
 return true;
 }
 int prev=u-c[u].prev;
 for(int j=0;j<9;j++){
 int v=u+(j==8?(l?-S:S):D[j]);
 Cell &t=c[v];
 if(t.id==-run)continue;if(t.block&&t.block!=n)continue;
 int cost;
 if(j==8){if(c[base].via)continue;cost=245;}
 else cost=(j<4?(l==j/2?10:25):19)+(prev==D[j]||c[u].prev==-1?0:20);
 int ng=g+cost;
 if(t.id==run&&ng>=t.g)continue;
 t.id=run;t.g=ng;t.prev=u;
 int h=oct(abs(xx(v)-tx),abs(yy(v)-ty));
 q.push({v,ng,ng+h*weight/10});
 }
 }
 return false;
}
void add(Edge &e){
 int prev=-1;
 for(int i:e.path){
 bool via=abs(prev-i)==S;prev=i;
 for(int y=-3;y<=3;y++)for(int x=-3;x<=3;x++){
 int j=i+W*y+x,d=x*x+y*y;
 if(d<4)mark(c[j].block,n);
 if(d<8)c[j%S].via=-1;
 if(via){
 if(d<8)for(int k=0;k<2;k++)mark(c[j%S+k*S].block,n);
 if(d<13)c[j%S].via=-1;
 }
 }
 }
}
void output(const char*file){
 FILE *o=fopen(file,"w");int count=0,vias=0;
 for(auto &e:E)if(!e.path.empty()){
 auto &p=e.path;n=pads[e.a].n;count++;
 for(int k=0;k+1<p.size();){
 int i=p[k],j=p[++k];
 if(abs(i-j)==S){
 fprintf(o," (via (at %.6f %.6f) (size 0.55) (drill 0.3) (layers \"F.Cu\" \"B.Cu\") (net %d))\n",px(i),py(i),n);vias++;
 }else{
 int d=j-i;while(k+1<p.size()&&p[k+1]-j==d)j=p[++k];
 fprintf(o," (segment (start %.6f %.6f) (end %.6f %.6f) (width 0.2) (layer \"%c.Cu\") (net %d))\n",px(i),py(i),px(j),py(j),i<S?'F':'B',n);
 }
 }
 }
 fclose(o);fprintf(stderr,"%.2fs %d routed %d vias %lld pops\n",clock()*.001,count,vias,pops);
}
int main(){
 init();reset();
 int k=0;
 for(auto &e:E){
 if(route(e,min(160000,5500+e.d*30)))add(e);
 if(++k%500==0)output("progress");
 }
 output("second");
 weight=21;
 for(auto &e:E)if(e.path.empty()){
 swap(e.a,e.b);
 if(route(e,240000))add(e);
 if(++k%100==0)output("progress");
 }
 output("third");
 weight=25;
 for(auto &e:E)if(e.path.empty()){
 if(route(e,7800000))add(e);
 else fprintf(stderr,"failed %d %d %d %d\n",pads[e.a].n,e.a,e.b,e.d);
 }
 output("longer");return 0;
}
