s=open('fast.cpp').read()
s=s.replace('struct Item',r'''
#include <random>
#include <ctime>
int hist[2*N],vh[N],cnt[2*N],vc[N],used[N],pen=20;
struct Trace{int i,j;vector<int> path;};
vector<Trace> routes[150];
vector<int> tc, tv, vv;
template<typename F>void each(vector<int>&path,F f){
 int l=-10000000;
 for(int p:path){
  f(p,0);
  if(abs(p-l)==N)f(p%N,1);
  l=p;
 }
}
void change(int n,int delta){
 for(auto &e:routes[n])each(e.path,[&](int p,int via){
  if(!via){
   for(int d:tc)cnt[p+d]+=delta;
   for(int d:tv)vc[p%N+d]+=delta;
  }else{
   for(int d:tv)cnt[p+d]+=delta,cnt[p+d+N]+=delta;
   for(int d:vv)vc[p+d]+=delta;
  }
 });
}
int conflicts(int n,bool add){
 int res=0;
 for(auto &e:routes[n])each(e.path,[&](int p,int via){
  if(via&&vc[p]){
   res+=4;
   if(add)for(int d:tv)vh[p+d]+=12;
  }
  if(!via&&cnt[p]){
   res++;
   if(add){
    hist[p]+=5;
    for(int d:tc)hist[p+d]+=2;
   }
  }
 });
 return res;
}
struct Item''')
s=s.replace('11*max(u,v)+4*min','13*max(u,v)+5*min').replace('if(!g[q]||g[q]>c)push','c+=hist[q]+(cnt[q]?pen:0);if(!g[q]||g[q]>c)push')
s=s.replace('if(!block(vg[p%N],n)&&!block(m[q],n)&&(!g[q]||g[q]>it.c+600))\n    push(q,it.c+600,p);','''int w=it.c+480+vh[p%N]+(vc[p%N]?pen*8:0);
  if(!used[p%N]&&!block(vg[p%N],n)&&!block(m[q],n)&&(!g[q]||g[q]>w))push(q,w,p);''')
s=s.replace('ofstream out("routes");','ofstream out;').replace('paint({n,xx(p),yy(p),w,w,w*.5,Z(p),.2},1);','').replace('paint({n,xx(p),yy(p),.6,.6,.3,2,.2},2);','')
s=s[:s.index('  int t=(n==8')]+r'''
  routes[n].push_back({i,j});
 }
 for(int x=-9;x<=9;x++)for(int y=-9;y<=9;y++){
  int r=x*x+y*y,d=x+W*y;
  if(r<16)tc.push_back(d);
  if(r<36)tv.push_back(d);
  if(r<64)vv.push_back(d);
 }
 vector<int> ns;
 vector<int> parts[150],orig[800];int roots[800];
 for(int i=0;i<np;i++){
  parts[a[i].net].push_back(i);
  orig[i]=blobs[i];roots[i]=root[i];
 }
 for(int n=2;n<104;n++)if(routes[n].size())ns.push_back(n);
 mt19937 rng(17);
 for(int r=0;r<100;r++){
  shuffle(ns.begin(),ns.end(),rng);int failed=0;
  pen=24+r*10;
  for(int n:ns){
   change(n,-1);
   if(r&&!conflicts(n,false)){
    bool done=true;for(auto&e:routes[n])if(e.path.empty())done=false;
    if(done){change(n,1);continue;}
   }
   for(int i:parts[n]){root[i]=roots[i];blobs[i]=orig[i];}
   for(auto &e:routes[n]){
    int u=findr(e.i),v=findr(e.j);
    if(blobs[u].size()<blobs[v].size())swap(u,v);
    e.path=search(u,v,0,800000);
    if(e.path.empty()){failed++;cerr<<"miss"<<n<<" ";continue;}
    each(e.path,[&](int p,int via){if(via)for(int d:tv)used[p+d]=1;});
    mergep(u,v);blobs[u].insert(blobs[u].end(),e.path.begin(),e.path.end());
   }
   for(auto&e:routes[n])each(e.path,[&](int p,int via){if(via)for(int d:tv)used[p+d]=0;});
   change(n,1);
  }
  int bad=0,tot=0;
  cerr<<r<<" "<<double(clock())/CLOCKS_PER_SEC<<" ";
  for(int n:ns){
   change(n,-1);int v=conflicts(n,true);change(n,1);
   if(v){bad++;tot+=v;if(r>1)cerr<<n<<":"<<v<<" ";}
  }
  cerr<<"bad="<<bad<<", tot="<<tot<<"\n";
  if(!bad||r%5==4){
   out.open("neg"+to_string(r));
   vector<int> removed;
   for(int n:ns){
    change(n,-1);
    if(conflicts(n,false)){removed.push_back(n);continue;}
    change(n,1);
    for(auto &e:routes[n])if(!e.path.empty())emit(e.path,n,0);
   }
   for(int n:removed)change(n,1);
   out.close();
   if(!bad&&!failed)break;
  }
 }
}
'''
open("neg.cpp","w").write(s)
