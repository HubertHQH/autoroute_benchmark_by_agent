#include "tree.h"
int dsu[V];
int root(int x){return dsu[x]==x?x:(dsu[x]=root(dsu[x]));}
int main(int argc,char**argv){
 start();restore(argv[1]);hscale=0;penalty=5000000;
 map<int,vector<int>> nets;
 for(auto&r:R)if(r.n>2&&r.n!=4&&r.n!=422&&r.n!=423)nets[r.n].push_back(r.id);
 int saves=0,q=0;
 for(auto&[n,edges]:nets){
 if(edges.size()<2)continue;
 viaCost=atoi(argv[3]);int before=saves;
 stable_sort(edges.begin(),edges.end(),[](int a,int b){return R[a].holes.size()>R[b].holes.size();});
 for(int i:edges){
 auto&r=R[i];
 if(r.line.size()<2||r.holes.empty()&&r.line.size()<120)continue;
 vector<vector<int>> all;
 for(int j:edges)if(j!=i&&!R[j].line.empty()){
 all.emplace_back();extend(all.back(),R[j]);
 for(int p:all.back())dsu[p]=p;
 }
 for(int p:pads[n])dsu[p]=p;
 for(auto&v:all){
 int k=root(v.front());
 for(int x:v)dsu[root(x)]=k;
 }
 map<int,vector<int>> comp;
 for(int p:pads[n])comp[root(p)].push_back(p);
 for(auto&v:all){int k=root(v.front());if(comp.count(k))comp[k].insert(comp[k].end(),v.begin(),v.end());}
 if(comp.size()>2)continue;
 auto t=r;paint(r,-1);
 if(comp.size()==1){saves+=int(r.holes.size());q+=quality(r);r.line.clear();r.holes.clear();continue;}
 auto&a=comp.begin()->second;auto&b=comp.rbegin()->second;
 if(a.size()>b.size())swap(a,b);
 layerCount=any_of(r.line.begin(),r.line.end(),[](int p){return p/S==4;})?5:4;
 Route z(i,n,r.a,r.b,r.d);
 if(connect(z,a,b,quality(t)+int(t.holes.size())*viaCost,480000)){
 int save=int(t.holes.size())-int(z.holes.size()),dq=quality(t)-quality(z);
 if(save>=0&&save*viaCost+dq>0&&z.line.size()<1.20*t.line.size()+20){
 saves+=save;q+=dq;r=z;
 }}
 paint(r,1);
 }
 if(saves>before)cerr<<n<<" vias "<<before-saves<<" t="<<clock()/1000.<<endl;
 }
 cerr<<"saved "<<saves<<" Q "<<q<<" time "<<clock()/1000.<<endl;
 writefile(argv[2]);
}
