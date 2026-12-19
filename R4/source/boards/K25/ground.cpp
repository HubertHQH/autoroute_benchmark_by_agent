#define OPT
#include "opt.cpp"
#include <set>
struct Option{int h,d;vector<int> path;};
int Htype[S],padClass[V],join[V];
vector<int> ground;
vector<Option> cand[2500];
void options(int id){
 int p=R[id].a;
 int maxd=2000;
 pq.reset();touched.clear();
 auto push=[&](int p,int g,int from){
 if(cost[p]&&cost[p]<=g)return;
 if(!cost[p])touched.push_back(p);
 cost[p]=g;pre[p]=from;
 pq.push({g,g,p});
 };
 push(p,1,-1);
 while(!pq.empty()){
 auto [f,g,u]=pq.top();pq.pop();if(g!=cost[u])continue;
 if(g>maxd)break;
 cost[u]=-1;
 if(Htype[u%S]){
 vector<int> path;for(int x=u;x>=0;x=pre[x])path.push_back(x);
 cand[id].push_back({u%S,g,path});
 int k=padClass[p],extra=k==1?142:k==2?115:260;
 maxd=min(maxd,g+extra);
 }
 for(int k=0;k<8;k++){
 int q=u+dirs[k];
 if(!ok(obs[q],1)||collision(q,1))continue;
 push(q,g+(k<4?10:14)+(pre[u]>=0&&u-pre[u]!=dirs[k]?18:0),u);}
 }
 for(int x:touched)cost[x]=0;
}
int main(int argc,char**argv){
 start();restore(argv[1]);
 ifstream c("classes");int p,t;
 while(c>>p>>t)padClass[p]=t;
 set<int> left;
 for(auto&r:R)if(r.n==1){
 ground.push_back(r.id);for(int h:r.holes)Htype[h]=1,left.insert(h);
 clearPath(r);}
 for(int i:ground){
 options(i);
 if(cand[i].empty()){cerr<<"fail pad "<<i<<endl;return 1;}
 }
 map<int,vector<int>> selected;
 while(true){
 int best=-1,value=0;
 map<int,int> loss;
 selected.clear();
 for(int i:ground){
 auto&v=cand[i];int h=-1,d=0,alt=10000;
 for(auto&o:v)if(Htype[o.h]){
 if(h==-1)h=o.h,d=o.d;
 else {alt=o.d;break;}
 }
 selected[h].push_back(i);loss[h]+=alt-d;
 }
 for(int h:left)if(loss[h]<atoi(argv[3])&&(best==-1||loss[h]<value))best=h,value=loss[h];
 if(best==-1)break;
 Htype[best]=0;left.erase(best);
 }
 int maxcnt=0;
 for(auto&[h,ids]:selected){
 bool first=true;
 for(int i:ids){
 auto&r=R[i];
 auto&v=cand[i];for(auto&o:v)if(o.h==h){r.line=o.path;break;}
 if(first)r.holes.push_back(h),first=false;
 // stop at a previously routed branch
 for(int j=int(r.line.size())-1;j>0;j--)if(join[r.line[j]]==h){
 r.line.erase(r.line.begin(),r.line.begin()+j);break;}
 for(int k:r.line)join[k]=h;
 paint(r,1);
 }
 maxcnt=max(maxcnt,int(ids.size()));
 }
 cerr<<"vias "<<left.size()<<" max "<<maxcnt<<endl;
 writefile(argv[2]);
}
