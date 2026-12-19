
#include <algorithm>
#include <random>
#include <numeric>
#include <cassert>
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
struct Cell {int id,g;short block,via; int prev;int target; short tracks,vias,hist,vhist;};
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
 if(d<(p.rect?.337:.316))for(int k=0;k<2-p.smd;k++)mark(c[i+k*S].block,p.n?p.n:-1);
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
 int f=min(M-1,a.f/3);assert(last<13500000);minf=min(minf,f);data[last]={a.i,a.g,head[f]};head[f]=last++;size++;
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

int weight=17, viaCost=245, wrongWay=25, diagonal=19, bendCost=20;
int mode=0,pen=120;
vector<int> bynet[900];
vector<int> active;
mt19937 rng(1317);
void setup(){
 for(int j=0;j<E.size();j++) bynet[pads[E[j].a].n].push_back(j);
 for(int k=1;k<900;k++)if(bynet[k].size())active.push_back(k);
}
void occupy(Edge &e,int delta){
 int prev=-1;
 for(int i:e.path){
 bool via=abs(prev-i)==S;prev=i;
 for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++)c[i+x+y*W].tracks+=delta;
 for(int y=-2;y<=2;y++)for(int x=-2;x<=2;x++)if(x*x+y*y<8)c[i%S+x+y*W].vias+=delta;
 if(via){
 for(int y=-3;y<=3;y++)for(int x=-3;x<=3;x++){
 int j=i%S+W*y+x,d=x*x+y*y;
 if(d<8)for(int k=0;k<2;k++)c[j+k*S].tracks+=delta;
 if(d<13)c[j].vias+=delta;
 }
 }
 }
}
int clashes(Edge &e,int bump=0){
 if(e.path.empty())return 1;
 int prev=-1,r=0;
 for(int i:e.path){
 if(c[i].tracks){
 r++;
 if(bump)for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++){
 Cell &a=c[i+y*W+x]; a.hist=min(2000,a.hist+(x||y?bump/3:bump));}
 }
 if(abs(prev-i)==S&&c[i%S].vias){
 r+=3;
 if(bump)for(int y=-2;y<=2;y++)for(int x=-2;x<=2;x++){
 Cell &a=c[i%S+y*W+x];a.vhist=min(6000,a.vhist+bump);}
 }
 prev=i;
 }
 return r;
}
void occNet(int k,int f){for(int j:bynet[k])occupy(E[j],f);}
int checkNet(int k,int bump=0){int r=0;for(int j:bynet[k])r+=clashes(E[j],bump);return r;}
void resetNet(int k){
 for(int j:nets[k]){
 root[j]=j;auto &p=pads[j];tree[j]={p.i};if(!p.smd)tree[j].push_back(p.i+S);
 }
}

