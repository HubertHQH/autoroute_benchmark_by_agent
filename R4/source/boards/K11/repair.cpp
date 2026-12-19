#include "router.h"
using Path=vector<int>;
struct Job{
 int n,a,b;Path path,cover;
 bool lock=false;
};
vector<Job> J;
map<pair<int,int>,int> idx;
int getJob(int n,int a,int b){
 if(idx.count({a,b}))return idx[{a,b}];
 int i=J.size();
 J.push_back({n,a,b});return idx[{a,b}]=i;
}
struct Link{int j,next;};
vector<Link> nodes={{-1,0}};
int head[3*A],freelist=0;
short hist[3*A];
int tmp[3*A];
vector<int> disks[3];
void stamp(int i){
 Job &j=J[i];
 j.cover.clear();
 auto touch=[&](int q,bool v){
  if(!tmp[q])j.cover.push_back(q);
  tmp[q]=max(tmp[q],1+(int)v);
 };
 for(int q:j.path){
  int z=q/A,u=q%A;
  if(z==2){
   for(int d:disks[1]){touch(u+d,false);touch(u+A+d,false);}
   for(int d:disks[2])touch(q+d,true);
  }else{
   for(int d:disks[0])touch(q+d,false);
   for(int d:disks[1])touch(u+2*A+d,false);
  }
 }
 for(int q:j.cover){
  int k=freelist;
  if(!k){k=nodes.size();nodes.emplace_back();}
  else freelist=nodes[k].next;
  nodes[k]={i+(tmp[q]==2?10000:0),head[q]};head[q]=k;
  tmp[q]=0;
 }
}
void eraseJob(int i){
 for(int q:J[i].cover){
  int *p=&head[q];
  while(*p&&nodes[*p].j%10000!=i)p=&nodes[*p].next;
  int k=*p;assert(k);*p=nodes[k].next;
  nodes[k].next=freelist;freelist=k;
 }
 J[i].cover.clear();
}
int sign(int v){return (v>0)-(v<0);}
void load(const char* name){
 for(int y=-16;y<=16;y++)for(int x=-16;x<=16;x++){
  double r=hypot(x,y)/S;
  for(int k=0;k<3;k++)if(r<.1524+(k==2?V:R)+(k==0?R:V)+.001)
   disks[k].push_back(x+W*y);
 }
 ifstream f(name);
 int n,z,a,b;double x,y,u,v,w;
 while(f>>n>>x>>y>>z>>u>>v>>w>>a>>b){
  int i=getJob(n,a,b);Job &j=J[i];
  int q=id(x,y)+z*A;
  if(b<0||n==28){
   j.lock=true;
   int e=z==2?q:id(u,v)+z*A;
   int d=sign(X(e)-X(q))+W*sign(Y(e)-Y(q));
   for(;;q+=d){
    add(::x(q),::y(q),z,n,0,0,w/2,.1524,z==2?.3302:0,false);
    if(q==e)break;
   }
   continue;
  }
  if(z==2){j.path.push_back(q);continue;}
  if(!j.path.empty()&&j.path.back()==q)j.path.pop_back();
  int t=id(u,v)+z*A;
  int d=sign(X(t)-X(q))+W*sign(Y(t)-Y(q));
  assert((abs(X(t)-X(q))==abs(Y(t)-Y(q)))||(X(t)==X(q))||(Y(t)==Y(q)));
  for(;;q+=d){
   j.path.push_back(q);
   if(q==t)break;
  }
 }
 for(int i=0;i<J.size();i++)if(!J[i].lock)stamp(i);
}
string fixedLines(const char *name){
 ifstream f(name);
 string s,l;
 while(getline(f,l)){
  istringstream st(l);int n,z,a,b;double x,y,u,v,w;
  if(st>>n>>x>>y>>z>>u>>v>>w>>a>>b)
   if(b<0||n==28)s+=l+'\n';
 }
 return s;
}
string staticLines;
void save(string name){
 ofstream f(name);f<<staticLines;
 for(auto &j:J)if(!j.lock){
  auto &p=j.path;
  for(int k=0;k<p.size();){
   int q=p[k],z=q/A;
   if(z==2){
    f<<j.n<<" "<<x(q)<<" "<<y(q)<<" 2 0 0 "<<2*V<<" "<<j.a<<" "<<j.b<<"\n";
    k++;continue;
   }
   if(k+1==p.size()||p[k+1]/A!=z){k++;continue;}
   int d=p[k+1]-q;
   while(k+1<p.size()&&p[k+1]-p[k]==d&&p[k+1]/A==z)k++;
   f<<j.n<<" "<<x(q)<<" "<<y(q)<<" "<<z<<" "<<x(p[k])<<" "<<y(p[k])<<" "<<2*R<<" "<<j.a<<" "<<j.b<<"\n";
  }
 }
}
bool clash(int q,int n){
 for(int k=head[q];k;k=nodes[k].next){
  int j=nodes[k].j;
  if(j>=10000||J[j].n!=n)return true;
 }
 return false;
}
int G[2*A],pre[2*A];
int delta[]={1,1+W,W,W-1,-1,-W-1,-W,1-W};
constexpr int MAXF=120000;
struct Node{int q,g;};
vector<Node> buckets[MAXF];
vector<int> visited;
struct Params{int penalty=50,via=800,bend=40,hw=12,lim=700000,history=1;};
int expanded;
Path search(int i,bool reverse,Params p){
 auto &j=J[i];int n=j.n;
 Pad s=P[reverse?j.b:j.a],t=P[reverse?j.a:j.b];
 int lo=MAXF,hi=-1;
 visited.clear();
 int tx=X(t.i),ty=Y(t.i);
 auto push=[&](int q,int g,int parent){
  if(G[q]&&G[q]<=g)return;
  int a=abs(X(q)-tx),b=abs(Y(q)-ty);
  int f=g+(max(a,b)*10+min(a,b)*4)*p.hw/10;
  if(t.z!=2&&t.z!=q/A)f+=p.via;
  if(f>=MAXF)return;
  if(!G[q])visited.push_back(q);
  G[q]=g;pre[q]=parent;
  buckets[f].push_back({q,g});lo=min(lo,f);hi=max(hi,f);
 };
 for(int z=0;z<2;z++)if(s.z==z||s.z==2){
  int q=s.i+A*z;
  if(!bad(block[q],n))push(q,1,-1);
 }
 int finish=-1;expanded=0;
 while(lo<=hi&&expanded<p.lim){
  if(buckets[lo].empty()){lo++;continue;}
  auto [q,g]=buckets[lo].back();buckets[lo].pop_back();
  if(G[q]!=g)continue;G[q]=-1;
  expanded++;
  int u=q%A,z=q/A;
  if(u==t.i&&(t.z==2||t.z==z)){finish=q;break;}
  int prev=pre[q]<0?0:q-pre[q];
  for(int k=0;k<8;k++){
   int d=delta[k],r=q+d;
   int cost=g+(k%2?14:10);
   if(G[r]&&G[r]<=cost||bad(block[r],n))continue;
   if(prev&&abs(prev)!=A&&prev!=d){
    cost+=p.bend;
    if((X(q)-X(pre[q]))*(X(r)-X(q))+(Y(q)-Y(pre[q]))*(Y(r)-Y(q))<=0)cost+=p.bend*2;
   }
   if(head[r]&&clash(r,n)){
    if(p.penalty<0)continue;
    cost+=p.penalty*(k%2?14:10)/10;
   }
   cost+=p.history*hist[r];push(r,cost,q);
  }
  int v=u+2*A,r=u+(1-z)*A;
  if(!bad(block[v],n)&&(!G[r]||G[r]>g+p.via)){
   int cost=g+p.via+hist[v]*p.history;
   if(head[v]&&clash(v,n)){
    if(p.penalty<0)continue;
    cost+=p.penalty*16;
   }
   push(r,cost,q);
  }
 }
 for(int q:visited)G[q]=0;
 for(int k=lo;k<=hi;k++)buckets[k].clear();
 Path path;
 for(int q=finish;q!=-1;q=pre[q]){
  path.push_back(q);
  if(pre[q]>=0&&abs(pre[q]-q)==A)path.push_back(q%A+2*A);
 }
 return path;
}
vector<int> conflicts(int rise=0,bool verbose=false){
 vector<int> jobs;
 for(int i=0;i<J.size();i++){
  Job &j=J[i];if(j.lock)continue;
  vector<int> bads;
  int count=0;
  for(int q:j.path){
   if(bad(block[q],j.n)){
    if(verbose&&count==0)cerr<<"illegal "<<j.n<<" "<<x(q)<<" "<<y(q)<<" "<<q/A<<endl;
    count++;
   }
   for(int k=head[q];k;k=nodes[k].next){
    int w=nodes[k].j,h=w%10000;
    if(h==i||(J[h].n==j.n&&w<10000))continue;
    if(find(bads.begin(),bads.end(),h)==bads.end())bads.push_back(h);
    if(rise){
     int r=q>=2*A?10:4,weight=q>=2*A?rise*6:rise;
     for(int dx=-r;dx<=r;dx++)for(int dy=-r;dy<=r;dy++){
      int a=q+dx+dy*W;
      int cost=weight*(r*r+1-dx*dx-dy*dy)/(r*r+1);
      if(cost>0)hist[a]=min(16000,hist[a]+cost);
     }
    }
   }
  }
  if(!bads.empty()||count||j.path.empty()){
   if(verbose){
    cerr<<j.n<<"("<<j.a<<","<<j.b<<"):";
    for(int h:bads)cerr<<J[h].n<<",";
    cerr<<" ";
   }
   jobs.push_back(i);
  }
 }
 return jobs;
}
double spent(){return double(clock())/CLOCKS_PER_SEC;}
int main(int argc,char**argv){
 init();load(argv[1]);staticLines=fixedLines(argv[1]);
 int seed=argc>3?atoi(argv[3]):1;
 mt19937 rng(seed);
 vector<int> jobs=conflicts(0,true);
 cerr<<"initial "<<jobs.size()<<"\n";
 ifstream miss("missing.txt");int n,a,b;
 while(miss>>n>>a>>b)jobs.push_back(getJob(n,a,b));
 for(int r=0;r<60;r++){
  Params p;
  p.penalty=26+r*6;p.bend=35;p.via=730;
  shuffle(jobs.begin(),jobs.end(),rng);
  int effort=0;
  for(int i:jobs){
   auto &j=J[i];
   eraseJob(i);
   bool rev=r>0&&rng()%2;
   p.hw=12+rng()%3;
   Path t=search(i,rev,p);effort+=expanded;
   if(t.empty()){
    p.hw=14;p.lim=2100000;
    t=search(i,!rev,p);effort+=expanded;
    if(t.empty())cerr<<"failed "<<j.n<<"!";
   }
   if(!t.empty())j.path=move(t);
   stamp(i);
  }
  cerr<<"\n"<<spent()<<" round "<<r<<" expanded "<<effort<<" ";
  jobs=conflicts(4+r/4,true);
  cerr<<" remaining "<<jobs.size()<<endl;
  if(jobs.empty()){save(argv[2]);return 0;}
 }
 save("remainder.txt");
}
