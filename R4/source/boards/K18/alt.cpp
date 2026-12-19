#include "base.h"
#include <random>
#include <set>
#include <numeric>
#include <limits>
#include <array>
using vi=vector<int>;
const int V=M*L;
int dirs[]={1,W+1,W,W-1,-1,-W-1,-W,-W+1};
struct Cell{short count=0;short hist=0;};
Cell occ[N+M];
bool ownVia[M];
int iter,penalty,viaCost=400,bend=22,planeCost=150,hs=12,hh=5;
int limit=350000;
bool hard=false;
int work=0;
mt19937 rng(235);
vi offT,offV,offVV,offOwn;
#include "areas.h"
void init(){
 readpads();loadplanes();
 for(int i=-6;i<=6;i++)for(int j=-6;j<=6;j++){
  int d=i*i+j*j,q=i+j*W;
  if(d<=5)offT.push_back(q);
  if(d<16)offV.push_back(q);
  if(d<34)offVV.push_back(q);
  if(d<25)offOwn.push_back(q);
 }
}
struct Item{int f,g,c;bool operator<(const Item&b)const{return f!=b.f?f>b.f:g<b.g;}};
struct Wire{
 vector<vi> paths;
 vi pts,vias;
 int loss=0;int fails=0,conf=0,bends=0,len=0;
 void block(int delta){
  for(int a:pts){
   for(int i:offT)occ[a+i].count+=delta;
   int b=V+a%M;
   for(int i:offV)occ[b+i].count+=delta;
  }
  for(int c:vias){
   for(int i:offVV)occ[V+c+i].count+=delta;
   for(int l=0;l<L;l++)for(int i:offV)occ[c+l*M+i].count+=delta;
  }
 }
 void addvia(int c){
  vias.push_back(c);
  for(int l=0;l<L;l++)goal[c+l*M]=1;
  for(int i:offOwn)ownVia[c+i]=true;
 }
 void clearGoals(){
  for(int c:vias){
   for(int l=0;l<L;l++)goal[c+l*M]=0;
   for(int i:offOwn)ownVia[c+i]=false;
  }
  for(int a:pts)goal[a]=0;
 }
 int conflicts(int inc){
  conf=0;
  auto test=[&](int c){
   if(occ[c].count){
    conf++;
    if(inc){
     int f=c>=V?inc*5:inc;
     occ[c].hist=min(30000,int(occ[c].hist)+f);
     for(int i:dirs)occ[c+i].hist=min(30000,int(occ[c+i].hist)+f/5);
    }
   }
  };
  for(int a:pts)test(a);
  for(int c:vias)test(V+c);
  return conf;
 }
 void emit(ofstream&out,int n)const{
  for(int c:vias)out<<n<<" -1 "<<fx(c)<<" "<<fy(c)<<"\n";
  for(const vi &path:paths){
   for(int i=1;i<path.size();){
    int a=path[i-1],b=path[i++];
    if(a/M!=b/M)continue;
    int dir=b-a;
    while(i<path.size()&&path[i]-b==dir)b=path[i++];
    out<<n<<" "<<a/M<<" "<<fx(a)<<" "<<fy(a)<<" "<<fx(b)<<" "<<fy(b)<<" 0.1\n";
   }
  }
 }
};
map<int,Wire> wires;
bool critical(int n){
 return n==6||n==7||n>=44&&n<=51||n>=68&&n<=71||n>=332&&n<=353||n>=393&&n<=396||n>=488&&n<=500||n>=519&&n<=527||n>=648&&n<=651||n>=663&&n<=670;
}
int closest(int a,int b){
 int dx=abs(xx(a)-xx(b)),dy=abs(yy(a)-yy(b));
 return 10*max(dx,dy)+4*min(dx,dy);
}
void search(Wire &w,Pad t,bool plane){
 int n=t.n;priority_queue<Item> heap;
 vi visited;
 int vc=viaCost+(critical(n)?50:0);if(!hard&&iter>12)vc=max(450,vc-9*(iter-12));
 auto add=[&](int a,int b,int g){
  if(obs[b]&&obs[b]!=n||dista[b]&&dista[b]<=g)return;
  if(occ[b].count){if(hard)return;g+=penalty;}
  if(!hard)g+=occ[b].hist;
  if(dista[b]&&dista[b]<=g)return;
  if(!dista[b])visited.push_back(b);
  dista[b]=g;prevv[b]=a;
  int dx=abs(xx(b)-xx(t.c)),dy=abs(yy(b)-yy(t.c));
  int h=plane?0:(hs*max(dx,dy)+hh*min(dx,dy)+(b/M!=t.l&&!t.drill?vc:0));
  heap.push({g+h,g,b});
 };
 if(plane)add(-1,t.c+t.l*M,1);
 else{
  for(int a:w.pts)add(-1,a,1);
  for(int c:w.vias)for(int l=0;l<L;l++)add(-1,c+l*M,1);
 }
 int end=-1,best=10000000;bool usevia=false;
 while(!heap.empty()&&visited.size()<(plane?160000:limit)){
  Item e=heap.top();heap.pop();
  int a=e.c,c=a%M;
  if(dista[a]!=e.g)continue;
  if(e.g>=best)break;
  if(plane&&goal[a]){
   int d=goal[a]-1;
   int extra=d/7;
   if(t.r[0]=='C'||t.r[0]=='U'||t.r[0]=='I')extra=d/3+max(0,d-260);
   else if(t.r=="J9")extra=d/5+max(0,d-360);
   if(e.g+extra<best){end=a;usevia=false;best=e.g+extra;}
   continue;
  }
  if(!plane&&c==t.c&&(t.drill||a/M==t.l)){end=a;usevia=false;break;}
  if((!vo[c]||vo[c]==n)&&!ownVia[c]&&(!hard||!occ[V+c].count)){
   int extra=hard?0:occ[V+c].hist+(occ[V+c].count?penalty*6:0);
   if(plane){
    int pc=planeCost; if(!hard&&iter>2)pc+=min(150,10*iter);
    if(t.r=="U3"||t.r[0]=='C')pc=pc*88/100;
    if(n==463||n==465||n==224)pc=min(pc,290);
    if(n==5&&t.r.substr(0,2)=="IC")pc=min(pc,190);
    if(n==5&&t.r=="J9"&&t.x>155&&t.x<173)pc=110;
    if(t.r[0]=='R'&&n==459)pc+=150;
    int cost=e.g+pc+extra;
    if(cost<best&&planeHere(n,c))end=a,best=cost,usevia=true;
   }else for(int l=0;l<L;l++)if(a/M!=l)add(a,c+l*M,e.g+vc+extra);
  }
  int old=prevv[a],od=old<0||a/M!=old/M?0:a-old;
  for(int i=0;i<8;i++){
   int dir=dirs[i],b=a+dir;
   if(dista[b]&&dista[b]<=e.g+10||obs[b]&&obs[b]!=n)continue;
   int cost=(i%2?14:10)+(od&&dir!=od?bend:0);
   if(od&&dir!=od&&((xx(a)-xx(old))*(xx(b)-xx(a))+(yy(a)-yy(old))*(yy(b)-yy(a))<=0))cost+=45;
   add(a,b,e.g+cost);
  }
 }
 work+=int(visited.size());
 for(int a:visited)dista[a]=0;
 if(end<0){w.fails++;if(iter<2)cout<<"failed "<<n<<" "<<t.r<<" "<<t.num<<endl;return;}
 vi path;
 int last=0; int avail=usevia?1:goal[end];
 for(int a=end;a>=0;a=prevv[a]){
  path.push_back(a);w.pts.push_back(a);goal[a]=plane?avail:1;
  int b=prevv[a];if(b<0)break;
  if(b/M!=a/M){w.addvia(a%M);last=0;}
  else{
   if(last&&last!=b-a)w.bends++;
   last=b-a;int step=(abs(last)==1||abs(last)==W)?10:14;w.len+=step;avail+=step;
  }
 }
 if(usevia)w.addvia(end%M);
 if(plane){
  bool sens=t.r[0]=='U'||t.r[0]=='C'||t.r[0]=='I';
  w.loss+=avail/(sens?5:15)+max(0,avail-(sens?350:560))*(sens?2:1);
 }
 w.paths.push_back(move(path));
}
Wire route(int n,int order){
 auto &v=pads[n];
 Wire w;
 vi idx(v.size());iota(idx.begin(),idx.end(),0);
 auto seedpad=[&](Pad &p){for(int l=0;l<L;l++)if(l==p.l||p.drill){w.pts.push_back(p.c+l*M);goal[p.c+l*M]=1;}};
 bool plane=planes[n];
 if(order==1)reverse(idx.begin(),idx.end());else if(order>1)shuffle(idx.begin(),idx.end(),rng);
 if(plane){
  for(auto &p:v)if(p.drill)seedpad(p);
  if(order<=1||order==3) {
    vector<int> density(v.size());
    for(int i:idx)for(int j:idx)if(i!=j){
     int d=closest(v[i].c,v[j].c);
     density[i]+=max(0,280-d)*(v[i].l!=v[j].l?2:1);
    }
    stable_sort(idx.begin(),idx.end(),[&](int i,int j){return density[i]>density[j];});
   }
   for(int i:idx)if(!v[i].drill)search(w,v[i],true);
 }else{
  seedpad(v[idx[0]]);
  for(int k=1;k<v.size();k++){
   int best=1e9,m=k;
   for(int j=k;j<v.size();j++){
    auto &t=v[idx[j]];
    for(int a:w.pts){
     int d=closest(a,t.c)+(a/M==t.l||t.drill?0:viaCost/2);
     if(d<best)best=d,m=j;
    }
   }
   swap(idx[k],idx[m]);
   auto &t=v[idx[k]];
   search(w,t,false);
   if(t.drill)seedpad(t);
  }
 }
 w.clearGoals();
 return w;
}
string prefix="a";
ofstream diary;
void save(string name){
 ofstream out(prefix+name+".txt");out<<fixed<<setprecision(6);
 for(auto &it:wires)it.second.emit(out,it.first);
}
vi nets;
void stats(string msg){
 int vias=0,fail=0,b=0,len=0,c=0;
 for(auto &it:wires){auto &w=it.second;vias+=w.vias.size();fail+=w.fails;b+=w.bends;len+=w.len;c+=w.conf;}
 cout<<msg<<" vias "<<vias<<" failed "<<fail<<" conflicts "<<c<<" len "<<len/100.<<" bends "<<b<<" time "<<clock()<<" work "<<work<<endl;
 diary<<msg<<" vias "<<vias<<" failed "<<fail<<" conflicts "<<c<<" len "<<len/100.<<" bends "<<b<<" time "<<clock()<<" work "<<work<<endl;
 work=0;
}
void importFile(string path){
 ifstream f(path);string line;
 while(getline(f,line)){
  istringstream ss(line);int n,l;double x,y,r,s;
  ss>>n>>l>>x>>y;
  Wire&w=wires[n];int c=cell(x,y);
  if(l<0){w.vias.push_back(c);continue;}
  ss>>r>>s;
  int b=cell(r,s)+l*M,a=c+l*M;
  int k=max(abs(xx(b)-xx(a)),abs(yy(b)-yy(a)));
  int i=(b-a)/k;
  vi path;
  for(int j=0;j<=k;j++){path.push_back(a+i*j);w.pts.push_back(a+i*j);}
  w.paths.push_back(path);
  w.len+=closest(a,b);
 }
}
int quality(Wire&w,int n){
 int b=0,sharp=0;
 for(auto &path:w.paths){
  for(int k=2;k<path.size();k++){
   int a=path[k-2],c=path[k-1],d=path[k];
   if(c-a==d-c||a/M!=c/M||d/M!=c/M)continue;
   b++;
   if((xx(c)-xx(a))*(xx(d)-xx(c))+(yy(c)-yy(a))*(yy(d)-yy(c))<=0)sharp++;
  }
 }
 int price=planes[n]?720:(critical(n)?650:910);
 return w.len+w.loss+int(w.vias.size())*price+max(0,int(w.paths.size())+b-1)*31+sharp*50;
}

