#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <cmath>
#include <queue>
#include <vector>
#include <tuple>
#include <random>
#include <map>
#include <ctime>
#include <cassert>
#include <sstream>
#include <iomanip>
using namespace std;
constexpr int S=20,W=122*S,H=77*S,A=W*H;
constexpr double R=.0762,V=.28;
int X(int i){return i%W;}
int Y(int i){return i%A/W;}
double x(int i){return X(i)/double(S)+59;}
double y(int i){return Y(i)/double(S)+99;}
int id(double a,double b){return lround((a-59)*S)+W*lround((b-99)*S);}
double sq(double a){return a*a;}
struct Pad{
 int n,z,o,i;double a,b,w,h,d,c;string ref;
};
vector<Pad>P;
vector<int> net[200];
short block[3*A],*via=block+2*A;
bool bad(short k,int n){return k&&k!=n;}
void mark(short &q,int n){q=bad(q,n)||!n?-1:n;}
void add(double a,double b,int z,int n,double w,double h,double r,double c,double drill,bool pad){
 int i=id(a,b);
 int rx=ceil(S*(w+r+.75)),ry=ceil(S*(h+r+.75));
 for(int j=-ry;j<=ry;j++)for(int k=-rx;k<=rx;k++){
  int q=i+j*W+k;if(q<0||q>=A)continue;
  double dx=abs(x(q)-a),dy=abs(y(q)-b);
  double dist=sqrt(sq(max(0.,dx-w))+sq(max(0.,dy-h)))-r;
  if(dist<c+R+.0029|| (drill&&sq(dx)+sq(dy)<sq(drill/2+.25+R+.0029))){
   if(z!=1)mark(block[q],n);
   if(z!=0)mark(block[q+A],n);
  }
  if(dist<c+V+.001||(drill&&sq(dx)+sq(dy)<sq(drill/2+.25+V+.001)))mark(via[q],n);
  if((pad&&dist<.26)||(drill&&sq(dx)+sq(dy)<sq(drill/2+.42)))via[q]=-1;
 }
}
void init(){
 ifstream f("pads.txt");Pad p;
 while(f>>p.n>>p.a>>p.b>>p.z>>p.w>>p.h>>p.o>>p.d>>p.c>>p.ref){
  p.i=id(p.a,p.b);
  net[p.n].push_back(P.size());P.push_back(p);
  double r=p.o?min(p.w,p.h)/2:0;
  add(p.a,p.b,p.z,p.n,p.w/2-r,p.h/2-r,r,p.c,p.d,true);
 }
 for(int i=0;i<A;i++){
  double a=x(i),b=y(i);
  if(a<60.85||a>179.15||b<100.85||b>174.15||(a<61.94&&b>153&&b<169)||(a>177.5&&b>120&&b<128)||sq(max(0.,abs(a-120)-56))+sq(max(0.,abs(b-137.5)-33.5))>sq(3.1))
   block[i]=block[i+A]=via[i]=-1;
 }
}
