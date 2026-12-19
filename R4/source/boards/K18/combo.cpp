#define main family_main
#include "merge.cpp"
#undef main
const int K=1000,sa=998,tb=999,INF=10000000;
struct Flow{
 int cap[K][K],height[K],cur[K];
 vi adj[K];
 void reset(){for(int i=0;i<K;i++){for(int j:adj[i])cap[i][j]=0;adj[i].clear();}}
 void link(int a,int b,int c){
  if(!cap[a][b]&&!cap[b][a]){adj[a].push_back(b);adj[b].push_back(a);}
  cap[a][b]+=c;
 }
 bool reach(){
  fill(height,height+K,-1);height[sa]=0;
  vi q={sa};
  for(int i=0;i<q.size();i++){
   int a=q[i];
   for(int b:adj[a])if(cap[a][b]&&height[b]<0)height[b]=height[a]+1,q.push_back(b);
  }
  return height[tb]>=0;
 }
 int dfs(int a,int flow){
  if(a==tb)return flow;
  for(int &i=cur[a];i<adj[a].size();i++){
   int b=adj[a][i];if(!cap[a][b]||height[b]!=height[a]+1)continue;
   int d=dfs(b,min(flow,cap[a][b]));if(d){cap[a][b]-=d;cap[b][a]+=d;return d;}
  }
  return 0;
 }
 void solve(){while(reach()){fill(cur,cur+K,0);while(dfs(sa,INF));}}
} flow;
int vprice=1020,unit=24;
int score(int n,const Wire&w){
 int f=(critical(n)||n>=22&&n<=38||n>=192&&n<=197)?14:10;
 return int(w.vias.size())*vprice+int(w.paths.size())*unit+w.len*f/10;
}
bool hit(const Wire &w){
 for(int a:w.pts)if(rock[a])return true;
 for(int c:w.vias)if(rock[V+c])return true;
 return false;
}
using Solution=map<int,Wire>;
void combine(Solution &one,Solution &two){
 flow.reset();
 for(auto& [n,w]:one){
  int delta=score(n,two[n])-score(n,w);
  if(delta>0)flow.link(sa,n,delta);else if(delta<0)flow.link(n,tb,-delta);
  w.pin(1);
  for(auto &[m,b]:two)if(n!=m&&hit(b))flow.link(n,m,INF);
  w.pin(-1);
 }
 flow.solve();int changes=0;
 for(auto&[n,w]:one)if(flow.height[n]<0){w=two[n];changes++;}
 int s=0,v=0,len=0,count=0;
 for(auto &[n,w]:one)s+=score(n,w),v+=w.vias.size(),len+=w.len,count+=w.paths.size();
 diary<<"replaced "<<changes<<" signals "<<v<<" vias "<<len/100.0<<" len "<<count<<" seg merit "<<s<<endl;
}
void logscore(){
 int v=0,len=0,count=0;
 for(auto &[n,w]:wires)for(auto &p:w.paths){
  int d=0;
  for(int i=1;i<p.size();i++){int e=p[i]-p[i-1];if(e!=d)count++;d=e;}
 }
 for(auto &[n,w]:wires)v+=w.vias.size(),len+=w.len;
 cout<<prefix<<" vias "<<v<<" len "<<len/100.<<" segments "<<count<<" time "<<clock()<<endl;
}
int main(int argc,char **argv){
 init();addfixed();
 auto fixed=wires;
 prefix=argv[1];diary.open(prefix+".log");vprice=atoi(argv[2]);unit=atoi(argv[3]);
 vector<Solution> sols;
 for(int i=4;i<argc;i++){
  wires.clear();importFile(argv[i]);
  for(auto it=wires.begin();it!=wires.end();){
   int n=it->first;if(locked.count(n)||planes[n])it=wires.erase(it);else it++;
  }
  if(i>4&&wires.size()!=sols[0].size()){cout<<"incorrect "<<argv[i]<<endl;return 1;}
  sols.push_back(wires);
 }
 Solution one=sols[0];
 for(int j=0;j<2;j++)for(auto& two:sols)combine(one,two);
 wires=fixed;
 for(auto &[n,w]:one){
  if(w.conflicts(0))return 2;
  w.block(1);wires[n]=w;
 }
 hard=false;bend=23;planeCost=355;
 vi pn={5,459,66,460,465,602,224,273,641,463,461}, todo=pn;
 for(iter=0;iter<42;iter++){
  penalty=min(440,62+iter*11);
  if(iter)shuffle(todo.begin(),todo.end(),rng);
  for(int n:todo){
   auto&w=wires[n];w.block(-1);
   if(iter&&w.fails==0&&!w.conflicts(0)){w.block(1);continue;}
   Wire v=route(n,iter%2);
   if(v.fails){cout<<"unreachable "<<n<<endl;return 10;}
   w=move(v);w.block(1);
  }
  todo.clear();
  for(auto &[n,w]:wires)if(!locked.count(n)){
   w.block(-1);if(w.conflicts(22+iter))todo.push_back(n);w.block(1);
  }
  diary<<"repair "<<iter<<" "<<todo.size()<<endl;
  if(todo.empty())break;
 }
 if(!todo.empty())return 5;
 save("seed");
 hard=true;bend=21;planeCost=50000;
 for(int n:{5,459,66,460,465,602,224,273,641,463,461}){
  price=1960;
  if(n==224||n==463||n==465)price=610;
  if(n==5)price=price*11/10;
  wires[n].block(-1);Forest forest;Wire next;
  if(!forest.run(n,next)){
   diary<<"no forest "<<n<<endl;next=wires[n];
   if(next.fails){cout<<"blocked at "<<n<<endl;return 3;}
  }
  wires[n]=move(next);wires[n].block(1);
 }
 logscore();save("ok");return 0;
}