set<int> locked;
void addfixed(){
 importFile("fixed.txt");
 for(auto &[n,w]:wires){
  locked.insert(n);
  for(int a:w.pts){
   int c=a%M;
   int r=n==42?10:7;
   for(int i=-r;i<=r;i++)for(int j=-r;j<=r;j++){
    int q=i+j*W,d=i*i+j*j;
    if(n==42){
     bool trunk=fy(a)>115.3&&fx(a)>116.9;
     if(d<(trunk?40:12))obs[a+q]=-1;
     if(d<(trunk?75:30))vo[c+q]=-1;
    }else if(n==625||n==628){
     if(d<14)obs[a+q]=-1;
     if(d<30)vo[c+q]=-1;
    }else if(d<=7)obs[a+q]=-1;
    if(d<16)vo[c+q]=-1;
   }
  }
  for(int c:w.vias){
   for(int i:offV)for(int l=0;l<L;l++)obs[c+i+l*M]=-1;
   for(int i:offVV)vo[c+i]=-1;
  }
 }
}
void polish(){
 hard=true;limit=140000;
 for(int k=0;k<3;k++){
  shuffle(nets.begin(),nets.end(),rng);
  hs=k<1?11:10;hh=4;bend=k<3?28:38;
  viaCost=k<2?900:620;planeCost=k%2?475:510;
  for(int n:nets){
   Wire &w=wires[n];
   w.block(-1);
   Wire v=route(n,k<2||pads[n].size()==2?k%2:2);
   if(!v.fails&&quality(v,n)<quality(w,n))w=move(v);
   w.block(1);
  }
  stats(to_string(k));save("opt"+to_string(k));
 }
}
int main(int argc,char **argv){
 if(argc>1)prefix=argv[1];if(argc>2)viaCost=atoi(argv[2]);if(argc>3)planeCost=atoi(argv[3]);
 if(argc>4)rng.seed(atoi(argv[4]));
 diary.open(prefix+".log");init();addfixed();
 for(auto &it:pads)if(it.second.size()>=2&&!locked.count(it.first))nets.push_back(it.first);
 vi todo=nets;
 for(iter=0;iter<90;iter++){
  penalty=min(650,25+iter*9);
  if(iter||argc>4)shuffle(todo.begin(),todo.end(),rng);
  if(!iter)stable_sort(todo.begin(),todo.end(),[](int a,int b){return (planes[a]!=0)<(planes[b]!=0);});
  for(int n:todo){
   Wire &w=wires[n];w.block(-1);
   if(iter&&w.fails==0&&w.conf&&w.conflicts(0)==0){w.block(1);continue;}
   Wire next=route(n,iter%2);
   if(next.fails&&iter&&w.fails==0){}else w=move(next);
   w.block(1);
  }
  todo.clear();
  for(int n:nets){
   Wire &w=wires[n];
   w.block(-1);
   if(w.conflicts(19+iter/2)||w.fails){todo.push_back(n);diary<<" "<<n<<"("<<w.conf<<","<<w.fails<<")";}
   w.block(1);
  }
  diary<<endl;
  stats(to_string(iter)+" remain "+to_string(todo.size()));
  if(todo.empty()){save("full");polish();break;}
   if(iter%30==29)save("i"+to_string(iter));
 }
}
