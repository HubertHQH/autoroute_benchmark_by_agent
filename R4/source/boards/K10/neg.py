from pathlib import Path
s=Path('v2.cpp').read_text()
def rep(a,b):
 global s
 assert a in s
 s=s.replace(a,b)
rep('int expanded;', '''int expanded;
int hist[N],histV[S],closed[N],penalty=0,rounds=60;
bool strict=false;
int bad[260];
mt19937 rng(91);
bool checkNet(int n,int incr){
 bool clash=false;
 for(auto &r:routes[n])mark(r,-1);
 for(auto &r:routes[n]){
  int last=-1;
  for(int u:r.pts){
   if(cntT[u]){
    clash=true;
    if(incr){
     for(int d:st)hist[u+d]+=incr/(1+(abs(d+10*W)%W!=0));
     for(int d:sv)histV[u%S+d]+=incr*2;
    }
   }
   if(last>=0&&Z(last)!=Z(u)&&cntV[u%S]){
    clash=true;
    if(incr){
     for(int d:sv)for(int z=0;z<L;z++)hist[u%S+z*S+d]+=incr*2;
     for(int d:vv)histV[u%S+d]+=incr*8;
    }
   }
   last=u;
  }
 }
 for(auto &r:routes[n])mark(r,1);
 return clash;
}
''')
rep('&&!!','') if False else None
rep('&&!cntT[u]', '&&(!strict||!cntT[u])')
rep('&&!cntV[i]', '&&(!strict||!cntV[i])')
rep('if(g!=cost[u])continue;', 'if(g!=cost[u]||closed[u]==epoch)continue;closed[u]=epoch;')
rep('if(g+118<best){best=g+118;', 'int cg=g+118+histV[i]+(cntV[i]?penalty*7:0);if(cg<best){best=cg;')
rep('if(!freeT(v))continue;', 'if(closed[v]==epoch||!freeT(v))continue;')
rep('+(Z(u)==2?inner:0);','+(Z(u)==2?inner:0)+hist[v]+(cntT[v]?penalty:0);')
rep('a=g+viaCost;', 'a=g+viaCost+histV[i]+(cntV[i]?penalty*7:0);')
rep('if((z!=2||inner<100)', 'if(closed[v]!=epoch&&(z!=2||inner<100)')
rep('int miss=0;\n for(auto [d,n]:order)miss+=route(n);\n cerr<<"missing "<<miss<<"\\n";\n dump(argv[1]);','''vector<int> todo;
 for(auto [d,n]:order)todo.push_back(n);
 for(int round=0;round<rounds;round++){
  expanded=0;
  penalty=min(400,35+round*8);
  if(round)shuffle(todo.begin(),todo.end(),rng);
  for(int n:todo){
   for(auto &r:routes[n])mark(r,-1);
   bad[n]=route(n);
  }
  todo.clear();
  for(auto [d,n]:order)if(checkNet(n,3+round/12)||bad[n])todo.push_back(n);
  cerr<<"pass "<<round<<" conflict "<<todo.size()<<" : ";
  for(int n:todo)cerr<<n<<" ";
  cerr<<endl;
  dump(argv[1]);
  if(!todo.size())break;
 }''')
Path('route.cpp').write_text(s)
