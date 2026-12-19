int main(int argc,char**argv){
 init();templates();tasks();id=edges.size();vector<int>todo;
 for(int t=1;t<=id;t++)net[t]=edges[t-1].a.n;
 loadstate(argv[1]);
 for(int p=0;p<45;p++){
  todo.clear();
  for(int t=1;t<=id;t++)if(res[t].path.empty())todo.push_back(t);
  if(todo.empty()){dump(argv[2]);cerr<<clock()<<" OK"<<endl;break;}
  int t=todo.front();Result r;heur=16;viafee=800;bend=32;
  bool ok=route(t,3500000,0,r);
  if(!ok){r=Result();heur=12+rng()%6;if(!route(t,1600000,60+rng()%110,r))continue;}
  auto knock=conflicts(r,net[t],true);vector<Result>backup;
  cerr<<clock()<<" solving "<<net[t]<<" knocks ";
  for(int j:knock){remove_edge(j);backup.push_back(move(res[j]));res[j]=Result();cerr<<net[j]<<" ";}
  cerr<<endl;
  res[t]=move(r);mask(res[t]);place(t);int fails=0;
  for(int j:knock){
    Result alt;heur=17;
    if(route(j,1900000,0,alt)){res[j]=move(alt);mask(res[j]);place(j);}
    else fails++;
  }
  if(fails>1){
    remove_edge(t);res[t]=Result();
    for(int k=0;k<knock.size();k++){
     int j=knock[k];remove_edge(j);res[j]=move(backup[k]);place(j);}
  }
 }
}
