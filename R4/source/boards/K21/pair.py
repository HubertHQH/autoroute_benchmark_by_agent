s=open('b.cpp').read().replace('int pen=12','int goalnet; int attract[N];\nint pen=12')
s=s.replace('if(mask[p]&&mask[p]!=n)return -1;', '''if(mask[p]&&mask[p]!=n)return -1;
 if(n==151&&Y(p)>510||n==152&&Y(p)>435)return -1;''')
s=s.replace('return tr[p].hist*hscale/10+block*pen;', '''int bonus=0;
 if(n==goalnet){
  if(Z(p)>1)return -1;
  if(Z(p)==0&&X(p)<1550-800&&X(p)>(n==151?520:665))return -1;
  bonus=attract[p];
 }
 return tr[p].hist*hscale/10+block*pen+bonus;''')
s=s.replace('return base+vi','return (n==goalnet?base+820:base)+vi')
open('sig.cpp','w').write(s)
s=open('restricted.cpp').read().replace('"b.cpp"','"sig.cpp"').split('int main(')[0]
s=s.replace('if(!t.path.empty()&&!check(t))continue;', 'if(!t.path.empty()&&!check(t))continue;')
s+=r'''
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
'''
open('pair.cpp','w').write(s)
