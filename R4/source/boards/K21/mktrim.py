s=open('restricted.cpp').read().split('int main(')[0]+r'''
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
 for(int r:todo){
  if(!vc[r])continue;
  vector<int> bad;
  for(int id:order)walk(tasks[id],[](int){},[&](int p){if(p==r)bad.push_back(id);});
  cout<<80+X(r)*.1<<","<<44+Y(r)*.1<<" n="<<tasks[bad.front()].n<<" amt="<<bad.size()<<endl;
  auto copy=tasks;bool ok=true;
  for(int id:bad){paint(tasks[id],-1);tasks[id].path.clear();}
  for(int id:bad)if(!run(id,limit)){ok=false;break;}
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
'''
open('trim.cpp','w').write(s)
