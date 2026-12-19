#define OPT
#include "opt.cpp"
int targets[V];
bool connect(Route &r,vector<int>&a,vector<int>&b,int bound,int lim){
 pq.reset();touched.clear();
 const int n=r.n;
 auto push=[&](int p,int g,int from){
 if(g>=bound||cost[p]&&cost[p]<=g)return;
 if(!cost[p])touched.push_back(p);
 cost[p]=g;pre[p]=from;pq.push({g,g,p});
 };
 for(int p:b)targets[p]=1;
 for(int p:a)push(p,1,-1);
 int end=-1;
 while(!pq.empty()&&lim-->0){
 auto [f,g,p]=pq.top();pq.pop();if(g!=cost[p])continue;
 cost[p]=-1;
 if(targets[p]){end=p;break;}
 for(int k=0;k<8;k++){
 int q=p+dirs[k];if(!ok(obs[q],n)||collision(q,n))continue;
 push(q,g+(k<4?10:14)+(p/S==4?4:0)+(pre[p]>=0?corner(p-pre[p],q-p):0),p);}
 if(g+viaCost<bound&&vc(p%S,n)<10000000)
 for(int k=0;k<layerCount;k++)if(k!=p/S)push(p%S+k*S,g+viaCost+(k==4?400:0),p);
 }
 for(int p:touched)cost[p]=0;
 for(int p:b)targets[p]=0;
 if(end<0)return false;
 for(int p=end;p>=0;p=pre[p])r.line.push_back(p);
 r.holes=holesOf(r.line);
 return holeOK(r.holes);
}
void extend(vector<int>&x,const Route&r){
 for(int p:r.line)x.push_back(p);
 for(int h:r.holes)for(int k=0;k<5;k++)x.push_back(h+k*S);
}
int main(int argc,char**argv){
 start();restore(argv[1]);hscale=0;penalty=500000;
 map<int,vector<int>> nets;
 for(auto&r:R)if(r.n>2&&r.n!=4&&r.n!=422&&r.n!=423&&r.n!=414)nets[r.n].push_back(r.id);
 int saves=0,q=0;
 for(auto &[n,edges]:nets){
 if(edges.size()<2)continue;
 map<int,vector<int>> comp;map<int,int> id;
 for(int i:edges){
 auto&r=R[i];
 comp[r.a]={r.a};comp[r.b]={r.b};id[r.a]=r.a;id[r.b]=r.b;
 }
 viaCost=atoi(argv[3]);
 for(int i:edges){
 auto&r=R[i];int a=id[r.a],b=id[r.b];
 if(a==b)continue;
 if(comp[a].size()>comp[b].size())swap(a,b);
 if(comp[a].size()+comp[b].size()>2){
 auto t=r;paint(r,-1);
 layerCount=any_of(r.line.begin(),r.line.end(),[](int p){return p/S==4;})?5:4;
 Route z(i,n,r.a,r.b,r.d);
 if(connect(z,comp[a],comp[b],quality(t)+int(t.holes.size())*viaCost,350000)){
 int save=int(t.holes.size())-int(z.holes.size()),dq=quality(t)-quality(z);
 if(save>=0&&save*viaCost+dq>0&&z.line.size()<1.25*t.line.size()+15){
 saves+=save;q+=dq;r=z;
 }}
 paint(r,1);
 }
 extend(comp[b],r);
 comp[b].insert(comp[b].end(),comp[a].begin(),comp[a].end());
 for(auto&kv:id)if(kv.second==a)kv.second=b;
 }
 }
 cerr<<"saved "<<saves<<" Q "<<q<<" time "<<clock()/1000.<<endl;
 writefile(argv[2]);
}
