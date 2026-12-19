int main(int argc,char**argv){
 init();templates();tasks();int last=id=edges.size();
 for(int t=1;t<=id;t++)net[t]=edges[t-1].a.n;
 loadstate(argv[1]);for(int t=id+1;t<=id+6;t++)net[t]=2;
 for(int t=1;t<=id;t++)if(net[t]==217||net[t]==218){remove_edge(t);res[t]=Result();}
 for(auto order:vector<vector<int>>{{217,218},{218,217}}){
 for(int n:order)for(auto p:by[n]){
  int t=++last;net[t]=n;edges.push_back({p,p,-1});
  Result r;heur=10;viafee=1000;bend=30;
  if(route(t,50000,0,r)){
   int v=r.vias.front();
   cerr<<n<<" "<<p.ref<<" "<<X(v)<<" "<<Y(v)<<" "<<objective(r)<<endl;
   res[t]=move(r);mask(res[t]);place(t);
  }else cerr<<"failed "<<p.ref<<endl;
 }
 int i=id;id=last;dump("esc"+to_string(order[0]));id=i;
 while(last>id){remove_edge(last);res[last--]=Result();edges.pop_back();}
 }
}
