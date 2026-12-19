int main(int argc,char**argv){
 init();templates();tasks();id=edges.size();
 for(int t=1;t<=id;t++)net[t]=edges[t-1].a.n;
 for(int j=1;j<=6;j++)net[id+j]=2;for(int j=7;j<=10;j++)net[id+j]=j<=8?217:218;
 id+=10;loadstate(argv[1]);for(int j=0;j<10;j++)edges.push_back(edges[0]);
 string row;
 ifstream in(argv[2]);
 while(getline(in,row)){
  istringstream s(row);double x,y;vector<int> a,b;
  while(s>>x>>y)a.push_back(pos(x,y));
  for(int j=1;j<=id;j++)if(net[j]==4)for(int v:res[j].vias)
   if(find(a.begin(),a.end(),v)==a.end())b.push_back(v);
  int t=++id;net[t]=4;
  Edge e;e.a.h=e.b.h=1;e.a.n=e.b.n=4;e.length=1;
  edges.push_back(e);
  int best=9999999;
  for(int i:a)for(int j:b){
   if(hypot(X(i)-X(j),Y(i)-Y(j))>6.)continue;
   e.a.x=X(i);e.a.y=Y(i);e.b.x=X(j);e.b.y=Y(j);
   edges[t-1]=e;Result r;heur=11;viafee=1800;bend=38;
   if(route(t,50000,0,r)&&r.vias.empty()&&objective(r)<best){
    best=objective(r);res[t]=move(r);
   }
  }
  cerr<<"join "<<best<<endl;
  mask(res[t]);place(t);
 }
 dump(argv[3]);
}
