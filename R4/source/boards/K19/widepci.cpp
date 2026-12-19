#include <cmath>
#include <vector>
#include <cstdio>
#include <algorithm>
using namespace std;
struct Item{int n,z,x,y,a,b;double r;};
vector<Item> tracks;
struct Pad{int n,l;double x,y,w,h,r,u;};
vector<Pad> pads;
double dist(double x,double y,Item t){
 double dx=t.a-t.x,dy=t.b-t.y;
 if(t.z==2)return hypot(x-t.x,y-t.y);
 double u=clamp(((x-t.x)*dx+(y-t.y)*dy)/(dx*dx+dy*dy),0.,1.);
 return hypot(x-t.x-u*dx,y-t.y-u*dy);
}
int main(int argc,char**argv){
 auto f=fopen("pins","r");Pad p;
 while(fscanf(f,"%d%lf%lf%lf%lf%d%lf%lf",&p.n,&p.x,&p.y,&p.w,&p.h,&p.l,&p.r,&p.u)==8)pads.push_back(p);
 f=fopen(argv[1],"r");Item t;
 while(fscanf(f,"%d%d%d%d%d%d",&t.n,&t.z,&t.x,&t.y,&t.a,&t.b)==6){
 t.r=t.z==2?4:1;tracks.push_back(t);}
 auto o=fopen(argv[2],"w");
 for(auto &s:tracks){
 if(s.z==3&&s.n==2)s.r=3; if(s.z<2&&(s.n==2||s.n==3||s.n==6||s.n==116||s.n==119||s.n==203)){
 double gap=5;
 for(auto t:tracks)if(t.n!=s.n&&(t.z==2||t.z==s.z)){
 double d=min(dist(s.x,s.y,t),dist(s.a,s.b,t));
 d=min(d,dist(t.x,t.y,s));if(t.z!=2)d=min(d,dist(t.a,t.b,s));
 gap=min(gap,d-t.r);}
 for(auto p:pads)if(p.n!=s.n&&(p.l&(1<<s.z))){
 int m=max(abs(s.x-s.a),abs(s.y-s.b));
 if(abs(p.x*10-s.x)>m+60||abs(p.y*10-s.y)>m+60)continue;
 for(int j=0;j<=m;j++){
 double x=s.x+(s.a-s.x)*j/m,y=s.y+(s.b-s.y)*j/m;
 gap=min(gap,hypot(max(0.,abs(x-10*p.x)-5*p.w+10*p.r),max(0.,abs(y-10*p.y)-5*p.h+10*p.r))-10*p.r-.09);
 }}
 for(double r:{2.,1.5,1.25})if(gap>=r+2.001){s.r=r;break;}
 }
 fprintf(o,"%d %d %d %d %d %d %d\n",s.n,s.z,s.x,s.y,s.a,s.b,int(200*s.r));
 }
 fclose(o);
}

