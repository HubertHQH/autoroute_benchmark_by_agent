#include <algorithm>
#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <map>
#include <set>
#include <iomanip>
#include <sstream>
using namespace std;
struct Pt{
 double x,y;
 Pt operator-(Pt b)const{return {x-b.x,y-b.y};}
 Pt operator+(Pt b)const{return {x+b.x,y+b.y};}
 Pt operator*(double t)const{return {x*t,y*t};}
 double dot(Pt b)const{return x*b.x+y*b.y;}
 double len()const{return sqrt(dot(*this));}
};
double pd(Pt p,Pt a,Pt b){
 Pt d=b-a;double z=d.dot(d);
 if(z<1e-16)return (p-a).len();
 return (p-a-d*clamp((p-a).dot(d)/z,0.,1.)).len();
}
struct Ob{
 int n,mask;Pt a,b;
 double r;
 bool box,via;
 double l,t,u,v;
 Ob(int net,int m,Pt p,Pt q,double radius,bool rect=false,bool drill=false):n(net),mask(m),a(p),b(q),r(radius),box(rect),via(drill){
 l=min(p.x,q.x);t=min(p.y,q.y);u=max(p.x,q.x);v=max(p.y,q.y);
 }
 double near(Pt p,Pt q)const{
  if(!box)return min({pd(a,p,q),pd(b,p,q),pd(p,a,b),pd(q,a,b)})-r;
  auto d=[&](Pt x){
   double dx=max({l-x.x,x.x-u,0.}),dy=max({t-x.y,x.y-v,0.});
   return sqrt(dx*dx+dy*dy);
  };
  return min({d(p),d(q),pd({l,t},p,q),pd({l,v},p,q),pd({u,t},p,q),pd({u,v},p,q)})-r;
 }
};
vector<Ob> all;
int cat[2000];
string names[2000];
set<int> mainpower={115,328,500,641,643,761,763,438,787,635,788,196,261,270,403,404,623,137,179,105,106,499};
set<int> power={87,99,1,112,117,185,498,98,108,109,110,111,479,482,483,484,485,134,133,321,636,138,139,177,759,760,762,642,358,1250};
double goal(int n,int z){
 if(cat[n]>=3)return z==0||z==7?.155:.16;
 if(mainpower.count(n))return (n==438||n==761||n==641||n==643||n==763||n==328||n==115||n==500)?.8:.45;
 if(power.count(n))return n==1||n==99||n==87?.30:.24;
 if(cat[n]==1)return .18;
 return .125;
}
struct Line{int n,z;Pt a,b;double w;int idx;};
vector<Line> lines;
double clearance(int a,int b,bool tr){
 int k=cat[a],h=b<0?0:cat[b];
 if(b<0)return .012;
 if(k==1&&h==0||k==0&&h==1)return .5;
 if(tr&&(k==2||h==2||k==3||h==3))return .2;
 return .125;
}
map<int,double> len,area;
int main(int argc,char**argv){
 ifstream pads("pads.txt");
 int n,m,s,z;double l,t,r,b,x,y;string c,ref,num,name;
 while(pads>>n>>m>>s>>l>>t>>r>>b>>x>>y>>c>>ref>>num>>name){
   if(n>0){
    cat[n]=c=="Default"?0:c=="PoE"?1:c.find("100Ohm")!=string::npos?2:c.find("PCIE")!=string::npos||c.find("2.0")!=string::npos?4:3;
    names[n]=name;
   }
   double d=(s==0||s==2)?min(r-l,b-t)/2:0.;
   all.emplace_back(n,m,Pt{l+d,t+d},Pt{r-d,b-d},d,true);
 }
 ifstream in(argv[1]);
 string row;double w;Pt p,q;
 while(getline(in,row)){
   stringstream ss(row);
   if(!(ss>>n>>z>>p.x>>p.y>>q.x>>q.y>>w))continue;
   lines.push_back({n,z,p,q,w,(int)all.size()});
   all.emplace_back(n,z==8?255:1<<z,p,z==8?p:q,w/2,false,z==8);
 }
 vector<int> seq;
 for(int i=0;i<lines.size();i++)if(lines[i].z!=8)seq.push_back(i);
 stable_sort(seq.begin(),seq.end(),[](int i,int j){
  auto rank=[](Line&a){return cat[a.n]>1?5.:goal(a.n,a.z);};
  return rank(lines[i])>rank(lines[j]);
 });
 for(int i:seq){
   auto&a=lines[i];int n=a.n;auto&item=all[a.idx];
   double target=goal(n,a.z);if(target<=.125)continue;
   if((a.z==3||a.z==4)&&n!=87&&n!=99&&target>.2)target=.2;
   double radius=min({target/2,item.l-29.75-.401,149.75-item.u-.401,item.t-68.75-.401,128.75-item.v-.401});
   for(auto&ob:all){
     if(!(item.mask&ob.mask)||ob.n==n)continue;
     double buffer=radius+ob.r+.505;
     if(item.u<ob.l-buffer||item.l>ob.u+buffer||item.t>ob.v+buffer||item.v<ob.t-buffer)continue;
     double gap=clearance(n,ob.n,!ob.box&&!ob.via);
     radius=min(radius,ob.near(item.a,item.b)-gap-.0007);
     if(radius<.07)break;
   }
   for(double wid:{.8,.6,.5,.45,.4,.35,.30,.275,.25,.24,.225,.20,.18,.16,.155,.15,.14,.125}){
    if(wid<=2*radius+1e-8){a.w=wid;break;}
   }
   item.r=a.w*.5;
 }

 vector<Line> result;
 for(auto&a:lines){
   auto diff=a.b-a.a;
   double d=diff.len();
   int n=a.n;
   bool eligible=mainpower.count(n)||n==99||n==87;
   if(!eligible||a.z==8||a.z==4||a.z==3||d<1.9||a.w>=goal(n,a.z)-.05){
    result.push_back(a);continue;
   }
   int steps=max(2,int(d/.42));
   vector<double> widths(steps,a.w);
   int mask=1<<a.z;
   for(int j=0;j<steps;j++){
    Ob item(n,mask,a.a+diff*(double(j)/steps),a.a+diff*(double(j+1)/steps),a.w/2);
    double radius=min({goal(n,a.z)/2,item.l-29.75-.401,149.75-item.u-.401,item.t-68.75-.401,128.75-item.v-.401});
    for(auto&ob:all){
     if(!(mask&ob.mask)||ob.n==n)continue;
     double buffer=radius+ob.r+.505;
     if(item.u<ob.l-buffer||item.l>ob.u+buffer||item.t>ob.v+buffer||item.v<ob.t-buffer)continue;
     double gap=clearance(n,ob.n,!ob.box&&!ob.via);
     radius=min(radius,ob.near(item.a,item.b)-gap-.002);
     if(radius<a.w*.5+.028)break;
    }
    for(double wid:{.8,.5,.4,.3,.25,.20}){
     if(wid<=2*radius&&wid>=a.w+.045){widths[j]=wid;break;}
    }
   }
   for(int j=0;j<steps;j++){
    widths[j]=min(widths[j],max(j?widths[j-1]:a.w,j+1<steps?widths[j+1]:a.w));
   }
   for(int j=0;j<steps;){
    int u=j+1;
    while(u<steps&&widths[u]==widths[j])u++;
    Pt p=a.a+diff*(double(j)/steps),q=a.a+diff*(double(u)/steps);
    result.push_back({n,a.z,p,q,widths[j],0});
    if(widths[j]>a.w)all.emplace_back(n,mask,p,q,widths[j]*.5);
    j=u;
   }
 }
 lines.swap(result);
 ofstream out(argv[2]);out<<fixed<<setprecision(6);
 for(auto&a:lines){
   out<<a.n<<" "<<a.z<<" "<<a.a.x<<" "<<a.a.y<<" "<<a.b.x<<" "<<a.b.y<<" "<<a.w<<"\n";
   if(a.z==8)continue;
   int group=mainpower.count(a.n)?7:power.count(a.n)?6:cat[a.n];
   len[group]+=(a.b-a.a).len();area[group]+=(a.b-a.a).len()*a.w;
 }
 for(auto&[g,l]:len)cerr<<g<<" length "<<l<<" avg width "<<area[g]/l<<endl;
}