bool route(Edge &e,int limit){
 auto &a=pads[e.a], &b=pads[e.b];
 n=a.n;run++;
 int A=findr(e.a),B=findr(e.b);
 int tx=xx(tree[B][0]),ty=yy(tree[B][0]),xmin=tx,xmax=tx,ymin=ty,ymax=ty;
 for(int i:tree[B]){xmin=min(xmin,xx(i));ymin=min(ymin,yy(i));xmax=max(xmax,xx(i));ymax=max(ymax,yy(i));}
 auto estimate=[=](int v){int x=xx(v),y=yy(v);return oct(max(0,max(x-xmax,xmin-x)),max(0,max(y-ymax,ymin-y)));};
 q.clear();
 for(int i:tree[B])c[i].target=run;
 for(int i:tree[A]){
 c[i].prev=-1;c[i].g=0;c[i].id=run;
 q.push({i,0,estimate(i)*weight/10});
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
 if(j==8){auto &w=c[base];if(w.via)continue;cost=viaCost;
 if(mode){
 if(w.vias){if(mode==1)continue;cost+=pen*4;}
 if(mode==2)cost+=w.vhist;
 }}
 else cost=(j<4?(l==j/2?10:wrongWay):diagonal)+(prev==D[j]||c[u].prev==-1?0:bendCost);
 if(mode){
 if(t.tracks){if(mode==1)continue;cost+=pen;}
 if(mode==2)cost+=t.hist;
 }
 int ng=g+cost;
 if(t.id==run&&ng>=t.g)continue;
 t.id=run;t.g=ng;t.prev=u;
 int h=estimate(v);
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

void save(const string &file){
 ofstream f(file);
 for(auto &e:E){f<<e.a<<" "<<e.b<<" "<<e.path.size(); for(int i:e.path)f<<" "<<i;f<<"\n";}
}
void load(const string &file){
 ifstream f(file);int len;
 E.clear(); int a,b; while(f>>a>>b>>len){E.push_back({a,b,0});auto &e=E.back();e.path.resize(len);for(int &v:e.path)f>>v;}
}
bool locked(int k){return false;}
void prepare(){
 for(int k:active)if(locked(k)){
 n=k;for(int j:bynet[k])add(E[j]);
 }else occNet(k,1);
}
void output(const char*file){
 FILE *o=fopen(file,"w");int count=0,vias=0;
 vector<short> branch(2*S);
 for(auto &e:E)for(int i:e.path)branch[i]++;
 for(auto &e:E)if(!e.path.empty()){
 auto &p=e.path;n=pads[e.a].n;count++;
 for(int k=0;k+1<p.size();){
 int i=p[k],j=p[++k];
 if(abs(i-j)==S){
 fprintf(o," (via (at %.6f %.6f) (size 0.55) (drill 0.3) (layers \"F.Cu\" \"B.Cu\") (net %d))\n",px(i),py(i),n);vias++;
 }else{
 int d=j-i;while(k+1<p.size()&&p[k+1]-j==d&&branch[j]<2)j=p[++k];
 fprintf(o," (segment (start %.6f %.6f) (end %.6f %.6f) (width 0.2) (layer \"%c.Cu\") (net %d))\n",px(i),py(i),px(j),py(j),i<S?'F':'B',n);
 }
 }
 }
 fclose(o);fprintf(stderr,"%.2fs %d routed %d vias %lld pops\n",clock()*.001,count,vias,pops);
}
void seed(){
 reset();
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
 save("start.dat");
}

using Paths=vector<vector<int>>;
Paths extract(int k){
 Paths back;
 for(int j:bynet[k]){back.emplace_back();swap(back.back(),E[j].path);}
 return back;
}
void restore(int k,Paths &back){
 int p=0;for(int j:bynet[k])swap(E[j].path,back[p++]);
}
bool rewire(int k,int lim,int flip){
 resetNet(k);
 vector<int> order=bynet[k];if(flip&2)shuffle(order.begin(),order.end(),rng);
 for(int j:order){
 auto &e=E[j];if(flip&1)swap(e.a,e.b);
 if(flip&4&&tree[findr(e.b)].size()>tree[findr(e.a)].size())swap(e.a,e.b);
 if(!route(e,lim))return false;
 }
 return true;
}
void negotiate(int loops,string stem){
 int best=999;
 for(int it=0;it<loops;it++){
 vector<int> bad;
 int count=0;
 for(int k:active)if(!locked(k)){
 occNet(k,-1);
 int a=checkNet(k,55+min(it*3,110));
 if(a){count+=a;bad.push_back(k);}
 occNet(k,1);
 }
 fprintf(stderr,"%.2fs %d bad %d clashes %d  ",clock()*.001,it,int(bad.size()),count);
 for(int k:bad)fprintf(stderr," %d",k);fprintf(stderr,"\n");fflush(stderr);
 if(bad.size()<best){best=bad.size();save(stem+".dat");}
 if(!bad.size()){output(stem.c_str());break;}
 shuffle(bad.begin(),bad.end(),rng);
 pen=140+min(18*it,450);weight=16;viaCost=300;
 int fb=0;
 for(int k:bad){
 occNet(k,-1);
 if(checkNet(k)){
 auto back=extract(k);mode=1;int flip=rng()%2+4;
 if(!rewire(k,180000,flip)){
 extract(k);mode=2;fb++;
 if(!rewire(k,1700000,flip))restore(k,back);
 }
 }
 occNet(k,1);
 }
 fprintf(stderr,"  %d soft\n",fb);
 }
}

struct Score{
 int vias=0,len=0,bends=0;
 int value()const{return vias*525+len+bends*22;}
 void path(const vector<int>&p){
 int old=0;
 for(int t=1;t<p.size();t++){
 int d=p[t]-p[t-1];
 if(abs(d)==S)vias++;
 else{len+=abs(d)==1||abs(d)==W?10:14;if(old&&old!=d&&abs(old)!=S)bends++;}
 old=d;
 }
 }
};
Score metric(int k=0){
 Score v;
 if(k){for(int j:bynet[k])v.path(E[j].path);}
 else for(auto &e:E)v.path(e.path);return v;
}
bool legalvias(int k){
 vector<int> vv;
 for(int j:bynet[k]){
 auto &p=E[j].path;
 for(int i=1;i<p.size();i++)if(abs(p[i]-p[i-1])==S){
 for(int u:vv){int x=xx(p[i])-xx(u),y=yy(p[i])-yy(u);if(x*x+y*y<9)return false;}
 vv.push_back(p[i]);
 }
 }
 return true;
}
bool better(Score a,Score b){
 if(a.vias>b.vias||a.len>b.len*1.10+80)return false;
 return a.value()<b.value();
}
void report(int iter,int changed){
 auto v=metric();
 fprintf(stderr,"%.2fs iter %d changed %d vias %d len %.1f bends %d pops %lld\n",clock()*.001,iter,changed,v.vias,v.len*H/10,v.bends,pops);
 fflush(stderr);
}
void improve(int loops,string stem){
 mode=1;
 for(int it=0;it<loops;it++){
 int changed=0;
 shuffle(active.begin(),active.end(),rng);
 weight=it%3==0?12:it%3==1?11:10;viaCost=it%3==0?480:it%3==1?620:420;
 wrongWay=it%2?10:13;diagonal=it%2?14:15;bendCost=it%3==0?24:it%3==1?20:32;
 for(int k:active){
 auto a=metric(k);
 if(it>0&&!a.vias&&a.bends<2)continue;
 occNet(k,-1);auto back=extract(k);
 int flip=(rng()%2)+4+(it>0&&it%3==1&&nets[k].size()<14?2:0);
 if(rewire(k,120000+180000*(it%3),flip)&&better(metric(k),a)&&legalvias(k))changed++;
 else restore(k,back);
 occNet(k,1);
 }
 report(it,changed);
 save(stem+to_string(it)+".dat");
 output((stem+to_string(it)).c_str());
 }
}

#include <intrin.h>
int off[]={1,-1,W,-W,W+1,-W-1,W-1,1-W,S,-S};
int dir(int d){
 for(int i=0;i<10;i++)if(off[i]==d)return i;
 abort();
}
struct Node {unsigned short m;bool pad; int visit;};
Node nodes[2*S];
vector<int> used;
int epoch;
void link(int i,int j,int plus){
 int b=dir(j-i);
 if(plus){
 if(!nodes[i].m)used.push_back(i);
 if(!nodes[j].m)used.push_back(j);
 nodes[i].m|=1<<b;nodes[j].m|=1<<(b^1);
 }else{
 nodes[i].m&=~(1<<b);nodes[j].m&=~(1<<(b^1));
 }
}
void change(const vector<int>&p,int plus){
 for(int t=1;t<p.size();t++)link(p[t-1],p[t],plus);
}
bool branch(int i){return nodes[i].pad||__popcnt(nodes[i].m)!=2;}
Paths paths(){
 Paths result;
 epoch++;
 for(int u:used)if(nodes[u].m&&nodes[u].visit!=epoch&&branch(u)){
 nodes[u].visit=epoch;
 for(unsigned b=nodes[u].m;b;b&=b-1){
 int i=u+off[_tzcnt_u32(b)];
 if(nodes[u].pad&&abs(i-u)==S)continue;
 vector<int> part{u,i};
 int prev=u;
 while(!branch(i)){
 int next=i+off[_tzcnt_u32(nodes[i].m&~(1<<dir(prev-i)))];
 part.push_back(next);prev=i;i=next;
 }
 if(u<i)result.push_back(move(part));
 }
 }
 return result;
}
void collect(int first,vector<int>&part){
 part.clear();part.push_back(first);nodes[first].visit=epoch;
 for(int j=0;j<part.size();j++){
 int u=part[j];
 for(unsigned b=nodes[u].m;b;b&=b-1){
 int i=u+off[_tzcnt_u32(b)];
 if(nodes[i].visit!=epoch){nodes[i].visit=epoch;part.push_back(i);}
 }
 }
}
void cleargraph(){for(int i:used)nodes[i]={};used.clear();}
void setgraph(int k){
 cleargraph();
 for(int j:nets[k]){
 int i=pads[j].i;
 if(!pads[j].smd)link(i,i+S,1);
 else used.push_back(i);
 nodes[i].pad=true;if(!pads[j].smd)nodes[i+S].pad=true;
 }
 for(int j:bynet[k])change(E[j].path,1);
}
bool graphok(int k){
 ++epoch;
 int p=pads[nets[k][0]].i;
 vector<int> all;
 collect(p,all);
 int sum=0;
 for(int i:all)sum+=__popcnt(nodes[i].m);
 for(int j:nets[k])if(nodes[pads[j].i].visit!=epoch)return false;
 if(sum!=2*int(all.size()-1))return false;
 for(int i:used)if(nodes[i].m&&nodes[i].visit!=epoch)return false;
 return true;
}
void setpaths(int k,Paths &parts){
 int p=0;
 while(bynet[k].size()<parts.size()){
 bynet[k].push_back(E.size());E.push_back({nets[k][0],nets[k][1],0});
 }
 for(int j:bynet[k]){
 E[j].path.clear();
 if(p<parts.size())E[j].path.swap(parts[p++]);
 }
}
bool separated(const vector<int>&p){
 vector<int> vv;
 for(int i=1;i<p.size();i++)if(abs(p[i]-p[i-1])==S){
 for(int u:vv){int x=xx(p[i])-xx(u),y=yy(p[i])-yy(u);if(x*x+y*y<9)return false;}
 vv.push_back(p[i]);
 for(int y=-2;y<=2;y++)for(int x=-2;x<=2;x++)if((nodes[p[i]%S+x+y*W].m>>8))return false;
 }
 return true;
}
int single(int k,int iter){
 setgraph(k);
 if(!graphok(k))return 0;
 Paths parts=paths();
 shuffle(parts.begin(),parts.end(),rng);
 int improved=0;
 for(auto &p:parts){
 Score a;a.path(p);
 if(!a.vias&&(a.bends<2&&iter%3!=0||a.len<100))continue;
 if(!branch(p.front())||!branch(p.back()))continue;
 bool invalid=false;
 for(int t=1;t+1<p.size();t++)if(branch(p[t])){invalid=true;break;}
 if(invalid)continue;
 change(p,0);
 int ia=nets[k][0],ib=nets[k][1];root[ia]=ia;root[ib]=ib;
 ++epoch;collect(p.front(),tree[ia]);collect(p.back(),tree[ib]);
 if(tree[ia].size()<tree[ib].size()||(tree[ia].size()==tree[ib].size()&&rng()%2))swap(ia,ib);
 Edge trial{ia,ib,0};
 if(route(trial,min(900000,20000+a.value()*(iter%3==0?50:130)))){
 auto &r=trial.path;Score b;b.path(r);
 if(better(b,a)&&separated(r)){
 p.swap(r);improved++;
 }
 }
 change(p,1);
 }
 if(improved){
 assert(graphok(k));
 auto merged=paths();setpaths(k,merged);
 }
 return improved;
}
void chainopt(int iters,string stem){
 mode=1;
 for(int it=0;it<iters;it++){
 weight=it%3==0?12:it%3==1?10:11;
 wrongWay=it%3==0?12:10;diagonal=14;
 viaCost=it%3==0?480:it%3==1?620:800;bendCost=it%3==0?18:it%3==1?25:32;
 shuffle(active.begin(),active.end(),rng);
 int changes=0;
 for(int k:active){
 occNet(k,-1);changes+=single(k,it);occNet(k,1);
 }
 report(it,changes);
 save(stem+to_string(it)+".dat");output((stem+to_string(it)).c_str());
 }
}

short owner[2*S],holes[S];
void identify(int k,int s){
 for(int j:bynet[k]){
 int prev=-1;
 for(int i:E[j].path){
 owner[i]=s;
 if(abs(prev-i)==S)holes[i%S]=s;
 prev=i;
 }
 }
}
vector<int> victims(const vector<int>&p,int net){
 vector<int> other;
 auto add=[&](int k){if(k&&k!=net&&find(other.begin(),other.end(),k)==other.end())other.push_back(k);};
 int prev=-1;
 for(int i:p){
 bool via=abs(i-prev)==S;
 prev=i;
 if(c[i].tracks||(via&&c[i%S].vias)){
 int r=via?3:2;
 for(int y=-r;y<=r;y++)for(int x=-r;x<=r;x++){
 int d=x*x+y*y,j=i+x+y*W;
 if(via){
 if(d<13)add(holes[j%S]);
 if(d<8){add(owner[j%S]);add(owner[j%S+S]);}
 }else{
 if(d<8)add(holes[j%S]);
 if(d<4)add(owner[j]);
 }
 }
 }
 }
 return other;
}
int tunecost,mt,shots,hits;
bool clockNet(int k){
 switch(k){case 1:case 5:case 6:case 8:case 15:case 16:case 17:case 49:case 50:case 406:case 466:case 397:case 679:case 586:case 509:case 518:case 742:case 743:case 722:return true;}return false;
}

bool replaceArc(int k,vector<int>&p,int lim){
 int ia=nets[k][0],ib=nets[k][1];root[ia]=ia;root[ib]=ib;
 bool entireA=branch(p.front()),entireB=branch(p.back());
 change(p,0);
 ++epoch;
 if(entireA)collect(p.front(),tree[ia]);else tree[ia]={p.front()};
 if(entireB)collect(p.back(),tree[ib]);else tree[ib]={p.back()};
 if(tree[ia].size()<tree[ib].size()||(tree[ia].size()==tree[ib].size()&&rng()%2))swap(ia,ib);
 Edge trial{ia,ib,0};
 bool ok=route(trial,lim)&&separated(trial.path);
 if(ok)p.swap(trial.path);
 change(p,1);return ok;
}
int checkhard(int k){
 for(int j:bynet[k])if(E[j].path.size()&&clashes(E[j]))return 1;
 return 0;
}
bool displace(int k){
 if(!checkhard(k))return true;
 setgraph(k);if(!graphok(k))return false;
 for(int step=0;step<5;step++){
 Paths arcs=paths();
 bool altered=false;
 for(auto &p:arcs){
 Edge e{0,0,0,p};
 if(!clashes(e))continue;
 Score a;a.path(p);
 if(!replaceArc(k,p,min(400000,20000+a.value()*66)))return false;
 altered=true;break;
 }
 if(!altered){
 if(!graphok(k))return false;
 setpaths(k,arcs);
 return !checkhard(k);
 }
 }
 return false;
}
bool attempt(int k,vector<int> p,int it){
 Score a;a.path(p);
 if(!a.vias)return false;
 mode=2;weight=10;pen=tunecost;viaCost=mt;wrongWay=10;diagonal=14;bendCost=it%2?18:24;
 setgraph(k);
 if(!graphok(k))return false;
 if(!replaceArc(k,p,min(650000,20000+a.value()*90)))return false;
 Score b;b.path(p);
 if(a.vias<=b.vias||b.value()>=a.value()||!graphok(k))return false;
 auto bad=victims(p,k);if(bad.size()>5)return false;
 auto arcs=paths();
 int deltaV=0,deltaL=0,deltaB=0;
 vector<int> mod;
 vector<Paths> backup;
 auto stage=[&](int t){
 mod.push_back(t);backup.emplace_back();
 for(int j:bynet[t])backup.back().push_back(E[j].path);
 auto a=metric(t);deltaV-=a.vias;deltaL-=a.len;deltaB-=a.bends;
 };
 stage(k);setpaths(k,arcs);occNet(k,1);
 shots++;bool ok=true;
 mode=1;weight=11;viaCost=990;bendCost=20;
 for(int t:bad){
 if(nets[t].size()>32||clockNet(t)){ok=false;break;}
 occNet(t,-1);stage(t);
 ok=displace(t);
 occNet(t,1);if(!ok)break;
 }
 occNet(k,-1);
 if(ok&&!checkhard(k)){
 for(int t:mod){
 auto x=metric(t);deltaV+=x.vias;deltaL+=x.len;deltaB+=x.bends;
 }
 if(deltaV<0&&deltaL<=50-145*deltaV&&deltaV*520+deltaB*21+deltaL<0){
 for(int j=0;j<mod.size();j++)for(auto &q:backup[j]){
 int last=-1;
 for(int i:q){
 owner[i]=0;if(abs(last-i)==S)holes[i%S]=0;last=i;
 }
 }
 for(int t:mod)identify(t,t);
 hits++;return true;
 }
 }
 for(int j=0;j<mod.size();j++){
 int t=mod[j];
 if(t!=k)occNet(t,-1);
 setpaths(t,backup[j]);
 if(t!=k)occNet(t,1);
 }
 return false;
}
void trans(int iters,string stem){
 for(int k:active)identify(k,k);
 for(int it=0;it<iters;it++){
 tunecost=vector<int>{155,73,295,215,56,124}[it];mt=vector<int>{1210,755,1400,1040,810,910}[it];
 shuffle(active.begin(),active.end(),rng);
 shots=0;hits=0;
 int idx=0;
 for(int k:active){
 if(nets[k].size()>32)continue;
 setgraph(k);if(!graphok(k))continue;
 Paths arcs=paths();
 shuffle(arcs.begin(),arcs.end(),rng);
 occNet(k,-1);
 bool done=false;
 for(auto &p:arcs){
 vector<int> v;
 for(int i=1;i<p.size();i++)if(abs(p[i]-p[i-1])==S)v.push_back(i);
 if(v.empty())continue;
 int pad=vector<int>{57,20,28,80,14,36}[it];
 int size=int(p.size());
 vector<pair<int,int>> windows;
 for(int i=0;i<=v.size();i++){
 int start=i==0?0:max((i==1?0:v[i-2]),v[i-1]-1-pad);
 int end=i==v.size()?size-1:min((i+1==v.size()?size-1:v[i+1]-1),v[i]+pad);
 if(i==0&&i+1<v.size()&&end==v[i+1]-1)end=(v[i]+v[i+1])/2;
 if(start<end)windows.emplace_back(start,end);
 }
 sort(windows.begin(),windows.end());
 windows.erase(unique(windows.begin(),windows.end()),windows.end());
 shuffle(windows.begin(),windows.end(),rng);
 for(auto [a,b]:windows){
 vector<int> section(p.begin()+a,p.begin()+b+1);
 if(attempt(k,section,it)){done=true;break;}
 }
 if(done)break;
 }
 occNet(k,1);
 if(++idx%200==0)fprintf(stderr,"%d: %d/%d %.1f\n",idx,hits,shots,clock()*.001);
 }
 for(int k:active){
 occNet(k,-1);assert(!checkhard(k));occNet(k,1);
 }
 report(it,hits);
 save(stem+to_string(it)+".dat");output((stem+to_string(it)).c_str());
 }
}
int main(int argc,char**argv){
 init();load(argv[1]);setup();prepare();trans(atoi(argv[2]),argv[3]);
}
