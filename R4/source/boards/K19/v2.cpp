#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>
#include <queue>
#include <map>
#include <ctime>
using namespace std;
const int W=3700,H=1650,L=W*H;
struct Node {int g,prev;short obs;};
Node cell[2*L]; short vi[L];
void mark(short &x,int n){if(!x)x=n;else if(x!=n)x=-1;}
struct P{int n,x,y,l;int pos(){return x+y*W;}};
vector<P> pads;
map<int,vector<int>> groups;
struct Edge{int i,j,d;};
vector<Edge> edges;
int oct(int x,int y){return 10*max(x,y)+4*min(x,y);}
vector<int> st4,st7,st10;
void init(){
 for(int i=-10;i<=10;i++)for(int j=-10;j<=10;j++){
 int r=i*i+j*j,d=i+j*W;
 if(r<16)st4.push_back(d);if(r<49)st7.push_back(d);if(r<100)st10.push_back(d);}
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
 int k=x+y*W;
 if(x<540||x>3652||y<570||y>1627||(x>2044&&y>1339)||(y>1450&&x+y>3395)||(y>1545&&((x>681&&x<948)||(x>1568&&x<1595)||x>1731)))cell[k].obs=cell[k+L].obs=vi[k]=-1;
 if(y>1535||x<545||x>3645||y<575||(x>2040&&y>1335)||(y>1445&&x+y>3390))vi[k]=-1;
 }
 FILE *f=fopen("pins","r");int n,l;double x,y,w,h,r,u;
 while(fscanf(f,"%d%lf%lf%lf%lf%d%lf%lf",&n,&x,&y,&w,&h,&l,&r,&u)==8){
 if(n>0)groups[n].push_back((int)pads.size());else n=-1;
 pads.push_back({n,int(round(x*10)),int(round(y*10)),l});
 for(int j=int((y-h/2-1)*10);j<(y+h/2+1)*10;j++)for(int i=int((x-w/2-1)*10);i<(x+w/2+1)*10;i++){
 int k=i+j*W;
 double dx=max(0.,abs(i*.1-x)-w/2+r),dy=max(0.,abs(j*.1-y)-h/2+r),d=sqrt(dx*dx+dy*dy)-r;
 if(d<.3043){if(l&1)mark(cell[k].obs,n);if(l&2)mark(cell[k+L].obs,n);}
 if(d<.601)mark(vi[k],d<.50||u>0?-1:n);
 }
 }
 for(auto &g:groups){
 auto a=g.second;
 if(g.first==119||g.first==203){for(int i:a)if(pads[i].l!=3)edges.push_back({i,-1,0});continue;}
 for(int j=1;j<a.size();j++){
 int best=1e8,s=0,t=0;
 for(int i=0;i<j;i++)for(int k=j;k<a.size();k++){
 P p=pads[a[i]],q=pads[a[k]];int d=oct(abs(p.x-q.x),abs(p.y-q.y))+((p.l&q.l)?0:250);
 if(d<best)best=d,s=i,t=k;
 }
 swap(a[j],a[t]); edges.push_back({a[j],a[s],best});
 }
 }
 stable_sort(edges.begin(),edges.end(),[](auto a,auto b){return a.d<b.d;});
}
int dirs[]={1,1+W,W,W-1,-1,-1-W,-W,1-W};
struct Q{int k,g,f;bool operator<(const Q&o)const{return f==o.f?g<o.g:f>o.f;}};
FILE *out;
vector<int> tree[3000];
int owner[3000];
int dest[2*L];
int id=0;
bool run(Edge e,int limit){
 P a=pads[e.i],b=e.j<0?a:pads[e.j];int n=a.n;
 bool plane=e.j<0;
 ++id;
 int src=e.i,tgt=e.j;
 if(!plane){
 if(tree[owner[src]].size()>tree[owner[tgt]].size()){swap(src,tgt);swap(a,b);}
 for(int k:tree[owner[tgt]])dest[k]=id;
 }
 priority_queue<Q> q;vector<int> touched;
 auto push=[&](int k,int g,int prev){
 auto &c=cell[k];if((c.obs&&c.obs!=n)||(c.g&&c.g<=g))return;
 if(!c.g)touched.push_back(k);c.g=g;c.prev=prev;
 int h=plane?0:oct(abs(k%W-b.x),abs(k%L/W-b.y))*15/10+((b.l&(1<<(k/L)))?0:320);
 q.push({k,g,g+h});};
 for(int k:tree[owner[src]])push(k,1,-1);
 int end=-1;
 while(!q.empty()&&--limit>0){
 auto [k,g,f]=q.top();q.pop();
 if(cell[k].g!=g)continue;
 bool via=!vi[k%L]||vi[k%L]==n;
 if(plane?via:dest[k]==id){end=k;break;}
 int diff=k-cell[k].prev;
 for(int i=0;i<8;i++)push(k+dirs[i],g+(i%2?15:10)+((k<L&&i%4==0)||(k>=L&&i%4==2)?3:0)+(diff==dirs[i]||g==1?0:22),k);
 if(via&&!plane)push(k<L?k+L:k-L,g+410,k);
 }
 auto addvia=[&](int p){
 p%=L;fprintf(out,"%d 2 %d %d 0 0\n",n,p%W,p/W);
 for(int d:st10)mark(vi[p+d],-1);
 for(int d:st7){mark(cell[p+d].obs,n);mark(cell[p+d+L].obs,n);}
 };
 if(end!=-1){
 if(plane)addvia(end);
 else{
 auto &t=tree[owner[tgt]];
 int o=owner[src];
 t.insert(t.end(),tree[o].begin(),tree[o].end());
 for(int i:groups[n])if(owner[i]==o)owner[i]=owner[tgt];
 }
 int last=end;
 for(int k=end;k!=-1;){
 if(!plane)tree[owner[tgt]].push_back(k);for(int d:st4)mark(cell[k+d].obs,n);
 for(int d:st7)mark(vi[k%L+d],n);
 int p=cell[k].prev;
 if(p==-1)break;
 if(abs(k-p)==L){addvia(k);last=p;}
 else if(p-cell[p].prev!=k-p){
 fprintf(out,"%d %d %d %d %d %d\n",n,k/L,last%W,last%L/W,p%W,p%L/W);last=p;}
 k=p;}
 }
 for(int k:touched)cell[k].g=0;return end!=-1;
}
int main(){
 init();
 for(int i=0;i<pads.size();i++){
 P p=pads[i];owner[i]=i;
 if(p.l&1)tree[i].push_back(p.pos());if(p.l&2)tree[i].push_back(p.pos()+L);}
 out=fopen("res2","w");
 int cnt=0,ok=0;vector<Edge> fail;
 for(auto e:edges){if(run(e,250000))ok++;else fail.push_back(e);
 if(++cnt%100==0){printf("%d %d %.2f\n",cnt,ok,clock()*.001);fflush(stdout);fflush(out);}}
 printf("stage %d/%d %.2f\n",ok,cnt,clock()*.001);fflush(stdout);fflush(out);
 for(auto e:fail)if(run(e,1500000))ok++;else printf("failed %d %d %d %d\n",pads[e.i].n,e.i,e.j,e.d);
 printf("done %d/%d %.2f\n",ok,cnt,clock()*.001);fclose(out);
}
