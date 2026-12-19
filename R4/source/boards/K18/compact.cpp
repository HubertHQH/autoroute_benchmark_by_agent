#include "work.h"
using Link=pair<int,int>;
struct List {vector<Link> data;};
List sites[M];
int banned[M],profit[M];
bool chosen[M],root[M],touched[M];
int price,scale=100;
struct Terminal{
 vector<Link> opts;int base=1000000,cur=0,who=-1;
 bool sensitive;
};
struct Forest{
 vector<Terminal> terms;
 vi loc,active,through;
 int n;
 int cost(int d,const Pad&p){
  if(p.r[0]=='R'||p.r[0]=='Q'||p.r.substr(0,2)=="TP")return int(d*.68+max(0,d-580)*1.4);
  bool hot=(p.r=="U3"||p.r=="U6"||p.r=="U1"||p.r=="U4"||p.r=="IC2"||p.r=="U13"||p.r[0]=='C');
  if(p.r=="D11"||p.r=="Q12"||p.r=="IC2")return d+max(0,d-120)*10;
  if(p.r=="J9"&&p.x>154&&p.x<174&&n==5)return d+max(0,d-145)*6;
  int threshold=hot?200:(p.r=="J9"?325:280);
  return d+max(0,d-threshold)*(hot?2:1)+max(0,d-threshold-140)*(hot?9:4);
 }
 bool options(Pad &p){
  int id=int(terms.size());terms.emplace_back();Terminal&t=terms.back();
  priority_queue<Item> q;
  vi used;
  int first=200000;
  auto add=[&](int a,int b,int d){
   if(dista[b]&&dista[b]<=d||occ[b].count||obs[b]&&obs[b]!=n)return;
   if(!dista[b])used.push_back(b);
   dista[b]=d;prevv[b]=a;q.push({d,d,b});
  };
  add(-1,p.c+p.l*M,1);
  while(!q.empty()){
   Item e=q.top();q.pop();int a=e.c,c=a%M;
   if(e.g!=dista[a])continue;
   if(e.g>max(810,first+165)||e.g>1850)break;
   int d=cost(e.g,p);
   if(root[c]){t.base=min(t.base,d);first=min(first,e.g);}
   if((!vo[c]||vo[c]==n)&&!occ[V+c].count&&planeHere(n,c)){
    first=min(first,e.g);
    if(d<=max(2400,cost(first,p)+220)){
     if(sites[c].data.empty())loc.push_back(c);
     sites[c].data.push_back({id,d});
     t.opts.push_back({c,d});
    }
   }
   for(int j=0;j<8;j++){
    int dir=dirs[j],b=a+dir;
    if(dista[b]&&dista[b]<=e.g+10)continue;
    add(a,b,e.g+(j%2?14:10)+(prevv[a]>=0&&dir!=a-prevv[a]?13:0));
   }
  }
  for(int a:used)dista[a]=0;
  return !t.opts.empty()||t.base<1000000;
 }
 void toggle(int c,int delta){
  chosen[c]=(delta>0);
  for(int d:offOwn)banned[c+d]+=delta;
 }
 void update(){
  for(auto &t:terms){t.cur=t.base;t.who=-1;}
  for(int c:active)if(c>=0&&chosen[c])for(auto [i,v]:sites[c].data)if(v<terms[i].cur){terms[i].cur=v;terms[i].who=c;}
 }
 int benefit(int c){
  int benefit=0;
  for(auto [i,d]:sites[c].data)benefit+=max(0,terms[i].cur-d);
  return benefit;
 }
 bool select(){
  update();
  // Start with a greedy cover of all terminals.
  priority_queue<pair<int,int>> pq;
  for(int c:loc){
   int score=0;
   for(auto [i,d]:sites[c].data)if(terms[i].cur>900000)score+=max(10,970-d);
   if(score)pq.push({score,c});
  }
  while(!pq.empty()){
   auto [p,c]=pq.top();pq.pop();
   if(banned[c])continue;
   int b=0;
   for(auto [i,d]:sites[c].data)if(terms[i].cur>900000)b+=max(10,970-d);
   if(!b)continue;
   if(b<p){pq.push({b,c});continue;}
   active.push_back(c);toggle(c,1);
   for(auto [i,d]:sites[c].data)terms[i].cur=min(terms[i].cur,d);
  }
  for(auto&t:terms)if(t.cur>=900000)return false;
  for(int round=0;round<10;round++){
   bool improve=false;
   update();
   // If an additional via can cut several long returns, insert it first.
   priority_queue<pair<int,int>> more;
   for(int c:loc)if(!banned[c]){
    int b=benefit(c);
    if(b>price)more.push({b,c});
   }
   while(!more.empty()){
    auto [b,c]=more.top();more.pop();
    if(banned[c])continue;
    int v=benefit(c);
    if(v<=price)continue;
    if(v<b){more.push({v,c});continue;}
    active.push_back(c);toggle(c,1);
    for(auto [i,d]:sites[c].data)terms[i].cur=min(terms[i].cur,d);
    improve=true;
   }
   shuffle(active.begin(),active.end(),rng);
   for(int &c:active){
    int was=c;
    toggle(was,-1);update();
    vi candidates;
    for(auto [i,d]:sites[was].data)if(terms[i].cur>=d){
     for(auto [a,e]:terms[i].opts)if(!touched[a]&&!banned[a]&&terms[i].cur>e){
       touched[a]=true;candidates.push_back(a);
     }
    }
    int value=benefit(was);
    for(int a:candidates){
     touched[a]=false;
     int v=benefit(a);
     if(v>value)value=v,c=a;
    }
    if(value<price)c=-1;
    else toggle(c,1);
    if(c!=was)improve=true;
   }
   active.erase(remove(active.begin(),active.end(),-1),active.end());
   if(!improve||round>=4){
    update();
    struct Merge {int a,b,c,g;};
    vector<Merge> merges;
    for(int i=0;i<int(active.size());i++){
     int a=active[i];
     for(int j=0;j<i;j++){
      int b=active[j];
      if(closest(a,b)>1020)continue;
      toggle(a,-1);toggle(b,-1);update();
      int prev=benefit(a);
      for(auto [k,d]:sites[b].data){
       int v=terms[k].cur;
       if(d>=v)continue;
       for(auto [z,u]:sites[a].data)if(z==k)v=min(v,u);
       prev+=max(0,v-d);
      }
      int best=prev-price, pick=-1;
      vi candidates;
      for(int c:{a,b})for(auto [k,d]:sites[c].data){
       if(d>=terms[k].cur)continue;
       for(auto [z,e]:terms[k].opts)if(!touched[z]&&!banned[z]&&e<terms[k].cur){
        touched[z]=true;candidates.push_back(z);
       }
      }
      for(int c:candidates){
       touched[c]=false;
       int score=benefit(c);
       if(score>best)best=score,pick=c;
      }
      toggle(a,1);toggle(b,1);
      if(pick>=0)merges.push_back({i,j,pick,best-prev+price});
     }
    }
    sort(merges.begin(),merges.end(),[](Merge l,Merge r){return l.g>r.g;});
    vi used;
    for(auto [i,j,c,g]:merges){
     int a=active[i],b=active[j];
     if(a<0||b<0)continue;
     bool far=true;
     for(int d:used)if(closest(d,a)<1340||closest(d,b)<1340)far=false;
     if(!far)continue;
     toggle(a,-1);toggle(b,-1);
     if(banned[c]){toggle(a,1);toggle(b,1);continue;}
     active[i]=c;active[j]=-1;toggle(c,1);
     used.push_back(a);used.push_back(b);used.push_back(c);improve=true;
    }
    active.erase(remove(active.begin(),active.end(),-1),active.end());
   }
   if(!improve)break;
  }
  update();return true;
 }
 Wire rebuild(){
  Wire w;
  for(int c:through)for(int l=0;l<L;l++){w.pts.push_back(c+l*M);goal[c+l*M]=1;}
  for(int c:active)w.addvia(c);
  vi order(terms.size());iota(order.begin(),order.end(),0);
  vector<Pad*> p;
  for(auto &u:pads[n])if(!u.drill)p.push_back(&u);
  sort(order.begin(),order.end(),[&](int i,int j){return terms[i].cur<terms[j].cur;});
  for(int j:order)search(w,*p[j],true);
  w.clearGoals();
  set<int> ends;
  for(auto &v:w.paths)if(v.size()>1)ends.insert(v.front()%M);
  w.vias.erase(remove_if(w.vias.begin(),w.vias.end(),[&](int c){return !ends.count(c);}),w.vias.end());
  return w;
 }
 bool run(int net,Wire& w){
  n=net;
  for(auto &p:pads[n])if(p.drill){root[p.c]=true;through.push_back(p.c);}
  for(auto &p:pads[n])if(!p.drill&&!options(p))return false;
  if(!select())return false;
  w=rebuild();
  return !w.fails;
 }
 ~Forest(){
  for(int c:loc)sites[c].data.clear();
  for(int c:through)root[c]=false;
  for(int c:active)if(c>=0)toggle(c,-1);
 }
};
int main(int argc,char**argv){
 prefix=argv[2];diary.open(prefix+".log");iter=100;
 init();addfixed();wires.clear();importFile(argv[1]);hard=true;bend=21;planeCost=50000;
 for(auto &[n,w]:wires)if(!locked.count(n))w.block(1);
 stats("input");
 for(int n:{5,459,66,460,465,602,224,273,641,463,461}){
  Wire &w=wires[n];w.block(-1);
  price=atoi(argv[3]);
  if(n!=459&&n!=5)price=min(price,n==224||n==463||n==465?610:1850);
  if(n==5)price=price*105/100;
  Forest forest;Wire next;
  if(forest.run(n,next)){
   diary<<n<<" old "<<w.vias.size()<<" vias "<<w.len<<" len -> "<<next.vias.size()<<" vias "<<next.len<<" len"<<endl;
   if(!next.fails)w=move(next);
  }else diary<<n<<" failed"<<endl;
  w.block(1);
 }
 stats("done");save("done");
}
