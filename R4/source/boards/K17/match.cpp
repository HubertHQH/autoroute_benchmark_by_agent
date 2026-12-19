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

void init(){
 ifstream f("pads");
 int n,l,s;double x,y,w,h,r,a,b;string ref,id;
 while(f>>n>>l>>x>>y>>w>>h>>r>>a>>b>>ref>>id>>s){
 int u=round((x-107.5)*20),j=round((y-81.2)*20);
 if(!n && id=="-"&&l!=2&&ref.substr(0,3)!="FID")continue;
 if(ref=="C121"||ref=="R68"){w=h=.8;r=.1;}
 if(ref.substr(0,2)=="JP"){if(w==1)h=1.5;else w=1.5;}
 if(ref=="Q4"&&s==6){w+=.54;x+=.27;}
 if(ref=="NT1")u+=id=="1"?-4:4;
 P.push_back({n,l,u,j,w,h,ref,id});
 for(int yy=max(0,int(j-h*10-10));yy<=min(H-1,int(j+h*10+10));yy++)
 for(int xx=max(0,int(u-w*10-10));xx<=min(W-1,int(u+w*10+10));xx++){
 int i=yy*W+xx;
 double g=hypot(max(0.,abs(X(i)-x)-w/2+r),max(0.,abs(Y(i)-y)-h/2+r))-r;
 if(g<(l==2?.36:.294))add(v[i],(g<.16&&!(n==1&&(ref=="U1"&&id=="25"||ref=="U2"&&id=="49"||(ref=="U16"||ref=="U17")&&id=="7")))||l==2||!n?-1:n);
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

int plane(int n,int q){
 double x=X(q),y=Y(q);
 if(n==1||n==2)return 1;
 if(n==6)return x<116.6||x>161.45||y<93.6||y>117.35||x<123.85&&y>97.35&&y<98.7||x<137.8&&y>114.4;
 if(n==7)return x>138.55&&x<160.85&&y>94.4&&y<116.7;
 if(n==176)return x>117.4&&x<138&&y>94.4&&y<113.6&&(x>124.5||y<96.75||y>99.35);
 return 0;
}
#include <chrono>
#include <random>
#include <set>
constexpr int L=5,V=S*L;
int pos(const Pad &p){return p.y*W+p.x;}
int dis(int i,int j){int x=abs(i%W-j%W),y=abs(i%S/W-j%S/W);return max(x,y)*10+min(x,y)*4;}
struct Edge{int a,b;vector<int>path;bool bad=false;};
struct Net{int n;vector<Edge> edges;int bad=0;};
Net nets[400];
vector<int>order;
int parent[3000];
int getp(int x){return parent[x]==x?x:parent[x]=getp(parent[x]);}
void prepare(){
 vector<tuple<int,int,int>> pairs;
 for(int i=0;i<P.size();i++){
 parent[i]=i;
 Pad &p=P[i];int n=p.n;
 if(n==0)continue;
 if(n==1||n==2||n==7||n==176||n==6){
 if(p.l!=2)nets[n].edges.push_back({i,-1});
 continue;}
 for(int j=0;j<i;j++)if(P[j].n==n)
 pairs.emplace_back(dis(pos(p),pos(P[j]))+(p.l+P[j].l==1?280:0),i,j);
 }
 sort(pairs.begin(),pairs.end());
 for(auto [c,a,b]:pairs){
 int u=getp(a),w=getp(b);if(u==w)continue;
 parent[u]=w;if(P[a].l==P[b].l && dis(pos(P[a]),pos(P[b]))<=20)continue;nets[P[a].n].edges.push_back({a,b});
 }
 for(int i=1;i<400;i++)if(nets[i].edges.size()){order.push_back(i);nets[i].n=i;}
}
vector<int> mtr,mtv,mvv,mnear;
void masks(){
 for(int y=-10;y<=10;y++)for(int x=-10;x<=10;x++){
 int r=x*x+y*y,o=x+y*W;
 if(r<15)mtr.push_back(o);
 if(r<47)mtv.push_back(o);
 if(r<96)mvv.push_back(o);
 if(r<81)mnear.push_back(o);
 }}
struct Cell{short cnt,own;int hist;};
Cell cell[V+S];
short nearv[S];
void stamp(const Edge &e,int c){
 for(int i:e.path){
 if(i>=V){
 for(int o:mvv)cell[i+o].cnt+=c;
 for(int k=0;k<L;k++)for(int o:mtv)cell[i-V+k*S+o].cnt+=c;
 }else{
 for(int o:mtr)cell[i+o].cnt+=c;
 for(int o:mtv)cell[i%S+V+o].cnt+=c;
 }
 }}
void selfstamp(const Edge&e,int c){
 for(int i:e.path){
 cell[i].own+=c;
 if(i>=V)for(int o:mnear)nearv[i-V+o]+=c;
 }}
struct Work{int cost,pre;};
Work work[V];
struct Item{int f,g,i;bool operator<(const Item&b)const{return f>b.f;}};
int penalty,iter;bool hard=false;unsigned char closed[V];
long long visits;
mt19937 rng(421);
int weight=16;
int viaprice=310;
int cellcost(int i){
 Cell &z=cell[i];return z.hist+(z.cnt?penalty+min(14,int(z.cnt))*penalty/16:0);
}
int viavalue(int i,int n){
 if((hard&&cell[i+V].cnt)||v[i]&&v[i]!=n||nearv[i]&&!cell[i+V].own)return 100000000;
 return (cell[i+V].own?30:viaprice)+cellcost(i+V)*8;
}
bool solve(Edge &e,int limit){
 int n=P[e.a].n;
 bool power=e.b==-1;
 int a=e.a,b=power?a:e.b;
 int goals[2]={pos(P[b]),pos(P[a])},gl[2]={P[b].l,P[a].l};
 priority_queue<Item>heap[2];
 vector<int>touched;
 int best=100000000,end=-1,other=-1;
 auto push=[&](int i,int g,int p,int side){
 Work &w=work[i];
 if(w.cost){
 if((w.cost<0)!=side){
 if(g+abs(w.cost)<best){best=g+abs(w.cost);end=p;other=i;}
 return;
 }
 if(closed[i]||abs(w.cost)<=g)return;
 }else touched.push_back(i);
 w.cost=side?-g:g;w.pre=p;
 int h=power?0:dis(i,goals[side])*weight/10+((gl[side]==2||gl[side]==i/S)?0:viaprice-50);
 heap[side].push({g+h,g,i});
 };
 for(int side=0;side<(power?1:2);side++){
 auto &p=P[side?b:a];for(int k=0;k<L;k++)if(p.l==2||p.l==k)push(k*S+pos(p),1,-1,side);
 }
 int turn=0;
 int extra=-1;
 while(touched.size()<limit){
 int side=power?0:turn++&1;
 if(heap[side].empty())break;
 auto [f,g,i]=heap[side].top();heap[side].pop();
 if(abs(work[i].cost)!=g)continue;closed[i]=1;
 int pre=work[i].pre;
 if(power){
 if(g>=best)break;
 if(plane(n,i)){
 int val=viavalue(i%S,n);
 if(val<100000000){
 int total=g+val+cellcost(i);
 if(total<best){end=i;best=total;}
 }}
 }else if(end!=-1&&(extra<0?extra=1200:--extra)==0)break;
 int layer=i/S;
 for(int k=0;k<8;k++){
 int j=i+d[k];if((hard&&cell[j].cnt)||t[j]&&t[j]!=n)continue;
 int cost=k&1?14:10;
 if(layer>=4)cost+=layer==4?3:5;
 if(cell[j].own)cost=4;
 if(pre>=0&&i-pre!=d[k]&&pre/S==layer)cost+=38;
 if(work[j].cost&&(work[j].cost<0)==side&&abs(work[j].cost)<=g+cost)continue;
 push(j,g+cost+cellcost(j),i,side);
 }
 if(!power&&(pre<0||pre/S==layer)){
 int val=viavalue(i%S,n);
 if(val<100000000)for(int k=0;k<L;k++)if(k!=layer)push(i%S+k*S,g+val,i,side);
 }
 }
 visits+=touched.size();
 bool ok=false;
 if(end>=0){
 vector<int>path,vs;
 for(int i=end;i>=0;i=work[i].pre)path.push_back(i);
 reverse(path.begin(),path.end());
 for(int i=other;i>=0;i=work[i].pre)path.push_back(i);
 vector<int>result;
 ok=true;
 if(power)result.reserve(path.size()+1);
 for(int i:path){
 if(!result.empty()&&result.back()/S!=i/S){
 int u=i%S;
 for(int k:vs)if(dis(u,k)<100)ok=false;
 vs.push_back(u);result.push_back(u+V);
 }
 result.push_back(i);
 }
 if(power)result.push_back(V+end%S);
 if(ok)e.path.swap(result);
 }
 for(int i:touched){work[i].cost=0;closed[i]=0;}
 return ok;
}
bool conflict(Edge &e,bool hist=false){
 if(e.path.empty())return true;
 bool bad=false;
 for(int i:e.path)if(cell[i].cnt>0){
 bad=true;
 if(!hist)return true;
 if(i>=V){
 for(int o:mtv)cell[i+o].hist+=3;
 for(int o:mtr)cell[i+o].hist+=6;
 cell[i].hist+=5;
 }else{
 for(int o:mtr)cell[i+o].hist+=1;
 cell[i].hist+=3;
 }
 }
 return bad;
}
int scan(bool hist){
 int bad=0;
 for(int n:order){
 Net &net=nets[n];net.bad=0;
 for(auto &e:net.edges)stamp(e,-1);
 for(auto &e:net.edges)if((e.bad=conflict(e,hist)))net.bad++;
 for(auto &e:net.edges)stamp(e,1);
 bad+=net.bad;
 }
 return bad;
}
void reroute(Net&net,int &cnt,int&fail){
 for(auto&e:net.edges){stamp(e,-1);selfstamp(e,1);}
 shuffle(net.edges.begin(),net.edges.end(),rng);
 for(auto&e:net.edges){
 if(!conflict(e))continue;
 selfstamp(e,-1);
 cnt++;
 hard=true;
 bool ok=solve(e,e.b<0?4000:(iter>25?160000:46000));
 hard=false;
 if(!ok){
 weight=iter>25?16+rng()%5:15;
 if(!solve(e,e.b<0?12000:(iter>25?400000:140000)))fail++;
 weight=16;
 }
 selfstamp(e,1);
 }
 for(auto&e:net.edges){selfstamp(e,-1);stamp(e,1);}
}
void exportEdge(ofstream&fo,int n,Edge&e,set<int>&used){
 auto &p=e.path;
 for(int a=0;a<p.size();){
 int i=p[a];
 if(i>=V){
 if(used.insert(i).second)fo<<n<<" "<<i%S<<" "<<i%S<<" -1\n";
 a++;continue;
 }
 if(a+1==p.size()||p[a+1]>=V){a++;continue;}
 int di=p[a+1]-i;int j=a+1;
 while(j+1<p.size()&&p[j+1]-p[j]==di)j++;
 fo<<n<<" "<<i%S<<" "<<p[j]%S<<" "<<i/S<<"\n";a=j;
 }}
int save(string file,int best){
 vector<int>ord=order;
 sort(ord.begin(),ord.end(),[](int a,int b){return nets[a].bad<nets[b].bad;});
 vector<Edge*>omit;
 for(int n:ord)if(nets[n].bad)for(auto&e:nets[n].edges)if(e.bad)stamp(e,-1);
 for(int n:ord)if(nets[n].bad){
 for(auto&e:nets[n].edges)if(!e.bad)stamp(e,-1);
 for(auto&e:nets[n].edges)if(e.bad&&conflict(e)){omit.push_back(&e);e.bad=true;}else e.bad=false;
 for(auto&e:nets[n].edges)if(!e.bad)stamp(e,1);
 }
 for(auto e:omit)stamp(*e,1);
 if(omit.size()<best){
 ofstream fo(file),lost(file+".lost"),snap(file+".snap");
 for(int n:ord)for(auto &e:nets[n].edges){
 snap<<n<<" "<<e.a<<" "<<e.b<<" "<<e.bad<<" "<<e.path.size();
 for(int p:e.path)snap<<" "<<p;
 snap<<"\n";
 }
 for(int n:ord){
 set<int>used;
 for(auto &e:nets[n].edges)if(!e.bad)exportEdge(fo,n,e,used);else{
 lost<<n<<" "<<P[e.a].ref<<" "<<P[e.a].id;
 if(e.b>=0)lost<<" "<<P[e.b].ref<<" "<<P[e.b].id;
 lost<<" "<<e.path.size()<<"\n";
 }}
 }
 return omit.size();
}
void loadSnap(string f){
 ifstream in(f+".snap");
 int n,a,b,bad,size;
 for(int i:order)nets[i].edges.clear();
 while(in>>n>>a>>b>>bad>>size){
 Edge e{a,b};e.bad=bad;
 e.path.resize(size);for(int&i:e.path)in>>i;
 nets[n].edges.push_back(e);stamp(e,1);
 }
}
double measure(const Edge &e,int n){
 double c=0;
 int last=0,heading=0;
 for(int i:e.path){
 if(i>=V){
 c+=cell[i].own?30:e.b<0?220:1050;
 heading=last=0; continue;
 }
 if(last){
 int a=i-last;int x=i%W-last%W,y=i/W-last/W;
 double w=x*y?14:10;
 if(i/S==4)w+=3;
 if(cell[i].own)w*=0.35;
 if(a!=heading&&heading){
 w+=40;
 int nx=last%W-(last-heading)%W,ny=last/W-(last-heading)/W;
 if(x*nx+y*ny<=0)w+=100;
 }
 c+=w;heading=a;
 }
 last=i;
 }
 return c;
}
int mate[400];
void pairsinit(){
 auto setpair=[](int a,int b){mate[a]=b;mate[b]=a;};
 setpair(45,47);
 setpair(46,48);
 setpair(49,51);
 setpair(50,52);
 setpair(53,55);
 setpair(54,56);
 setpair(57,59);
 setpair(58,60);
 setpair(61,63);
 setpair(62,64);
 setpair(65,67);
 setpair(66,68);
 setpair(69,71);
 setpair(70,72);
 setpair(73,75);
 setpair(74,76);
 setpair(77,79);
 setpair(78,80);
 setpair(81,83);
 setpair(82,84);
 setpair(140,143);
 setpair(141,144);
 setpair(156,152);
 setpair(157,153);
 setpair(158,154);
 setpair(159,155);
 setpair(163,164);
 setpair(212,195);
 setpair(213,196);
 setpair(217,200);
 setpair(218,201);
 setpair(219,202);
 setpair(220,204);
 setpair(221,205);
 setpair(222,206);
 setpair(225,209);
 setpair(226,210);
 setpair(227,211);
 setpair(293,291);
 setpair(330,326);
}
unsigned char couple[V];
void attract(int n,bool on){
 if(!mate[n])return;
 for(auto &e:nets[mate[n]].edges)for(int u:e.path)if(u<V){
 for(int y=-14;y<=14;y++)for(int x=-14;x<=14;x++){
 int r=x*x+y*y;int i=u+y*W+x;
 if(i<0||i>=V||r>196)continue;
 int val=r<=36?6:r<=64?5:r<=100?4:r<=144?2:1;
 couple[i]=on?max(val,(int)couple[i]):0;
 }}
}
double level[5]={0,1.545,.275,1.27,.60667};
double elength(Edge &e,bool via=true){
 double len=0;
 int prev=-1;
 for(int i:e.path)if(i<V){
 if(prev>=0){
 if(prev/S!=i/S){if(via)len+=20*abs(level[prev/S]-level[i/S]);}
 else len+=i%W==prev%W||i/W==prev/W?1:sqrt(2.);
 }
 prev=i;
 }
 return len;
}
short selfdist[V];
void selfprotect(const vector<int>&path,int x){
 for(int i:path)if(i<V){
 for(int o:mtv)selfdist[i+o]+=x;
 }else{
 for(int z=0;z<L;z++)for(int o:mvv)selfdist[i-V+S*z+o]+=x;
 }}
bool tune(Edge&e,int n,double delta){
 if(delta<3.2)return false;
 auto &p=e.path;
 stamp(e,-1);
 double best=delta-2;
 int st=0,en=0;
 vector<int> insert;
 for(int a=0;a+10<p.size();a++){
 if(p[a]>=V||p[a+1]>=V||p[a]/S>=4)continue;
 int dir=0;
 while(dir<8&&d[dir]!=p[a+1]-p[a])dir++;
 if(dir==8)continue;
 int b=a+1;
 while(b+1<p.size()&&p[b+1]-p[b]==d[dir])b++;
 if(b-a<14){a=b-1;continue;}
 vector<int>rest(p.begin(),p.begin()+a+1);
 rest.insert(rest.end(),p.begin()+b,p.end());selfprotect(rest,1);
 vector<int>pref(b-a+1);
 for(int i=a;i<b;i++)pref[i-a+1]=pref[i-a]+couple[p[i]];
 int dia=dir&1;
 for(int longer=0;longer<=1;longer++)
 for(int ramp=4;ramp<=min(34,b-a);ramp++)
 for(int height=longer?3:0;height<=(longer?26:0);height++){
 if(longer&&ramp>9)break;
 double extra=(1+longer)*ramp*(dia?2-sqrt(2.):2*sqrt(2.)-2)+height*(dia?2*sqrt(2.):2);
 if(abs(extra-delta)>best||extra>delta+1.1)continue;
 int m=(dia?1:2)*ramp*(1+longer);
 for(int flat=(dia?7:10);flat<=min(28,b-a-m-10);flat+=4){
 int chord=m+flat;
 for(int u=a+5;u+chord<=b-5;u++){
 double rating=abs(extra-delta)+longer*2.6+.025*chord+.1*(pref[u+chord-a]-pref[u-a]);
 if(rating>=best)continue;
 for(int s:{1,-1}){
 int current=p[u];vector<int>v;
 bool ok=true;
 auto forward=[&](int rotation,int len){
 for(int j=0;j<len&&ok;j++){
 current+=d[(dir+s*rotation+8)%8];
 if(t[current]||cell[current].cnt||selfdist[current]){ok=false;break;}
 v.push_back(current);
 }};
 forward(1,ramp);
 if(longer){forward(2,height);forward(1,ramp);}
 forward(0,flat);
 forward(-1,ramp);
 if(longer){forward(-2,height);forward(-1,ramp);}
 if(!ok||current!=p[u+chord])continue;
 if(rating<best){
 best=rating;
 st=u;en=u+chord;insert.swap(v);
 }
 }
 }
 }
 }
 selfprotect(rest,-1);
 a=b-1;
 }
 if(en){
 p.erase(p.begin()+st+1,p.begin()+en+1);
 p.insert(p.begin()+st+1,insert.begin(),insert.end());
 }
 stamp(e,1);
 return en;
}
struct Rating{
 double len=0,tr=0,b=0,coupling=0,plane=0;
 int vias=0;
 Rating(const Edge &e){
 int last=-1,h=0;
 for(int i:e.path){
 if(i>=V){
 if(!cell[i].own)vias++;
 last=-1;h=0;continue;
 }
 if(last!=-1){
 int d=i-last;
 double w=(abs(d)==1||abs(d)==W)?1:1.414214;
 len+=w;
 if(cell[i].own)w*=.2;
 tr+=w;
 if(i/S==4)plane+=w;
 coupling+=w*couple[i]/6;
 if(h&&d!=h){
 int dot=(last%W-(last-h)%W)*(i%W-last%W)+(last/W-(last-h)/W)*(i/W-last/W);
 b+=dot<=0?5:1;
 }
 h=d;
 }
 last=i;
 }
 }
 double score(int n,double target){
 double skew=target>0?abs(len-target):0;
 return tr+vias*(mate[n]?72:95)+b*3.5-coupling*.78+plane*.75+skew*1.25;
 }
};
int currentN;
bool replacePath(Edge&e,int limit,int maxc,int hw,int via,int mul){
 int n=currentN;
 int goal=pos(P[e.b]),gl=P[e.b].l;
 priority_queue<Item>heap;
 vector<int> q;
 int end=-1;
 auto push=[&](int j,int g,int pre){
 if(g>=maxc||closed[j]||work[j].cost&&work[j].cost<=g)return;
 int lower=dis(j,goal);
 if(g+lower*7/10>=maxc && nets[n].edges.size()==1)return;
 if(!work[j].cost)q.push_back(j);
 work[j]={g,pre};
 int h=lower*hw/10+(gl==2||gl==j/S?0:via-90);
 heap.push({g+h,g,j});
 };
 Pad &p=P[e.a];
 for(int k=0;k<L;k++)if(p.l==k||p.l==2)push(pos(p)+k*S,1,-1);
 while(!heap.empty()&&q.size()<limit){
 auto [f,g,i]=heap.top();heap.pop();
 if(g!=work[i].cost)continue;
 closed[i]=1;int pre=work[i].pre;
 if(i%S==goal&&(gl==2||i/S==gl)){end=i;break;}
 int layer=i/S;
 for(int k=0;k<8;k++){
 int j=i+d[k];
 if(closed[j]||cell[j].cnt||t[j]&&t[j]!=n)continue;
 int w=(k&1?14:10)+(layer==4?14:0);
 if(cell[j].own)w=2;
 else w=max(3,w-couple[j]*mul/5);
 if(pre>=0&&i-pre!=d[k]&&pre/S==layer){
 int dot=(i%W-pre%W)*(j%W-i%W)+(i/W-pre/W)*(j/W-i/W);
 w+=dot<=0?135:33;
 }
 push(j,g+w,i);
 }
 if(pre<0||layer==pre/S){
 int j=i%S;
 if(!cell[j+V].cnt&&(!v[j]||v[j]==n)&&(!nearv[j]||cell[V+j].own)){
 int vg=g+(cell[V+j].own?20:via);
 if(vg<maxc)for(int k=0;k<L;k++)if(k!=layer)push(j+k*S,vg,i);
 }}
 }
 bool ok=false;
 if(end>=0){
 vector<int>path,vs;
 ok=true;
 for(int i=end;i>=0;i=work[i].pre){
 int j=work[i].pre;
 path.push_back(i);
 if(j>=0&&j/S!=i/S){
 for(int h:vs)if(dis(i,h)<100)ok=false;
 vs.push_back(i);path.push_back(i%S+V);
 }}
 if(ok)e.path.swap(path);
 }
 for(int i:q){work[i].cost=0;closed[i]=0;}
 visits+=q.size();return ok;
}
void improve(int round,int cap){
 shuffle(order.begin(),order.end(),rng);
 int tested=0,accepted=0,viachange=0;
 visits=0;
 for(int n:order){
 currentN=n;if(!mate[n])continue;
 auto&nt=nets[n];if(nt.edges[0].b<0)continue;
 for(auto &e:nt.edges){stamp(e,-1);selfstamp(e,1);}
 attract(n,true);
 double target=0;
 if(mate[n]&&nt.edges.size()==1&&nets[mate[n]].edges.size()==1)target=Rating(nets[mate[n]].edges[0]).len;
 shuffle(nt.edges.begin(),nt.edges.end(),rng);
 for(auto&e:nt.edges){
 selfstamp(e,-1);
 Rating old(e);
 int dir=round%2;
 Edge trial=e;
 if(dir)swap(trial.a,trial.b);
 double orig=old.score(n,target);
 int hw=round%3==0?14:round%3==1?11:10;
 int via=round%3==0?1500:round%3==1?1000:600;
 if(mate[n])via=round%2==0?630:970;
 int bound=round%3==0&&old.vias>=2&&!mate[n]?int(10*old.tr+old.b*40+(old.vias-1)*via+500):int(10*old.tr+old.vias*via+old.b*40+900);
 if(old.vias>1||old.plane>0||mate[n]||round==2){
 tested++;
 if(replacePath(trial,cap,bound,hw,via,round%2?7:5)){
 Rating alt(trial);
 if(alt.vias<=old.vias && (!mate[n]||alt.len<=old.len+9||target>old.len) && alt.score(n,target)+.05<orig && alt.len<=old.len+max(55.,old.len*.13)){
 e.path.swap(trial.path);accepted++;viachange+=old.vias-alt.vias;
 }
 }}
 selfstamp(e,1);
 }
 attract(n,false);
 for(auto&e:nt.edges){selfstamp(e,-1);stamp(e,1);}
 }
 cout<<round<<" tries "<<tested<<" changed "<<accepted<<" k "<<visits/1000<<" vias saved "<<viachange<<" bad "<<scan(false)<<endl;
}

int main(int argc,char**argv){
 init();masks();prepare();loadSnap(argv[1]);pairsinit();
 for(int r=0;r<4;r++)improve(r,275000);
 double before=0,after=0;int count=0;
 for(int n:order)if(n<mate[n]&&nets[n].edges.size()==1&&nets[mate[n]].edges.size()==1){
 auto &a=nets[n].edges[0],&b=nets[mate[n]].edges[0];
 double d=elength(a)-elength(b);
 before+=abs(d);count++;
 int x=d<0?n:mate[n];attract(x,true);
 tune(d<0?a:b,x,abs(d));
 double rem=elength(a)-elength(b);
 if(abs(rem)>12&&rem*d>0&&abs(d)-abs(rem)>2)tune(d<0?a:b,x,abs(rem));
 attract(x,false);
 double f=elength(a)-elength(b);
 after+=abs(f);cout<<n<<" "<<mate[n]<<" "<<d*.05<<" -> "<<f*.05<<endl;
 }
 cout<<"pairs "<<count<<" mean skew mm "<<before*.05/count<<" -> "<<after*.05/count<<" conflicts "<<scan(false)<<endl;
 save(argv[2],10000);
}
