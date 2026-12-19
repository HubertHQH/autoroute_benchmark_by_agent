#define main oldmain
#include "b.cpp"
#undef main
int run(int goal,int maxiter){
 vector<int> active{goal};
 int cnt=0;
 for(int iter=0;iter<maxiter;iter++){
  shuffle(active.begin(),active.end(),rng);
  for(int id:active){
   auto&t=tasks[id];
   if(!t.path.empty()&&!check(t)||t.n>=151&&t.n<=154)continue;
   paint(t,-1);
   hard=true;hscale=0;weight=13+rng()%4;vcost=300+rng()%200;
   auto path=route(t,100000);
   if(path.empty()){
    hard=false;hscale=10;weight=11+rng()%4;
    pen=90+min(380,iter*6);
    path=route(t,200000);
   }
   if(path.size())t.path=move(path);
   paint(t,1);
   ++cnt;
  }
  active.clear();
  for(int id:order)if(check(tasks[id],63)||id==goal&&tasks[id].path.empty())active.push_back(id);
  if(active.empty()){
   cout<<"solved "<<goal<<" "<<iter<<"it "<<cnt<<" routes "<<clock()/1000.<<endl;return 1;
  }
  if(active.size()>60)break;
 }
 cout<<"failed "<<goal<<" "<<cnt<<" routes "<<clock()/1000.<<endl;return 0;
}

int main(int argc,char**argv){
 setup();offsets();read(argv[1]);
 string name=argv[2];int limit=atoi(argv[3]);
 vector<int> todo;
 for(int i=0;i<tasks.size();i++)order.push_back(i);
 rng.seed(atoi(argv[4]));
 for(int i:order){
  auto&t=tasks[i];
  walk(t,[](int){},[&](int r){if(vm[r]&&vm[r]!=t.n)todo.push_back(r);});
 }
 shuffle(todo.begin(),todo.end(),rng);
 sort(todo.begin(),todo.end());todo.erase(unique(todo.begin(),todo.end()),todo.end());for(int r:todo){
  if(!vc[r])continue;
  vector<int> bad;
  for(int id:order)walk(tasks[id],[](int){},[&](int p){if(p==r)bad.push_back(id);});
  cout<<80+X(r)*.1<<","<<44+Y(r)*.1<<" n="<<tasks[bad.front()].n<<" amt="<<bad.size()<<endl;
  auto copy=tasks;bool ok=true;
  for(int id:bad){paint(tasks[id],-1);tasks[id].path.clear();}
  shuffle(bad.begin(),bad.end(),rng);
  for(int id:bad)if(!run(id,limit)){ok=false;break;}
  if(ok){
   int v=0,w=0,tot=0;
   for(auto&t:tasks){
    walk(t,[&](int p){tot++;},[&](int p){v++;});
    walk(copy[&t-&tasks[0]],[&](int p){tot--;},[&](int p){w++;});
   }
   if(v-w>2||tot>250)ok=false;
  }
  if(!ok){
   for(auto&t:tasks)paint(t,-1);
   tasks=move(copy);
   for(auto&t:tasks)paint(t,1);
  }
  for(auto&e:tr)e.hist=0;for(auto&e:vi)e.hist=0;
  save(name,tasks);
 }
 assess(0);cout<<endl;
}
