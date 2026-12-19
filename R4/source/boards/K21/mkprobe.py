s=open("caploc.cpp").read().split("int main(")[0]+r'''
int main(int argc,char**argv){
 setup();offsets();read(argv[1]);
 for(int i=0;i<tasks.size();i++)order.push_back(i);
 hard=false;pen=720;weight=11;
 for(int id:order)if(tasks[id].path.empty()){
  auto&t=tasks[id];auto path=route(t,300000);
  setpath(id,move(path));
  cout<<id<<" "<<ps[t.a].ref<<" "<<(t.plane()?"pl":ps[t.b].ref)<<" cost "<<check(t)<<" steps "<<t.path.size()<<endl;
  auto report=[&](int p,char ch){cout<<ch<<80+X(p)*.1<<","<<44+Y(p)*.1<<"L"<<Z(p)<<" ";};
  for(int b:conflicts(id)){
   auto&u=tasks[b];cout<<"  "<<b<<" "<<ps[u.a].ref<<" "<<(u.plane()?"pl":ps[u.b].ref)<<" ";
   walk(u,[&](int p){if(tr[p].blocked(u.n))report(p,'t');},[&](int p){if(vi[p].blocked(u.n)||vhole[p])report(p,'v');});
   cout<<endl;
  }
  revert(0);
 }
}'''
open("probe.cpp","w").write(s)
