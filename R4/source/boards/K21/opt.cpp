#define main oldmain
#include "b.cpp"
#undef main
int evalpath(Task &t,vector<int>&path){
 if(path.empty())return 100000000;
 int score=0,dir=0,p=path.front();
 int n=t.n;
 for(int q:path){
  if(q==p)continue;
  int d=q-p;
  if(Z(q)!=Z(p)){
   if(!vc[q%A])score+=700;
   dir=0;
  }else{
   if(!tc[q]||!tc[p])score+=abs(d)==1||abs(d)==W?10:14;
   if(dir&&d!=dir){
    score+=38;
    int a=X(q)-X(p),b=Y(q)-Y(p),x=X(p)-X(p-dir),y=Y(p)-Y(p-dir);
    if(a*x+b*y<=0)score+=130;
   }
   dir=d;
  }
  p=q;
 }
 if(t.plane()&&!vc[p%A])score+=207;
 return score;
}
int improve(Task&t){
 paint(t,-1);
 int old=evalpath(t,t.path);
 auto path=route(t,t.plane()?20000:110000);
 int score=evalpath(t,path);
 if(score<old)t.path=move(path);
 paint(t,1);
 return max(0,old-score);
}
int main(int argc,char**argv){
 setup();offsets();read(argv[1]);
 string name=argv[2];
 for(int i=0;i<tasks.size();i++)order.push_back(i);
 assess(0);cout<<endl;
 hard=true;hscale=0;
 for(int iter=0;iter<atoi(argv[3]);iter++){
  shuffle(order.begin(),order.end(),rng);
  visited=0;int good=0,saved=0;
  for(int id:order){
   auto&t=tasks[id];
   vcost=iter%2?700:550;
   weight=iter%3==0?11:iter%3==1?10:13;
   bend=iter%2?33:48;
   weightVia=iter%3==1?1:6;
   int delta=improve(t);
   if(delta>0)good++,saved+=delta;
  }
  cout<<iter<<" "<<good<<" saved="<<saved<<" ";
  int err=assess(0);cout<<endl;
  save(name+to_string(iter),tasks);
 }
}
