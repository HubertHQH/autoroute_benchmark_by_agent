#define main solve_main
#include "power.cpp"
#undef main
void importFile(string path){
 ifstream f(path);string line;
 while(getline(f,line)){
  istringstream ss(line);int n,l;double x,y,r,s;
  ss>>n>>l>>x>>y;
  Wire&w=wires[n];int c=cell(x,y);
  if(l<0){w.vias.push_back(c);continue;}
  ss>>r>>s;
  int b=cell(r,s)+l*M,a=c+l*M;
  int k=max(abs(xx(b)-xx(a)),abs(yy(b)-yy(a)));
  int i=(b-a)/k;
  vi path;
  for(int j=0;j<=k;j++){path.push_back(a+i*j);w.pts.push_back(a+i*j);}
  w.paths.push_back(path);
  w.len+=closest(a,b);
 }
}
int quality(Wire&w,int n){
 int b=0,sharp=0;
 for(auto &path:w.paths){
  for(int k=2;k<path.size();k++){
   int a=path[k-2],c=path[k-1],d=path[k];
   if(c-a==d-c||a/M!=c/M||d/M!=c/M)continue;
   b++;
   if((xx(c)-xx(a))*(xx(d)-xx(c))+(yy(c)-yy(a))*(yy(d)-yy(c))<=0)sharp++;
  }
 }
 int price=planes[n]?550:(critical(n)?650:910);
 return w.len+int(w.vias.size())*price+max(0,int(w.paths.size())+b-1)*31+sharp*50;
}
int main(int argc,char **argv){
 prefix=argv[2];diary.open(prefix+".log");
 init();importFile(argv[1]);
 for(auto &it:wires){nets.push_back(it.first);it.second.block(1);}
 hard=true;limit=150000;
 for(int k=0;k<5;k++){
  shuffle(nets.begin(),nets.end(),rng);
  hs=k<2?11:10;hh=4;bend=k<3?28:38;
  viaCost=k<2?780:530;planeCost=k%2?385:440;
  for(int n:nets){
   if(critical(n))continue;
   Wire &w=wires[n];
   w.block(-1);
   Wire v=route(n,k<2||pads[n].size()==2?k%2:2);
   if(!v.fails&&v.vias.size()<=w.vias.size()&&quality(v,n)<quality(w,n))w=move(v);
   w.block(1);
  }
  stats(to_string(k));save(to_string(k));
 }
}
