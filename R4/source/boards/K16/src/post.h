#define main negotiate
#include "v5.cpp"
#undef main
#include <set>
#include <cassert>
int own[N],endAt[N];
string prefix;
void loadpath(string name){
 init();ifstream ck(name+".paths");
 for(auto&t:T){
 int n,i,j,k;ck>>n>>i>>j>>k;assert(i==t.i&&j==t.j&&n==t.n);
 t.path.resize(k); for(int&p:t.path)ck>>p;
 apply(t,1);
 }
}
void writeall(string name){
 ofstream out(name),ck(name+".paths"),zn(name+".plane");
 out<<ifstream("usb").rdbuf();
 out<<"192 0 170.975 124.875 171.9 124.875 .18\n192 3 171.9 124.875 171.9 124.875\n";
 for(auto&t:T){
 ck<<t.n<<" "<<t.i<<" "<<t.j<<" "<<t.path.size();for(int p:t.path)ck<<" "<<p;ck<<'\n';
 output(t,out);
 }
}
int delta[]={1,-1,W,-W,W+1,W-1,1-W,-1-W};
bool isvia(int a,int b){return a%S==b%S&&a!=b;}
int vias(vector<int>&path){
 int v=0;for(int i=1;i<path.size();i++)v+=isvia(path[i-1],path[i]);return v;
}
void ground(){
 vector<int> loc;int n=192;
 for(int i:bynet[n]){
 auto&t=T[i];apply(t,-1,false);
 if(vias(t.path))loc.push_back(i);
 }
 vector<int> dist(N),owner(N,-1),locked(T.size());
 for(int i:loc){
 int d=0,p=-1;
 for(int u:T[i].path){
 if(p!=-1&&!isvia(p,u))d+=p%W!=u%W&&Y(p)!=Y(u)?14:10;
 if(owner[u]==-1||dist[u]>d)dist[u]=d,owner[u]=i;
 p=u;
 }
 }
 int cnt=0;
 sort(loc.begin(),loc.end(),[](int a,int b){return T[a].path.size()>T[b].path.size();});
 for(int i:loc){
 if(locked[i])continue;
 auto&t=T[i];int p=P[t.i].pt();
 if(P[t.i].ref.rfind("J2.",0)==0)continue;
 priority_queue<Node>q;vector<int>touched;
 auto add=[&](int a,int d,int from){
 if(g[a]&&g[a]<=d)return;
 if(!g[a])touched.push_back(a);
 g[a]=d;pa[a]=from;q.push({d,d,a});
 };
 add(p,1,-1);int best=1000000,goal=-1,target=-1;
 int limit=P[t.i].ref[0]=='U'?220:275;
 while(!q.empty()){
 auto [f,d,u]=q.top();q.pop();if(d!=g[u])continue;
 if(d>=limit||d>=best)break;
 int j=owner[u];
 if(anchor[u]){goal=u;target=-1;break;}
 if(j>=0&&j!=i&&vias(T[j].path)&&d+dist[u]<best){
 goal=u;target=j;best=d+dist[u];
 }
 for(int e:delta){
 int v=u+e;
 if((tr[v]&&tr[v]!=n)||occ[v])continue;
 add(v,d+((abs(e)==W||abs(e)==1)?10:14)+(pa[u]!=-1&&u-pa[u]!=e?17:0),u);
 }
 }
 for(int u:touched)g[u]=0;
 if(goal<0||(target>=0&&best>=limit))continue;
 if(target>=0)locked[target]=1;
 for(int u:t.path)if(owner[u]==i)owner[u]=-1;
 t.path.clear();for(int u=goal;u!=-1;u=pa[u])t.path.push_back(u);
 cnt++;
 }
 for(int i:bynet[n])apply(T[i],1,false);
 cout<<"ground saves "<<cnt<<endl;
}
int groundmain(int argc,char** argv){
 loadpath("e56");ground();writeall("g0");return 0;
}
