#define main unused
#include "resume.cpp"
#undef main
int group[S];
vector<int> nodes;
void flood(int n,int l){
 auto &net=nets[n];
 for(auto&e:net.edges){stamp(e,-1);for(int i:e.path)if(i>=V)nodes.push_back(i-V);}
 sort(nodes.begin(),nodes.end());nodes.erase(unique(nodes.begin(),nodes.end()),nodes.end());
 int id=0;
 for(int i:nodes){
 int q=i+S*l;
 if(!group[i]){
 vector<int>fr={i};group[i]=++id;
 for(int j=0;j<fr.size();j++)for(int o:d){
 int x=fr[j]+o;
 int u=x+S*l;
 if(!group[x]&&(!t[u]||t[u]==n)&&!cell[u].cnt&&plane(n,x)){
 group[x]=id;fr.push_back(x);
 }}
 cout<<"Group "<<id<<" area "<<fr.size()/400.<<endl;
 }
 cout<<X(i)<<" "<<Y(i)<<" "<<group[i]<<endl;
 }
}
struct E{int cost,i;bool operator<(const E&b)const{return cost>b.cost;}};
int target[S];int ds[V],par[V];
void bridge(int n,int source,int dst,string file){
 priority_queue<E>q;
 for(int i:nodes){
 target[i]=group[i];
 if(group[i]==source)for(int k=0;k<L;k++){
 int j=i+k*S;
 q.push({1,j});ds[j]=1;par[j]=-1;
 }}
 vector<int>way;
 while(!q.empty()){
 auto [c,i]=q.top();q.pop();if(ds[i]!=c)continue;
 if(target[i%S]==dst){
 cout<<"bridge "<<c<<" end "<<X(i)<<" "<<Y(i)<<" layer "<<i/S<<endl;
 while(i!=-1){way.push_back(i);i=par[i];}
 break;}
 for(int h=0;h<8;h++){
 int j=i+d[h];if(t[j]&&t[j]!=n||cell[j].cnt)continue;
 int cc=c+(h%2?14:10)+(par[i]!=-1&&i-par[i]!=d[h]?35:0);
 if(!ds[j]||ds[j]>cc){ds[j]=cc;par[j]=i;q.push({cc,j});}
 }}
 if(way.empty())return;
 ofstream fo(file,ios::app);set<int>used;
 Edge e{0,0,way};exportEdge(fo,n,e,used);
}
int main(int argc,char**argv){
 init();masks();prepare();loadSnap(argv[1]);
 int n=atoi(argv[2]);flood(n,atoi(argv[3]));
 if(argc>6)bridge(n,atoi(argv[4]),atoi(argv[5]),argv[6]);
}
