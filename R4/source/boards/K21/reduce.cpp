#define main oldmain
#include "few.cpp"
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

int nv(vector<int>&p){
 int k=0;for(int i=1;i<p.size();i++)if(Z(p[i])!=Z(p[i-1])&&!vc[p[i]%A])k++;return k;
}
int len(vector<int>&p){
 int k=0;for(int i=1;i<p.size();i++)k+=dist(p[i-1],p[i]);return k;
}
int improve(Task&t,int iter){
 if(t.n>=151&&t.n<=154||t.n>=401&&t.n<=413||t.n>=4&&t.n<=7)return 0;
 paint(t,-1);
 int cost=evalpath(t,t.path),v=nv(t.path),length=len(t.path);
 int change=0;
 for(int m=0;m<=3;m++){
  if(t.plane()&&m!=3||!v&&m!=3)continue;
  if(m==1&&(v<=1||ps[t.a].l==ps[t.b].l))continue;
  if(m==2&&v<=2)continue;
  mode=m;
  bend=iter%2?30:48;
  vcost=m==3?680:320;
  weightVia=m==3?5:0;
  weight=iter%3==0?10:iter%3==1?13:11;
  maxdistance=cost+500;
  auto p=route(t,m==3?130000:80000);
  if(p.empty())continue;
  int c=evalpath(t,p),vnew=nv(p);
  if(c<cost&&vnew<=v&&len(p)<length*1.19+180){
   change+=cost-c;t.path=move(p);cost=c;v=vnew;
  }
 }
 paint(t,1);return change;
}
int main(int argc,char**argv){
 setup();offsets();read(argv[1]);string name=argv[2];
 for(int i=0;i<tasks.size();i++)order.push_back(i);
 hard=true;hscale=0;
 for(int i=0;i<atoi(argv[3]);i++){
  int num=0,delta=0;shuffle(order.begin(),order.end(),rng);
  for(int j:order){int d=improve(tasks[j],i);if(d>0)num++,delta+=d;}
  cout<<i<<" good="<<num<<" diff="<<delta<<" ";assess(0);cout<<endl;
  save(name+to_string(i),tasks);
 }
}
