#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <vector>
#include <algorithm>
#include <queue>
#include <map>
#include <tuple>
#include <string>
#include <ctime>
using namespace std;
const int W=1101,H=901,M=W*H,L=4,N=L*M;
const double X=107.036328,Y=45.997157,S=.1;
int xx(int a){return a%W;}
int yy(int a){return a%M/W;}
double fx(int a){return X+xx(a)*S;}
double fy(int a){return Y+yy(a)*S;}
int cell(double x,double y){return int(round((y-Y)/S))*W+int(round((x-X)/S));}
struct Pad{
 int n,l,k;string r,num,name;
 double x,y,a,b,rad,drill;
 int c;
};
map<int,vector<Pad>> pads;
short obs[N],vo[M],goal[N];
int dista[N],prevv[N];
void mark(short &v,int n){if(v&&v!=n)v=-1;else v=n;}
void stamp(Pad &p){
 double a=p.a-p.rad,b=p.b-p.rad;
 for(int i=max(0,xx(p.c)-int(p.a/S)-7);i<=min(W-1,xx(p.c)+int(p.a/S)+7);i++)
 for(int j=max(0,yy(p.c)-int(p.b/S)-7);j<=min(H-1,yy(p.c)+int(p.b/S)+7);j++){
  int c=i+j*W;
  double u=abs(fx(c)-p.x),v=abs(fy(c)-p.y);
  double d=hypot(max(0.,u-a),max(0.,v-b))-p.rad;
  if(d<(p.rad<.04?.190:.187)||p.drill&&hypot(u,v)<p.drill/2+.305){
   for(int l=0;l<L;l++)if(l==p.l||p.drill)mark(obs[c+l*M],p.n);
  }
  if(d<.351||p.drill&&hypot(u,v)<p.drill/2+.476)mark(vo[c],(d<.15||p.drill)?-1:p.n);
 }
}
void readpads(){
 ifstream in("pads.txt");string line;
 while(getline(in,line)){
  Pad p; double th,dy,rr; int side;
  istringstream ss(line);
  ss>>p.n>>p.r>>p.num>>p.x>>p.y>>p.a>>p.b>>th>>p.k>>p.drill>>dy>>side>>rr>>p.name;
  if(int(th)%180)swap(p.a,p.b);
  p.drill=max(p.drill,dy);
  p.a/=2;p.b/=2;
  p.rad=(p.k==0||p.k==2)?min(p.a,p.b):(p.k==4?rr/1e6:0.);
  p.l=side==0?0:1;
  p.c=cell(p.x,p.y);
  if(!p.n)p.n=-1;
  stamp(p);
  if(p.n>0)pads[p.n].push_back(p);
 }
 for(int i=0;i<M;i++){
  int t=min({xx(i),W-1-xx(i),yy(i),H-1-yy(i)});
  if(t<3)for(int l=0;l<L;l++)obs[i+l*M]=-1;
  if(t<5)vo[i]=-1;
 }
}
