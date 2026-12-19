#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <iomanip>
using namespace std;
struct Item{
 int n,l,id;
 double x,y,u,v,rad,goal,g,w;
 int pad=0;
 double dist(double a,double b)const{
 double dx=u-x,dy=v-y;
 if(pad)return hypot(max(0.,abs(a-x)-u),max(0.,abs(b-y)-v));
 double h=dx*dx+dy*dy;
 if(h<1e-14)return hypot(x-a,y-b);
 double t=clamp(((a-x)*dx+(b-y)*dy)/h,0.,1.);
 return hypot(a-x-t*dx,b-y-t*dy);
 }
 double distance(const Item&b)const{
 double d=min(b.dist(x,y),b.dist(u,v));
 if(b.pad){
 for(int i:{-1,1})for(int j:{-1,1})d=min(d,dist(b.x+b.u*i,b.y+b.v*j));
 }else d=min({d,dist(b.x,b.y),dist(b.u,b.v)});
 return d;
 }
};
vector<Item> a;
vector<int> bucket[230][230];
vector<vector<int>> lines;
void add(Item q){
 int i=a.size();a.push_back(q);
 double x=q.x,y=q.y,u=q.u,v=q.v;
 if(q.pad)x-=u,y-=v,u+=q.x,v+=q.y;
 for(int j=int(min(x,u)-1);j<=int(max(x,u)+1);j++)
 for(int k=int(min(y,v)-1);k<=int(max(y,v)+1);k++)bucket[j][k].push_back(i);
}
int main(){
 ifstream f("sizes");
 int cnt,pad;
 f>>cnt;
 for(int i=0;i<cnt;i++){
 Item b;
 f>>b.n>>b.l>>b.x>>b.y>>b.u>>b.v>>b.rad>>b.g>>pad;
 b.id=-1;b.pad=1;b.w=b.goal=b.rad*2;
 add(b);
 }
 int idx=0;
 Item b;
 while(f>>b.n>>b.l>>b.x>>b.y>>b.u>>b.v>>b.w>>b.goal>>b.g){
 b.pad=0;b.rad=b.w*.5;b.id=idx++;
 double length=hypot(b.x-b.u,b.y-b.v);
 int parts=b.l<0?1:max(1,(int)ceil(length/.285));
 vector<int> line;
 for(int j=0;j<parts;j++){
 double dx=(b.u-b.x)/parts,dy=(b.v-b.y)/parts;
 Item t=b;
 t.x+=j*dx;t.y+=j*dy;
 t.u=b.x+(j+1)*dx;t.v=b.y+(j+1)*dy;
 line.push_back(a.size());add(t);
 }
 lines.push_back(line);
 }
 for(int pass=0;pass<2;pass++){
 for(auto&r:a)if(!r.pad&&r.w<r.goal-1e-6){
 double limit=r.goal;
 auto &bin=bucket[int((r.x+r.u)*.5)][int((r.y+r.v)*.5)];
 for(int i:bin){
 auto &q=a[i];if(r.l!=-1&&q.l!=-1&&r.l!=q.l)continue;
 if(q.n==r.n){
 if(q.pad&&q.l>=0&&q.dist((r.x+r.u)*.5,(r.y+r.v)*.5)<q.rad+.08)limit=min(limit,2*(min(q.u,q.v)+q.rad));
 continue;
 }
 double dist=r.distance(q)-max(r.g,q.g);
 double cap=2*dist-.007;
 double available=cap-q.w;
 if(pass==0&&q.goal>q.w+1e-5){
 double share=clamp((cap-r.w-q.w)/(r.goal-r.w+q.goal-q.w),0.,1.);
 available=r.w+share*(r.goal-r.w);
 }
 limit=min(limit,available);
 if(limit<=r.w)break;
 }
 double best=r.w;
 for(double d:{.12,.13,.148,.16,.18,.2,.22,.25,.28,.3,.35,.4,.45,.5,.6,.7,.8,1.,1.2}){
 if(d<limit+.000001&&d>best&&d<r.goal*.96)best=d;
 }
 if(limit>=r.goal-.00001)best=r.goal;
 r.w=max(best,r.w);
 }
 }
 ofstream out("sized");out<<setprecision(12);
 for(auto&line:lines){
 auto&r=a[line[0]];
 int m=line.size();
 double minimum=5.;
 for(int i:line)minimum=min(minimum,a[i].w);
 if(m<=4||minimum>=r.goal*.92){for(int i:line)a[i].w=minimum;}
 else{
 // Width terraces must have enough longitudinal run for manufacturing
 vector<double> w(m,minimum);
 int run=r.goal<.4?4:3;
 for(int j=0;j+run<=m;j++){
 double lo=5.;
 for(int k=0;k<run;k++)lo=min(lo,a[line[j+k]].w);
 for(int k=0;k<run;k++)w[j+k]=max(w[j+k],lo);
 }
 for(int j=0;j<m;j++)a[line[j]].w=w[j];
 for(int j=0;j<m;){
 int k=j+1;while(k<m&&abs(w[k]-w[j])<1e-7)k++;
 if(k-j<run){
 double left=j==0?5:w[j-1],right=k==m?5:w[k];
 double width=min(left,right);
 if(width<w[j])for(int s=j;s<k;s++)a[line[s]].w=width;
 }
 j=k;
 }
 }
 for(int j=0;j<m;){
 int k=j+1;
 auto &s=a[line[j]];
 while(k<m&&abs(a[line[k]].w-s.w)<1e-7)k++;
 auto &t=a[line[k-1]];
 out<<s.id<<" "<<s.n<<" "<<s.l<<" "<<s.x<<" "<<s.y<<" "<<t.u<<" "<<t.v<<" "<<s.w<<"\n";j=k;
 }
 }
}
