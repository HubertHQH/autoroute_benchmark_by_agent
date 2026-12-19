#define PATCH
#include "patch.cpp"
int groupId[V];
int bridge(int n,const vector<vector<int>>&G,Route&z){
 pq.reset();touched.clear();
 auto push=[&](int p,int g,int from){
 if(cost[p]&&cost[p]<=g)return;
 if(!cost[p])touched.push_back(p);
 cost[p]=g;pre[p]=from;pq.push({g,g,p});
 };
 for(int i=1;i<G.size();i++)for(int p:G[i])groupId[p]=i;
 for(int p:G[0])if(ok(obs[p],n))push(p,1,-1);
 int end=-1,idx=0,limit=1500000;
 while(!pq.empty()&&limit-->0){
 auto [f,g,p]=pq.top();pq.pop();if(g!=cost[p])continue;
 cost[p]=-1;
 if(groupId[p]){end=p;idx=groupId[p];break;}
 for(int k=0;k<8;k++){
 int q=p+dirs[k];if(!ok(obs[q],n)||collision(q,n))continue;
 push(q,g+(k<4?10:14)+(pre[p]>=0&&p-pre[p]!=dirs[k]?22:0),p);}
 if(vc(p%S,n)<10000000)for(int k=0;k<(n==2?5:4);k++)if(k!=p/S)push(p%S+k*S,g+500,p);
 }
 for(int p:touched)cost[p]=0;
 for(auto&v:G)for(int p:v)groupId[p]=0;
 cerr<<"end "<<end<<" "<<idx<<" visited "<<touched.size()<<endl;if(!idx)return 0;
 for(int p=end;p>=0;p=pre[p])z.line.push_back(p);
 z.a=z.line.front();z.b=z.line.back();
 z.holes=holesOf(z.line);
 return holeOK(z.holes)?idx:0;
}
#ifndef BRIDGE
int main(int argc,char**argv){
 start();restore(argv[1]);
 penalty=1000000;hscale=0;
 ifstream in("groups");int n,c;
 while(in>>n>>c){
 vector<vector<int>> G(c);
 for(auto&v:G){int size;in>>size;v.resize(size);for(auto&p:v)in>>p;}
 sort(G.begin(),G.end(),[](auto&a,auto&b){return a.size()<b.size();});
 while(G.size()>1){
 Route r(int(R.size()),n,0,0,0);
 int i=bridge(n,G,r);if(!i){cerr<<"Cannot bridge "<<n<<" remaining "<<G.size()<<endl;G.erase(G.begin());continue;}
 cerr<<"linked "<<n<<" length "<<r.line.size()<<" vias "<<r.holes.size()<<" layer "<<r.a/S<<" to "<<r.b/S<<endl;
 G[0].insert(G[0].end(),G[i].begin(),G[i].end());G.erase(G.begin()+i);
 G[0].insert(G[0].end(),r.line.begin(),r.line.end());
 R.push_back(r);paint(r,1);
 }}
 writefile(argv[2]);
}
#endif
