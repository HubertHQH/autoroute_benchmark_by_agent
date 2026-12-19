#define SHARED
#include "smooth.cpp"
struct Node{int n,gr,p,m;};
vector<Node> endpts;
int par[3000];
int root(int p){return par[p]==p?p:par[p]=root(par[p]);}
struct Bridge{
 int d,i,j;
 bool operator<(const Bridge&o)const{return d<o.d;}
};
vector<Bridge> pairs;
int main(int argc,char**argv){
  setup();load(argv[1]);
 for(int ii=3;ii<argc;ii++){
   ifstream file(argv[ii]);string line;
   while(getline(file,line)){
     int n,i,j,p;stringstream st(line);
     if(!(st>>n>>i>>j))continue;
     Edge e{i,j};
     while(st>>p)e.path.push_back(p);
     paint(nets[n],-1);nets[n].edges.push_back(e);place(nets[n]);
   }
 }
 int n,g,l;double a,b;
 ifstream f("groups.txt");
 while(f>>n>>g>>a>>b>>l){
  int p=id(round((a-X)*R),round((b-Y)*R));
  if(l==8)for(int k=0;k<Z;k++)endpts.push_back({n,g,p+k*S,k});
  else endpts.push_back({n,g,p+l*S,l});
  par[g]=g;
 }
 for(int i=0;i<endpts.size();i++)for(int j=0;j<i;j++){
  auto&t=endpts[i],&u=endpts[j];
  if(t.n!=u.n||t.gr==u.gr)continue;
  pairs.push_back({dist(t.p,u.p)+(t.m!=u.m?650:0),i,j});
 }
 sort(pairs.begin(),pairs.end());
 viaFee=610;weight=15;limited=true;
 ofstream out(string(argv[2])+".bridge");
 for(int pass=0;pass<3;pass++){
  set<pair<int,int>> skip;
  for(auto [d,i,j]:pairs){
   Node A=endpts[i],B=endpts[j];
   if(root(A.gr)==root(B.gr))continue;
   if(pass==0&&d>1100)break;
   if(pass==1&&d>3000)break;
   if(skip.count({A.p,B.p}))continue;
   int k=A.n;
   auto&t=nets[k];
   pads[temp1].p=A.p;pads[temp2].p=B.p;
   Edge e{temp1,temp2};
   paint(t,-1);
   for(auto&u:t.edges)for(int p:u.path)if(p>=V)own(p);
   bool ok=search(t,e,pass==0?4500:pass==1?15000:55000,true);
   if(ok){
    mergevias(t,e.path);tighten(t,e.path);
    int cost=scorepath(e.path);
    if((cost<1700||pass>0)&&(cost<4800||pass>1)&&viaok(e.path)){
     par[root(A.gr)]=root(B.gr);
     cerr<<k<<" "<<A.gr<<" "<<B.gr<<" at "<<xx(A.p)<<" "<<yy(A.p)<<" to "<<xx(B.p)<<" "<<yy(B.p)<<" score "<<cost<<endl;
     t.edges.push_back(e);
     out<<k<<" -1 -1";for(int p:e.path)out<<" "<<p;out<<"\n";out.flush();
    }
   }
   clearown();paint(t,1);
  }
 }
 cerr<<"done "<<clock()<<endl;
}


