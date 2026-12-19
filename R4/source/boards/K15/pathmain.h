void loadstate(string file){
 ifstream in(file+".state");int t,k;
 while(in>>t>>k){res[t].path.resize(k);for(int &i:res[t].path)in>>i;
  in>>k;res[t].vias.resize(k);for(int &i:res[t].vias)in>>i;
  mask(res[t]);place(t);
 }
}
int main(int argc,char**argv){
 init();templates();tasks();id=edges.size();
 string prefix=argv[2];int best=id;
 vector<int> todo;
 for(int t=1;t<=id;t++)net[t]=edges[t-1].a.n,todo.push_back(t);
 if(argc>3)loadstate(argv[3]);
 for(int pass=0;pass<atoi(argv[1]);pass++){
  if(pass)shuffle(todo.begin(),todo.end(),rng);
  int count=0,cost=0,vias=0;
  for(int t:todo){
   remove_edge(t);
   if(!res[t].path.empty()&&conflicts(res[t],net[t],false).empty()){place(t);continue;}
   Result r;Edge&e=edges[t-1];
   heur=pass?14+rng()%3:15;viafee=e.length>12?760:880;bend=31;
   int pen=min(195,12+pass*4);
   if(!route(t,pass?500000:250000,pen,r)){
    r=Result();heur=18;
    if(!route(t,550000,pen/2,r)){
      cerr<<"stuck "<<t<<" "<<net[t]<<" "<<e.a.ref<<" "<<e.b.ref<<endl;
      place(t);continue;}
   }
   res[t]=move(r);mask(res[t]);place(t);
   count++;
  }
  vector<int> next;vector<pair<int,int>> order;
  for(int t=1;t<=id;t++){
   remove_edge(t);
   auto c=conflicts(res[t],net[t],true);
   place(t);
   vias+=res[t].vias.size();cost+=res[t].path.size();
   if(!c.empty()||res[t].path.empty()){
    next.push_back(t);order.push_back({-int(c.size()),t});}
  }
  sort(order.begin(),order.end());vector<int> ripped;
  for(auto [nc,t]:order){
   remove_edge(t);
   if(conflicts(res[t],net[t],false).empty()&&!res[t].path.empty())place(t);
   else ripped.push_back(t);
  }
  int miss=ripped.size();
  cerr<<clock()<<" pass "<<pass<<" miss "<<miss<<" active "<<next.size()<<" updates "<<count<<" vias "<<vias<<" len "<<cost<<" left ";
  for(int j:ripped)cerr<<net[j]<<"."<<j<<" ";cerr<<endl;
  if(miss<best){
    vector<Result> old;for(int j:ripped){old.push_back(move(res[j]));res[j]=Result();}
    best=miss;dump(prefix+to_string(miss));
    for(int i=0;i<miss;i++)res[ripped[i]]=move(old[i]);
  }
  for(int t:ripped)place(t);
  if(!miss)break;
  todo=move(next);
 }
}
