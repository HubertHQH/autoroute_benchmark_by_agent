#include "geom.h"
#include <set>
using vi=vector<int>;
set<int> frozen;
vector<int> bins[4][56][46];
map<int,vector<int>> edges;
map<int,int> nedge;
int d8[]={1,W+1,W,W-1,-1,-1-W,-W,1-W};
void indexItem(int i){
 auto &s=obs2[i];
 for(int z=0;z<4;z++)if(s.l==-1||s.l==z){
  for(int x=max(0,int((s.low-X-s.rad-1)/2));x<=min(55,int((s.high-X+s.rad+1)/2));x++)
  for(int y=max(0,int((s.up-Y-s.rad-1)/2));y<=min(45,int((s.down-Y+s.rad+1)/2));y++)bins[z][x][y].push_back(i);
 }
}
struct Path{
 int n,z;double w;
 vi pts;
 bool clear(int a,int b){
  int count=max(abs(xx(b)-xx(a)),abs(yy(b)-yy(a)));
  if(!count)return true;
  int dir=(b-a)/count;
  for(int j=0;j<=count;j++){
   int c=a+j*dir;double x=fx(c),y=fy(c);
   if(min({x-107,217-x,y-46,136-y})<.2+w)return false;
   for(int i:bins[z][xx(c)/20][yy(c)/20]){
    auto &s=obs2[i];if(n==s.n)continue;
    double r=.125+s.rad+w;
    if(s.pt(x,y)<r+.0003)return false;
   }
  }
  return true;
 }
 int len(int a,int b){int dx=abs(xx(b)-xx(a)),dy=abs(yy(b)-yy(a));return 100*max(dx,dy)+41*min(dx,dy);}
 int dir(int a,int b){return (b-a)/max(abs(xx(b)-xx(a)),abs(yy(b)-yy(a)));}
 int cost(vi &p){
  int s=0,last=0;
  for(int i=1;i<p.size();i++){
   int a=p[i-1],b=p[i];
   if(a==b)return 999999;
   int d=dir(a,b);s+=len(a,b);
   if(d!=last&&last){
    int dot=(xx(a)-xx(p[i-2]))*(xx(b)-xx(a))+(yy(a)-yy(p[i-2]))*(yy(b)-yy(a));
    s+=dot>0?310:dot==0?910:6000;
   }
   last=d;
  }
  return s;
 }
 bool step(){
  int best=cost(pts);
  vi answer;
  for(int i=0;i+2<pts.size();i++)for(int j=i+2;j<pts.size();j++){
   int a=pts[i],b=pts[j];
   auto consider=[&](vi mid){
    vi p(pts.begin(),pts.begin()+i+1);p.insert(p.end(),mid.begin(),mid.end());p.insert(p.end(),pts.begin()+j,pts.end());
    int price=cost(p);if(price>=best)return;
    for(int k=0;k<=mid.size();k++)if(!clear(p[i+k],p[i+k+1]))return;
    best=price;answer=p;
   };
   int dx=xx(b)-xx(a),dy=yy(b)-yy(a),u=abs(dx),v=abs(dy);
   if(dx==0||dy==0||u==v)consider({});
   if(dx&&dy&&u!=v){
    int d=((dx>0)?1:-1)+(dy>0?W:-W);
    int k=min(u,v);
    consider({a+d*k});consider({b-d*k});
    if(j>i+2){
     int h=u>v?(dx>0?1:-1):(dy>0?W:-W);
     int r=abs(u-v);
     for(int m=1;m<r;m+=max(1,r/9))consider({a+m*h,b-(r-m)*h});
     for(int m=1;m<k;m+=max(1,k/9))consider({a+m*d,b-(k-m)*d});
    }
   }
   if(j==i+2){
    int c=pts[i+1],d=dir(a,c),e=dir(c,b);
    int k=min({3,max(abs(xx(a)-xx(c)),abs(yy(a)-yy(c))),max(abs(xx(b)-xx(c)),abs(yy(b)-yy(c)))});
    for(int m=k;m>=1;m--){
     int r=c-m*d,s=c+m*e;
     if(s==r)continue;
     if(xx(s)!=xx(r)&&yy(s)!=yy(r)&&abs(xx(s)-xx(r))!=abs(yy(s)-yy(r)))continue;
     vi mid;if(r!=a)mid.push_back(r);if(s!=b)mid.push_back(s);consider(mid);
    }
   }
  }
  if(answer.empty())return false;
  pts.clear();
  for(int a:answer){
   if(pts.size()>=2&&dir(pts[pts.size()-2],pts.back())==dir(pts.back(),a))pts.pop_back();
   pts.push_back(a);
  }
  return true;
 }
};
int main(int argc,char **argv){
 loadCopper();
 ifstream fixedRoutes("fixed.txt");
 string line;int n;while(getline(fixedRoutes,line)){istringstream(line)>>n;frozen.insert(n);}
 ifstream in(argv[1]);ofstream out(argv[2]);out<<fixed<<setprecision(6);
 int first=obs2.size();
 map<tuple<int,int,int>,vi> adj;
 map<int,set<int>> prot;
 for(auto &[n,v]:pads)for(auto &p:v)if(!p.drill)prot[n].insert(p.c+p.l*M);else for(int z=0;z<4;z++)prot[n].insert(p.c+z*M);
 vector<bool> visited(first,true);
 while(getline(in,line)){
  Shape a;istringstream ss(line);
  ss>>a.n>>a.l>>a.x>>a.y;
  bool lock=frozen.count(a.n)||a.l<0;
  if(a.l<0){
   a.r=a.x;a.s=a.y;ss>>a.rad;
   for(int z=0;z<4;z++)prot[a.n].insert(cell(a.x,a.y)+z*M);
  }else{
   ss>>a.r>>a.s>>a.rad;
   if(!lock)for(int c:{cell(a.x,a.y),cell(a.r,a.s)})adj[{a.n,a.l,c}].push_back(obs2.size());
  }
  if(lock)out<<line<<"\n";
  a.rad/=2.;add(a);visited.push_back(lock);
 }
 int end=obs2.size();for(int i=0;i<end;i++)indexItem(i);
 int changed=0;
 auto stop=[&](int n,int l,int c){
  auto &es=adj[{n,l,c}];if(es.size()!=2||prot[n].count(c+l*M))return true;
  return obs2[es[0]].rad!=obs2[es[1]].rad;
 };
 for(int pass=0;pass<2;pass++)for(int i=first;i<end;i++)if(!visited[i]){
  Shape a=obs2[i];int x=cell(a.x,a.y),y=cell(a.r,a.s);
  if(!stop(a.n,a.l,x))swap(x,y);
  if(!pass&&!stop(a.n,a.l,x))continue;
  Path p{a.n,a.l,a.rad,{x,y}};visited[i]=true;
  while(!stop(a.n,a.l,y)){
   auto &es=adj[{a.n,a.l,y}];int k=visited[es[0]]?es[1]:es[0];
   if(visited[k])break;
   Shape b=obs2[k];visited[k]=true;y=cell(b.x,b.y)+cell(b.r,b.s)-y;p.pts.push_back(y);
  }
  if(p.pts.size()>2&&p.pts.back()!=p.pts.front()&&p.step()){changed++;while(p.step());}
  for(int k=1;k<p.pts.size();k++){
   int q=p.pts[k-1],r=p.pts[k];if(r==q)continue;
   Shape h={a.n,a.l,fx(q),fy(q),fx(r),fy(r),a.rad};add(h);indexItem(obs2.size()-1);
   out<<a.n<<" "<<a.l<<" "<<fx(q)<<" "<<fy(q)<<" "<<fx(r)<<" "<<fy(r)<<" "<<2*a.rad<<"\n";
  }
 }
 cout<<"improved "<<changed<<" chains"<<endl;
}
