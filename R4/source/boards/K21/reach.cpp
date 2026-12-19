#define main oldmain
#include "b.cpp"
#undef main
int seen[N],stamp;
bool freecell(int p,int n){
 return (!mask[p]||mask[p]==n)&&!tr[p].blocked(n);
}
int main(int argc,char**argv){
 setup();offsets();read(argv[1]);hard=true;
 for(int i=0;i<tasks.size();i++)if(tasks[i].path.empty()){
  auto&t=tasks[i];int n=t.n;
  cout<<i<<" net "<<n<<": "<<endl;
  for(int a:{t.a,t.b})if(a>=0){
   stamp++;int goal=0;
   int l=1050,r=0,u=1050,d=0,k=0; int near=999999;
   vector<int> q;
   auto add=[&](int p){
    if(seen[p]!=stamp&&freecell(p,n)){
     seen[p]=stamp;q.push_back(p);
    }
   };
   for(int p:ps[a].seeds)add(p);
   int minp=-1;
   for(int j=0;j<q.size();j++){
    int p=q[j];l=min(l,X(p));r=max(r,X(p));u=min(u,Y(p));d=max(d,Y(p));
    for(int step:dir)add(p+step);
    int rv=p%A;
    if(t.b>=0){
     int di=dist(p,ps[a==t.a?t.b:t.a].p);
     if(near>di)near=di,minp=p;
    }
    if(vprice(rv,n,100)>0){
     ++k;
     if(t.plane()){
      if(n==423||region[pl[n]-3][rv]==n)goal++;
     }else for(int z=0;z<4;z++)add(rv+z*A);
    }
   }
   cout<<ps[a].ref<<" "<<q.size()<<" x["<<80+l*.1<<","<<80+r*.1<<"] y["<<44+u*.1<<","<<44+d*.1<<"] via="<<k<<" plane="<<goal<<" closest "<<near<<" "<<80+X(minp)*.1<<","<<44+Y(minp)*.1<<endl;
  }
 }
}
