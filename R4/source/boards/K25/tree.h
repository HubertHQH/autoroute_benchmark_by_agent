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
