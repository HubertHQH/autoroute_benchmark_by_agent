#include <set>
#include <map>
#include <functional>
#include <cstdlib>
#include <utility>
#include <unordered_map>
vi readpath(istringstream&ln){
 double x,y;int l;vi p;
 while(ln>>x>>y>>l){
 int i=idx(x,y)+N*l;
 if(p.size()&&L(p.back())==l){
 int j=p.back(),dx=X(i)-X(j),dy=Y(i)-Y(j);
 assert(!dx||!dy||abs(dx)==abs(dy));
 int d=(dx>0)-(dx<0)+W*((dy>0)-(dy<0));
 for(j+=d;j!=i;j+=d)p.push_back(j);
 }else if(p.size()){assert(p.back()%N==i%N);}
 p.push_back(i);
 }
 return p;
}
void load(string file){
 ifstream in(file);assert(in.good());
 string line;int count=0;
 while(getline(in,line)){
 istringstream ln(line);int n,a,b;if(!(ln>>n>>a>>b))continue;
 bool found=false;
 if(a<0){group[n].push_back(tasks.size());tasks.push_back(Task{n,a,b,0.});extraId=min(extraId,b);}
 for(int k:group[n]){
 auto&t=tasks[k];if(t.a==a&&t.b==b){
 t.path=readpath(ln);
 assert(t.path.size());
 build(t);paint(t,1);count++;
 found=true;break;
 }
 }
 if(!found)cout<<"unknown "<<line<<endl;
 }
 cout<<"Loaded "<<count<<endl;
}
int intersects(Task&t){
 bool r=rs(t.n);int count=0;
 for(int i:t.path)count+=occ(i,r);
 for(int j:t.via)count+=9*occ(j+V,r);
 return count;
}
struct Graph{
 vector<set<int>> nb;
 Graph():nb(tasks.size()){

 unordered_multimap<int,int> ids;
 for(int i=0;i<tasks.size();i++){
 auto&t=tasks[i];
 for(int j:t.path)ids.emplace(j,i);
 for(int j:t.via)ids.emplace(j+V,i);
 }
 ofstream o(label+".edges");
 for(int i=0;i<tasks.size();i++){
 auto&t=tasks[i];
 if(!t.conflict)continue;
 auto add=[&](int j,bool rsOnly){
 auto [a,b]=ids.equal_range(j);
 for(;a!=b;a++){
 int k=a->second;
 auto&u=tasks[k];if(k<=i||t.n==u.n||rsOnly&&!rs(u.n))continue;
 if(nb[i].insert(k).second){
 nb[k].insert(i);
 o<<i<<" "<<k<<" "<<t.n<<" "<<u.n<<" "<<(t.a<0?to_string(t.a):P[t.a].ref)<<"-"<<(t.b<0?to_string(t.b):P[t.b].ref)<<" "<<(u.a<0?to_string(u.a):P[u.a].ref)<<"-"<<(u.b<0?to_string(u.b):P[u.b].ref)<<" "<<xx(j)<<" "<<yy(j)<<" "<<L(j)<<endl;
 }
 }
 };
 for(int j:t.occ)add(j,false);
 for(int j:t.ext)add(j,true);
 }
 }
 void remove(int i){for(int j:nb[i])nb[j].erase(i);nb[i].clear();}
};
void simplify(){
 vi order;
 check(false);
 for(int k=0;k<tasks.size();k++)if(tasks[k].conflict)order.push_back(k);
 sort(order.begin(),order.end(),[](int a,int b){return tasks[a].path.size()<tasks[b].path.size();});
 for(int k:order){
 auto&t=tasks[k];
 paintnet(t.n,-1);
 if(intersects(t)||!t.path.size()){
 if(!route(t,false,119,100000,true))route(t,true,136,120000,true);
 }
 paintnet(t.n,1);
 }
 check(false);
}
void clean(){
 simplify();
 ofstream pending(label+".failed");
 Graph g;
 vi order;
 while(true){
 int k=-1;double best=0;
 for(int i=0;i<tasks.size();i++){
 auto&t=tasks[i];
 if(g.nb[i].empty())continue;
 double s=g.nb[i].size()+(group[t.n].size()>1?.26:0)+min(.15,.0004*t.path.size())+(rng()%150)*.001;
 if(s>best)k=i,best=s;
 }
 if(k<0)break;
 auto&t=tasks[k];g.remove(k);order.push_back(k);
 paint(t,-1);t.path.clear();build(t);
 }
 for(int k:order){
 auto&t=tasks[k];paintnet(t.n,-1);
 if(!route(t,false,120,260000,true)&&!route(t,true,147,200000,true))
 pending<<t.n<<" "<<(t.a<0?to_string(t.a):P[t.a].ref)<<" "<<(t.b<0?to_string(t.b):P[t.b].ref)<<endl;
 paintnet(t.n,1);
 }
 check(false);
 output(label+".txt",true);
}
