from pathlib import Path
s=Path('v7.cpp').read_text()
def rep(a,b):
 global s
 assert a in s
 s=s.replace(a,b)
rep('bool astar(','''int tail[N],merit,deepest;
bool powerPhase=false;
int factor=48;
bool astar(''')
rep('if(goal[u]==epoch){end=u;addvia=false;break;}','''if(goal[u]==epoch){
   if(!powerPhase){end=u;addvia=false;break;}
   int extra=tail[u]*factor/100+max(0,tail[u]+g-345);
   if(g+extra<best){best=g+extra;end=u;addvia=false;}
   continue;
  }''')
rep('for(int u=end;u!=-1;u=prevU[u])r.pts.push_back(u);','''for(int u=end;u!=-1;u=prevU[u])r.pts.push_back(u);
 if(powerPhase){
  int depth=addvia?0:tail[end];
  int last=end;
  for(int u:r.pts){
   if(Z(last)!=Z(u))for(int z=0;z<L;z++)tail[u%S+z*S]=0;
   depth+=dist(last,u);
   tail[u]=depth;
   last=u;
  }
  deepest=max(deepest,depth);
  int limit=p.ref[0]=='C'||p.ref[0]=='U'||p.ref[0]=='F'||p.ref[0]=='N'||p.ref[0]=='R'&&p.ref[1]=='E'?315:370;
  merit+=(addvia?420:0)+cost[end]+depth*20/100+max(depth-limit,0)*2;
 }''')
rep('for(auto &p:a)if(p.z<0)pin(p,t);','''for(auto &p:a)if(p.z<0)pin(p,t);
  for(int u:t)tail[u]=0;''')
rep('void restore(','''void powerFocus(string file,int num){
 strict=true;
 vector<Pad> temp[3];
 for(int it=0;it<2;it++){
  for(int n:{2,1}){
   powerPhase=true;
   int best=100000000;
   vector<Route> backup=routes[n],result=backup;
   vector<Pad> saved=pads[n];
   for(auto &r:backup)mark(r,-1);
   int pc=305,fac=48;
   for(int j=0;j<num;j++){
    pads[n]=saved;
    powerCost=pc;factor=fac;
    turn=32;
    if(j<8||j%17==0)shuffle(pads[n].begin(),pads[n].end(),rng);
    else for(int k=0;k<1+j%9;k++)swap(pads[n][rng()%saved.size()],pads[n][rng()%saved.size()]);
    if(j%7==1){powerCost=245+rng()%106;factor=35+rng()%36;}
    merit=0;deepest=0;
    int misses=route(n);
    for(auto &r:routes[n])mark(r,-1);
    if(!misses&&merit<=best){
     best=merit;pc=powerCost;fac=factor;
     saved=pads[n];result=routes[n];
     cerr<<"supply "<<n<<" iteration "<<j<<" cost "<<best<<" max "<<deepest<<endl;
    }
   }
   pads[n]=saved;routes[n]=result;
   for(auto &r:routes[n])mark(r,1);
   powerPhase=false;
  }
  dump(file);dump(file+".s"+to_string(it));
 }
}
void restore(''')
rep('improve(order,argv[1]);','''powerFocus(argv[1],110);
   order.erase(remove_if(order.begin(),order.end(),[](auto a){return a.second<3;}),order.end());
   improve(order,argv[1]);''')
Path('route.cpp').write_text(s)
