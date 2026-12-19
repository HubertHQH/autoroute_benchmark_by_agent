#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <algorithm>
#include <cmath>
#include <string>
#include <tuple>
using namespace std;
const int W=1500,H=1150,S=W*H,L=6,N=S*L;
const double g=.081;
int idx(double x,double y){return int(round((x-89.054)/g))+W*int(round((y-10.150)/g));}
double X(int i){return 89.054+(i%W)*g;}
double Y(int i){return 10.150+(i%S/W)*g;}
unsigned char vip[S];short block[N],via[S];
void mark(short &a,int n){if(!a)a=n;else if(a!=n)a=-1;}
void obstacle(double x,double y,double w,double h,int circ,int mask,double cl,int n,double drill=0){
 double r=circ?w:0;w-=r;h-=r;
 double b=r+max(.8,cl+.25);
 for(int j=max(0,int((y-h-b-10.150)/g));j<=min(H-1,int((y+h+b-10.150)/g));j++)
 for(int i=max(0,int((x-w-b-89.054)/g));i<=min(W-1,int((x+w+b-89.054)/g));i++){
 int p=i+j*W;
 double a=hypot(max(abs(X(p)-x)-w,0.),max(abs(Y(p)-y)-h,0.))-r;
 if(a<cl+.059)for(int l=0;l<L;l++)if(mask==3||(!l&&mask==1)||(l==5&&mask==2))mark(block[p+l*S],n);
 if(a<.15&&mask!=3)vip[p]=max<int>(vip[p],circ?(a+r<.05?1:3):2);
 if(a<max(cl+.201,.351))mark(via[p],(mask==3&&a<.35)?-1:n);
 }
}
struct Pad{int n,m,p;double x,y,w,h;};vector<Pad>A;
vector<int>nets[600];
int mv[]={1,W+1,W,W-1,-1,-W-1,-W,1-W};
