#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>
#include <algorithm>
#include <vector>
#include <set>
#include <map>
#include <string>
using namespace std;
struct Pt{
 double x,y;
 Pt operator-(Pt a)const{return{x-a.x,y-a.y};}
 Pt operator+(Pt a)const{return{x+a.x,y+a.y};}
 Pt operator*(double k)const{return{x*k,y*k};}
 double dot(Pt a)const{return x*a.x+y*a.y;}
 double size()const{return sqrt(dot(*this));}
};
struct Line{Pt p,q;
 double dist(Pt a)const{
 Pt v=q-p;
 double t=v.dot(v);
 if(t==0)return (a-p).size();
 return ((a-p)-v*clamp((a-p).dot(v)/t,0.,1.)).size();}
 double dist(Line a)const{
 return min(min(dist(a.p),dist(a.q)),min(a.dist(p),a.dist(q)));
 }
 double len()const{return (q-p).size();}
};
struct Shape{
 Line l;double r,extra;int n,mask;
};
int lm(int l){return 1<<l;}
struct Item{Line l;int n,a,b,i=-1;double w=.097;};
vector<Item>all;
vector<Shape>geo;
map<int,vector<int>>nearby;
void geoadd(Shape s){
 int i=geo.size();geo.push_back(s);
 auto [p,q]=s.l;double r=s.r+s.extra+.4;
 for(int x=int(min(p.x,q.x)-r);x<=int(max(p.x,q.x)+r);x++)for(int y=int(min(p.y,q.y)-r);y<=int(max(p.y,q.y)+r);y++)
 nearby[x*200+y].push_back(i);
}
void rect(double x,double y,double w,double h,int n,int m,double c){
 Pt a{x-w,y-h},b{x+w,y-h},d{x-w,y+h},e{x+w,y+h};
 for(Line line:vector<Line>{{a,b},{b,e},{e,d},{d,a}})geoadd({line,0,c,n,m});
}
set<int>mainrails={1,4,6,9,40,48,54,298,466};
set<int>power={2,10,14,16,17,34,35,36,41,45,47,50,53,56,69,74,307,308,309,310,311,313,314,315,461};
set<int>hs={12,13,19,26,20,27,82,83,92,93,103,104,105,106,107,108,109,110,129,130,138,152,176,177,191,203,198,212,208,221,238,246,289,290,295,296,305,306,318,319,320,321,322,323,384,385,386,387,388,389,390,391,392,393,394,395,396,397,471,472,473,474};
double goal(int n){
 if(mainrails.count(n))return n==6?.3:.4;
 if(power.count(n))return n==2?.22:.25;
 if(hs.count(n)||(n>=190&&n<=262))return .097;
 return .127;
}
int main(int argc,char**argv){
 ifstream pi("pad");int n,m,c;double x,y,w,h,cl,dr;string ref,num;
 while(pi>>n>>x>>y>>w>>h>>c>>m>>cl>>dr>>ref>>num){
 if(!m)continue;
 int mask=m==3?63:(m==1?1:32);
 if(m==3)cl=max(cl,.25);
 if(c)geoadd({{{x,y},{x,y}},w,cl,n,mask});
 else rect(x,y,w,h,n,mask,cl);
 }
 for(int i=0;i<=1;i++){
 ifstream e(i?"edge":"mask");while(e>>x>>y>>w>>h){
 geoadd({{{x,y},{w,h}},i?0:.508,i?.5:.12,0,i?63:32});
 }}
 ifstream t(argv[1]);Line a;int l,z;
 vector<int>order;
 while(t>>n>>a.p.x>>a.p.y>>l>>a.q.x>>a.q.y>>z){
 string rest;getline(t,rest);
 if(l!=z){
 all.push_back({a,n,l,z});
 geoadd({a,.1,.25,n,63});continue;
 }
 int k=goal(n)>=.2?max(1,int(a.len()/.48)):1;
 auto at=[&](int j)->Pt{return a.p+(a.q-a.p)*(double(j)/k);};
 for(int j=0;j<k;j++){
 Line b{at(j),at(j+1)};
 order.push_back(all.size());all.push_back({b,n,l,z,int(geo.size())});
 geoadd({b,.0485,.127,n,1<<l});
 }}
 stable_sort(order.begin(),order.end(),[](int i,int j){return goal(all[i].n)>goal(all[j].n);});
 vector<int>seen(geo.size(),-1);
 map<double,double>dist,pd;
 for(int i:order){
 auto &s=all[i];double maxw=goal(s.n);
 if(argc>3&&maxw>.127)maxw=min(maxw,atof(argv[3]));
 if(s.l.len()<.16)maxw=min(maxw,.18);
 auto [p,q]=s.l;
 if(maxw>.097){
 for(int x=int(min(p.x,q.x));x<=int(max(p.x,q.x));x++)for(int y=int(min(p.y,q.y));y<=int(max(p.y,q.y));y++){
 for(int j:nearby[x*200+y]){
 auto &g=geo[j];
 if(g.n==s.n||!(g.mask&(1<<s.a))||seen[j]==i)continue;
 seen[j]=i;
 maxw=min(maxw,2*(g.l.dist(s.l)-g.r-g.extra-.0015));
 }}}
 for(double v:{.127,.16,.2,.22,.25,.3,.4})if(v<=maxw+.0000001)s.w=v;
 geo[s.i].r=s.w/2;
 dist[s.w]+=s.l.len();if(mainrails.count(s.n)||power.count(s.n))pd[s.w]+=s.l.len();
 }
 ofstream out(argv[2]);out.precision(10);
 for(int i=0;i<all.size();i++){
 auto s=all[i];
 if(s.a==s.b)while(i+1<all.size()){
 auto &q=all[i+1];
 if(q.a!=s.a||q.b!=s.b||s.n!=q.n||s.w!=q.w||(s.l.q-q.l.p).size()>1e-5)break;
 Pt u=s.l.q-s.l.p,v=q.l.q-q.l.p;
 if(u.dot(v)<0||abs(u.x*v.y-u.y*v.x)>1e-7)break;
 s.l.q=q.l.q;i++;
 }
 out<<s.n<<" "<<s.l.p.x<<" "<<s.l.p.y<<" "<<s.a<<" "<<s.l.q.x<<" "<<s.l.q.y<<" "<<s.b<<" "<<s.w<<"\n";
 }
 for(auto [w,d]:dist)cerr<<w<<" total "<<d<<" power "<<pd[w]<<endl;
}
