s=open("bi5.cpp").read()
a=s.index("ofstream out")
b=s.index("struct Node")
s=s[:a]+'''
#include <random>
#include <cassert>
#include <set>
#include <iomanip>
using Path=vector<int>;
struct Entry{int idx,link;};
int head[N+S],seen[N+S],iter;
float hist[N+S];
vector<Entry> heap(1);
int freehead;
vector<int> tt,tv,vv,hard;
void templates(){
 for(int y=-11;y<=11;y++)for(int x=-11;x<=11;x++){
  int k=x*x+y*y,d=y*W+x;
  if(k<25)tt.push_back(d);
  if(k<58)tv.push_back(d);
  if(k<111)vv.push_back(d);
  if(k<65)hard.push_back(d);
 }
}
struct Result{Path path,vias;vector<int> mask;};
Result res[2000];int net[2000],hits[2000],id;
void mask(Result &r){
 ++iter;r.mask.clear();
 auto put=[&](int p){if(seen[p]!=iter)seen[p]=iter,r.mask.push_back(p);};
 for(int v:r.vias){
  for(int k:hard)put(N+v+k);
  for(int k:vv)put(N+v+k);
  for(int l=0;l<L;l++)for(int k:tv)put(v+l*S+k);
 }
 for(int i:r.path){
   for(int k:tt)put(i+k);
   for(int k:tv)put(N+i%S+k);
 }
}
void place(int t){
 for(int i:res[t].mask){
  int h=freehead;
  if(!h){h=heap.size();heap.push_back({t,head[i]});}
  else{freehead=heap[h].link;heap[h]={t,head[i]};}
  head[i]=h;
 }
}
void remove_edge(int t){
 for(int i:res[t].mask){
   int *p=head+i;
   while(heap[*p].idx!=t){assert(*p);p=&heap[*p].link;}
   int h=*p;*p=heap[h].link;heap[h].link=freehead;freehead=h;
 }
}
inline bool samehole(int j,int p){
 for(int v:res[j].vias){int dx=p%W-v%W,dy=p/W-v/W;if(dx*dx+dy*dy<65)return true;}return false;
}
inline bool block(int i,int n){
 for(int h=head[i];h;h=heap[h].link){
  int j=heap[h].idx;
  if(net[j]!=n||(i>=N&&samehole(j,i-N)))return true;
 }
 return false;
}
vector<int> conflicts(Result &r,int n,bool charge){
 vector<int> ids;
 auto collect=[&](int i){
 bool any=false;
 for(int h=head[i];h;h=heap[h].link){
  int j=heap[h].idx;
  if(net[j]!=n||(i>=N&&samehole(j,i-N))){
   if(find(ids.begin(),ids.end(),j)==ids.end())ids.push_back(j);
   any=true;
  }
 }
 if(any&&charge){
  if(i<N){for(int y=-2;y<=2;y++)for(int x=-2;x<=2;x++)hist[i+y*W+x]+=4;}
  else {for(int k:tt)hist[i+k]+=100;}
 }
 };
 for(int i:r.path)collect(i);
 for(int i:r.vias)collect(N+i);
 return ids;
}
void dump(string file){
 ofstream out(file);
 for(int t=1;t<=id;t++){
 auto&r=res[t];auto&p=r.path;
 for(int i:r.vias)out<<net[t]<<" v "<<X(i)<<" "<<Y(i)<<"\\n";
 for(int i=0,j;i+1<p.size();i=j){
   j=i+1;int a=p[i],step=p[j]-a;
   if(p[j]/S!=a/S)continue;
   while(j+1<p.size()&&p[j+1]-p[j]==step)j++;
   int b=p[j];out<<net[t]<<" "<<a/S<<" "<<X(a)<<" "<<Y(a)<<" "<<X(b)<<" "<<Y(b)<<"\\n";
 }
 }
 ofstream state(file+".state");
 for(int t=1;t<=id;t++){
 state<<t<<" "<<res[t].path.size();
 for(int i:res[t].path)state<<" "<<i;state<<" "<<res[t].vias.size();
 for(int i:res[t].vias)state<<" "<<i;state<<"\\n";}
}
'''+s[b:]
s=s[:s.index("bool route")]+open("search.h").read()
open("nego.cpp","w").write(s)

