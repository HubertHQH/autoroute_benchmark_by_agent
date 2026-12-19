int main(int argc,char**argv){
 init();templates();tasks();id=edges.size();
 for(int t=1;t<=id;t++)net[t]=edges[t-1].a.n;
 loadstate(argv[1]);
 auto drop=[&](int j){remove_edge(j);res[j]=Result();};
 if(net[998]!=2)return 3;drop(998);
 int used[2000]={};
 int saved=0;
 for(int t=1;t<=id;t++){
  Edge e=edges[t-1];if(e.length>=0||used[t]||net[t]!=6)continue;
  if(e.a.ref=="U6"||e.a.ref=="U2")continue;
  int a=e.a.id();int best=999,jb=0;Result bestpath;
  int radius=e.a.ref[0]=='C'?23:32;
  for(int j=1;j<=id;j++)if(net[j]==6&&j!=t&&!res[j].vias.empty()&&used[j]<1){
   int i=res[j].vias[0]+(a/S)*S;
   int x=abs(i%W-a%W),y=abs(i/W-a/W);
   if(10*max(x,y)+4*min(x,y)>radius*10)continue;
   Edge tmp=e;tmp.b.h=0;tmp.b.x=X(i);tmp.b.y=Y(i);tmp.length=1;
   edges[t-1]=tmp;
   Result r;heur=10;viafee=1000;bend=24;
   if(route(t,1600,0,r)&&r.vias.empty()){
    int sc=objective(r);
    if(sc<best&&sc<=radius*10+52)best=sc,bestpath=move(r),jb=j;
   }
   edges[t-1]=e;
  }
  if(jb){
   saved++;used[jb]++;drop(t);res[t]=move(bestpath);mask(res[t]);place(t);
  }
 }
 cerr<<"saved "<<saved<<endl;
 vector<int> installed;
 for(auto xy:vector<pair<double,double>>{{87,79},{164.7,117.95}}){
    int a=pos(xy.first,xy.second);
    int count=0;vector<pair<int,int>> pts;
    for(int y=-44;y<=38;y++)for(int x=-43;x<=43;x++){
      int i=a+y*W+x;
      if(!ok(vi[i],2)||block(N+i,2))continue;
      if(xy.first==87&&(y>=0||abs(x)>20))continue;
      if(xy.first>100&&x<-20)continue;
      pts.push_back({x*x+y*y,i});
    }
    sort(pts.begin(),pts.end());
    for(auto [d,i]:pts){
     bool good=true;
     for(int v:installed)if(hypot(v%W-i%W,v/W-i/W)<12)good=false;
     if(!good)continue;
     int t=++id;net[t]=2;Edge e=edges[997];e.a.l=e.b.l=1;e.a.h=e.b.h=0;e.a.x=X(a);e.a.y=Y(a);e.b.x=X(i);e.b.y=Y(i);e.length=1;
     edges.push_back(e);heur=10;viafee=1000;bend=38;
     Result r;
     if(!route(t,2500,0,r)||!r.vias.empty()||objective(r)>520){edges.pop_back();id--;continue;}
     cerr<<"VIN "<<X(i)<<" "<<Y(i)<<endl;
     installed.push_back(i);r.vias.push_back(i);res[t]=move(r);mask(res[t]);place(t);
     if(++count>=3)break;
    }
 }
 dump(argv[2]);
}
