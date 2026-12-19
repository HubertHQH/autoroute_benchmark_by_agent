s=open('push.cpp').read()
s=s[:s.index(' int prune=')] + r'''
 vector<int> seq;int last=0;
 for(int j=3;j<argc;j++){
  int t=atoi(argv[j]);int r=t%1000;
  seq.push_back(t);
  paint(r,false);paths[r].clear();
 }
 viaPrice=200000;heur=10;turn=22;cutoff=6000;
 for(int code:seq){
  int r=code%1000,mode=code/1000;
  if(mode==3)continue;
  auto e=edges[r];
  if(mode>=4){mode-=4;swap(e.a,e.b);}
  forced=mode-1;avoid=other[r];penalty=0;
  auto p=route(e);
  cerr<<r<<" net "<<e.n<<" length "<<p.size()<<endl;
  if(p.empty()){
   penalty=222;
   p=route(e);
   Mask rip;
   for(int i:p)rip|=(occ[i][kind(e.n)]&avoid);
   for(int u:ids)if(rip[u])cerr<<"conflict "<<u<<" net "<<edges[u].n<<endl;
   return 1;
  }
  paths[r]=move(p);paint(r,true);
 }
 quality();save(file);
}
'''
open('manual.cpp','w').write(s)
