#define main oldmain
#include "sig.cpp"
#undef main
int run(int goal,int maxiter){
 vector<int> active{goal};
 int cnt=0;
 for(int iter=0;iter<maxiter;iter++){
  shuffle(active.begin(),active.end(),rng);
  for(int id:active){
   auto&t=tasks[id];
   if(!t.path.empty()&&!check(t))continue;
   paint(t,-1);
   hard=true;hscale=0;weight=13+rng()%4;vcost=300+rng()%200;
   auto path=route(t,100000);
   if(path.empty()){
    hard=false;hscale=10;weight=11+rng()%4;
    pen=330+min(700,iter*15);
    path=route(t,200000);
   }
   if(path.size())t.path=move(path);
   paint(t,1);
   ++cnt;
  }
  active.clear();
  for(int id:order)if(check(tasks[id],28)||id==goal&&tasks[id].path.empty())active.push_back(id);
  if(active.empty()){
   cout<<"solved "<<goal<<" "<<iter<<"it "<<cnt<<" routes "<<clock()/1000.<<endl;return 1;
  }
  if(active.size()>36)break;
 }
 cout<<"failed "<<goal<<" "<<cnt<<" routes "<<clock()/1000.<<endl;return 0;
}

int main(int argc,char**argv){
 setup();offsets();read(argv[1]);
 string name=argv[2];int limit=atoi(argv[3]);
 for(int i=0;i<tasks.size();i++)order.push_back(i);
 rng.seed(atoi(argv[4]));
 for(int n:{151,152}){
  int id=0;while(tasks[id].n!=n)id++;
  goalnet=n;auto copy=tasks;
  auto&t=tasks[id];
  fill(attract,attract+N,8);
  for(auto&u:tasks)if(u.n==n+2){
   for(int p:u.path){
    for(int dx=-23;dx<=23;dx++)for(int dy=-23;dy<=23;dy++){
     auto&v=attract[p+dx+dy*W];
     v=min(v,int(max(0.,(hypot(dx,dy)-4)*.55)));
    }
   }
  }
  paint(t,-1);t.path.clear();
  bool ok=run(id,limit);int cnt=0;
  for(int i=1;i<t.path.size();i++)cnt+=Z(t.path[i-1])!=Z(t.path[i]);
  cout<<n<<" vias "<<cnt<<endl;
  if(!ok||cnt>2){
   for(auto&t:tasks)paint(t,-1);
   tasks=move(copy);
   for(auto&t:tasks)paint(t,1);
  }
  for(auto&e:tr)e.hist=0;for(auto&e:vi)e.hist=0;
  save(name,tasks);
 }
 assess(0);cout<<endl;
}
