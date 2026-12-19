void load(const string& name){
 ifstream f(name);
 int n,l;double x,y,u,v,w;
 while(f>>n>>x>>y>>u>>v>>l>>w){
  Net& net=nets[n];
  int i=ind(x,y),j=ind(u,v);vector<int> path;
  if(l==-1)path={i,i+N};
  else{
   int dx=j%W-i%W,dy=j/W-i/W;
   int count=max(abs(dx),abs(dy));
   for(int a=0;a<=count;a++)path.push_back(i+a*(dx/count+W*(dy/count))+l*N);
  }
  net.paths.push_back(path);
 }
 for(int n:ns){nets[n].draw();nets[n].stamp(1);}
}
double score(Net& net){
 double c=0;int prev=-1,last=-1;
 for(auto [a,b,t]:net.lines){
  double len=hypot(X(a)-X(b),Y(a)-Y(b));
  if(t==V)c+=plane(net.n)?2.1:4.2;
  else{
   c+=len+.28;
   if(len<.15)c+=.14;
   if(a==last&&prev/N==a/N&&prev>=0){
    double dot=(X(a)-X(prev))*(X(b)-X(a))+(Y(a)-Y(prev))*(Y(b)-Y(a));
    if(dot<.00001)c+=1.;
   }
  }
  prev=a;last=b;
 }
 return c;
}
int main(int argc,char**argv){
 auto start=chrono::steady_clock::now();
 init();load(argv[1]);
 mt19937 rng(136);
 hard=true;
 int passes=argc>2?atoi(argv[2]):6;
 for(roundno=0;roundno<passes;roundno++){
  vector<int> list=ns;shuffle(list.begin(),list.end(),rng);
  factor=roundno==0?108:roundno%2==1?100:103;
  turn=roundno==0?49:roundno%3==1?65:42;
  vc=roundno%2==0?790:620;
  planeVia=roundno%3==0?308:roundno%3==1?370:245;
  int vias=0,lines=0,changedN=0;
  double sc=0;expanded=0;
  for(int n:list){
   Net& net=nets[n];net.stamp(-1);
   Net keep=move(net);
   net=Net{};net.n=n;net.th=keep.th;net.pads=keep.pads;
   variant=roundno==0?0:(plane(n)?rng()%901+1:1+(roundno-1)%net.pads.size());
   route(net);
   if(net.misses||((!plane(n)||roundno)&&score(net)>=score(keep)-.001)) net=move(keep);
   else changedN++;
   net.stamp(1);
   vias+=net.vias.size();lines+=net.lines.size();
   sc+=score(net);
  }
  cerr<<"round "<<roundno<<" score "<<sc<<" vias "<<vias<<" lines "<<lines<<" changed "<<changedN<<" exp "<<expanded<<" sec "<<chrono::duration<double>(chrono::steady_clock::now()-start).count()<<"\\n";
  save("out");
 }
}
