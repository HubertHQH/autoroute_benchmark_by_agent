#define LIB
#include "local.cpp"
void clean(Job&t){
 Path b;map<int,int>seen;
 for(int u:t.p){
 if(seen.count(u)){
 int a=seen[u];
 while(b.size()>a+1){seen.erase(b.back());b.pop_back();}
 }else{seen[u]=b.size();b.push_back(u);}
 }
 if(!b.size())return;
 t.p=move(b);
}
int which[N];
map<int,vector<int>>groups;
pair<int,Path> reach(int n){
 vector<int>vis;priority_queue<Node>q;
 auto add=[&](int v,int u,int c){
 if(!valid(v,2)||occ[v].cnt)return;
 State &s=dista[v];
 if(s.c&&s.c<=c)return;
 if(!s.c)vis.push_back(v);
 s={c,u};q.push({c,v,c});
 };
 for(int a:groups[n])add(a,-1,1);
 int best=100000000;
 Path p;
 while(!q.empty()&&vis.size()<600000){
 auto [w,u,c]=q.top();q.pop();
 if(dista[u].c!=c)continue;
 if(which[u]&&which[u]!=n){
 best=c;
 for(int v=u;v>=0;v=dista[v].prev)p.push_back(v);
 break;
 }
 int x=u%S,l=u/S;
 int d=dista[u].prev>=0?u-dista[u].prev:0;
 for(int i=0;i<8;i++){
 int v=u+mv[i];
 add(v,u,c+10+4*(i%2)+(d&&d!=mv[i]?24:0)+((l==1||l==4)?0:2));
 }
 if((!via[x]||via[x]==2)&&(!nearVia[x]||ownVia[x])&&!occ[N+x].cnt)
 for(int k=0;k<L;k++)if(k!=l)add(x+k*S,u,c+(ownVia[x]?5:295+105*vip[x]));
 }
 for(int u:vis)dista[u].c=0;
 return {best,p};
}
int main(int argc,char**argv){
 setup();masks();readall(argv[1],true);
 for(auto&t:T)clean(t);
 if(argc>3){
 ifstream data("grouplist");
 int n,m;double x,y;
 while(data>>n>>x>>y>>m){
 n++;
 int p=idx(x,y);
 for(int l=0;l<L;l++)if(m==3||(l==0&&m==1)||(l==5&&m==2)||m==l+4){int u=p+l*S;which[u]=n;groups[n].push_back(u);}
 }
 cerr<<"groups "<<groups.size()<<endl;
 unnet(2);
 int fail=0;
 while(groups.size()>1){
 int a=-1,b=-1,best=99999999;Path v;
 for(auto &g:groups)if(g.first!=1){
 auto [c,p]=reach(g.first);
 if(c<best){a=g.first;b=which[p.front()];v=move(p);best=c;}
 }
 if(v.empty())break;
 if(a==1)swap(a,b);
 for(int u:groups[a]){which[u]=b;groups[b].push_back(u);}
 groups.erase(a);
 for(int u:v){which[u]=b;groups[b].push_back(u);}
 T.push_back({2,0,0,v});mine(T.back(),1);
 cerr<<a<<" to "<<b<<" cost "<<best<<" pts "<<v.size()<<endl;
 }
 for(auto &g:groups)if(g.first!=1){
 int p=g.second.front();cerr<<"stranded "<<g.first<<" "<<X(p)<<" "<<Y(p)<<endl;
 }
 }
 dump(argv[2]);
}
