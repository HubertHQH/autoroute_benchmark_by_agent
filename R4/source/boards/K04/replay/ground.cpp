#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <cmath>
#include <string>
using namespace std;
// Conservative envelope of a path of specified width inside a ground zone.
const double s=.08,ox=79,oy=34;
const int W=1460,H=1250,L=W*H;
bool blocked[2*L];int parent[2*L];
int root(int i){while(i!=parent[i]){parent[i]=parent[parent[i]];i=parent[i];}return i;}
void join(int i,int j){parent[root(i)]=root(j);}
int pt(double x,double y,int z){return lround((x-ox)/s)+W*lround((y-oy)/s)+z*L;}
int main(int argc,char**argv){
 double radius=atof(argv[2])/2;
 for(int i=0;i<2*L;i++){
  int a=i%W,b=i%L/W;
  double x=ox+a*s,y=oy+b*s;
  blocked[i]=x<79.98+radius||x>194.33-radius||y<34.90+radius||y>132.74-radius;
  parent[i]=i;
 }
 auto mark=[](int i,int z){if(z!=1)blocked[i]=true;if(z!=0)blocked[i+L]=true;};
 ifstream p("pads");int n,z;double x,y,w,h,r;string ref;
 vector<int> ids;int ix=0;
 while(p>>n>>x>>y>>w>>h>>r>>z>>ref){
  if(n==100){
   if(z==2){ids.push_back(ix);ids.push_back(pt(x,y,0));join(pt(x,y,0),pt(x,y,1));}
  }else{
   for(int u=-40;u<=40;u++)for(int v=-65;v<=65;v++){
    int i=pt(x,y,0)+u+v*W;if(i<0||i>=L)continue;
    if(hypot(max(0.,abs(ox+i%W*s-x)-w/2+r),max(0.,abs(oy+i/W*s-y)-h/2+r))<r+.293+radius)mark(i,z);
   }
  }ix++;
 }
 ifstream f(argv[1]);double a,b;
 while(f>>n>>z>>x>>y>>a>>b>>w)if(n!=100){
  int count=ceil(hypot(a-x,b-y)/s)+1;
  double R=(z==2?.45:w/2)+.293+radius;
  int box=ceil(R/s)+1;
  for(int t=0;t<=count;t++){
   double xx=x+t*(a-x)/count,yy=y+t*(b-y)/count;
   for(int u=-box;u<=box;u++)for(int v=-box;v<=box;v++){
    int i=pt(xx,yy,0)+u+v*W;
    if(i>=0&&i<L){
     double dx=ox+i%W*s-xx,dy=oy+i/W*s-yy;
     if(dx*dx+dy*dy<R*R)mark(i,z);
    }
   }
  }
 }
 for(int i=W;i<2*L;i++)if(!blocked[i]){
  if(!blocked[i-1])join(i,i-1);
  if(!blocked[i-W])join(i,i-W);
 }
 for(int i=0;i<ids.size();i+=2)cout<<ids[i]<<" "<<root(ids[i+1])<<endl;
}
