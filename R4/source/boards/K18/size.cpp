#include "base.h"
#include <numeric>
struct Shape{
 int n,l;
 double x,y,r,s,rad;
 double low,high,up,down;
 bool rect=false;
 void box(){
  low=min(x,r);high=max(x,r);up=min(y,s);down=max(y,s);
 }
 double pt(double u,double v) const{
  if(rect)return hypot(max({0.,low-u,u-high}),max({0.,up-v,v-down}));
  double a=r-x,b=s-y;
  double k=(a==0&&b==0)?0:min(1.,max(0.,((u-x)*a+(v-y)*b)/(a*a+b*b)));
  return hypot(u-x-a*k,v-y-b*k);
 }
 double dist(const Shape&b) const{
  if(n==b.n||l>=0&&b.l>=0&&l!=b.l||low>b.high+2+b.rad||b.low>high+2+b.rad||up>b.down+2+b.rad||b.up>down+2+b.rad)return 2.;
  double d=min({pt(b.x,b.y),pt(b.r,b.s),b.pt(x,y),b.pt(r,s)});
  if(b.rect)d=min({d,pt(b.r,b.y),pt(b.x,b.s)});
  return d-b.rad;
 }
};
vector<Shape> obs2;
void add(Shape a){a.box();obs2.push_back(a);}
double target(int n){
 switch(n){
  case 42:case 55:case 76:case 224:return 1.2;
  case 463:case 575:case 576:case 579:case 582:case 583:case 584:case 586:case 587:case 588:case 589:case 625:case 628:case 550:case 551:return .64;
  case 5:case 459:return .28;
  case 66:case 460:case 461:case 465:case 273:case 641:case 602:case 633:case 640:return .35;
  case 2:case 521:case 529:case 530:case 531:case 652:case 653:return .25;
  case 6:case 7:return .15;
 }
 if(n>=332&&n<=353||n>=648&&n<=651||n>=68&&n<=71||n>=393&&n<=396)return .182;
 if(n>=44&&n<=51||n>=488&&n<=500||n>=519&&n<=527||n>=663&&n<=670)return .14;
 return .1;
}
int main(int argc,char **argv){
 readpads();
 ifstream in("pads.txt");string line;
 while(getline(in,line)){
  Pad p;double th,dy,rr;int side;
  istringstream ss(line);
  ss>>p.n>>p.r>>p.num>>p.x>>p.y>>p.a>>p.b>>th>>p.k>>p.drill>>dy>>side>>rr>>p.name;
  if(int(th)%180)swap(p.a,p.b),swap(p.drill,dy);
  p.a/=2;p.b/=2;
  double r=(p.k==0||p.k==2)?min(p.a,p.b):(p.k==4?rr/1e6:0.);
  p.l=side==0?0:1;
  add({p.n,p.drill?-1:p.l,p.x-p.a+r,p.y-p.b+r,p.x+p.a-r,p.y+p.b-r,r,0,0,0,0,true});
  if(p.drill){
   r=min(p.drill,dy)/2;
   add({p.n,-1,p.x-p.drill/2+r,p.y-dy/2+r,p.x+p.drill/2-r,p.y+dy/2-r,r+.125});
  }
 }
 int first=obs2.size();
 ifstream f(argv[1]);ofstream out(argv[2]);
 out<<fixed<<setprecision(6);
 vector<int> todo;
 while(getline(f,line)){
  Shape a;istringstream ss(line);
  ss>>a.n>>a.l>>a.x>>a.y;
  if(a.l<0){a.r=a.x;a.s=a.y;a.rad=.225;}
  else{ss>>a.r>>a.s;a.rad=.05;todo.push_back(obs2.size());}
  add(a);
 }
 stable_sort(todo.begin(),todo.end(),[](int i,int j){return target(obs2[i].n)>target(obs2[j].n);});
 for(int i:todo){
  Shape&a=obs2[i];
  double maxWidth=target(a.n);
  if(maxWidth<=.1)continue;
  double room=min({a.low-107,217-a.high,a.up-46,136-a.down})-.12;
  for(auto &b:obs2)room=min(room,a.dist(b)-.125);
  for(double k:{1.2,1.,.8,.64,.5,.4,.35,.3,.28,.25,.22,.2,.182,.16,.15,.14,.125,.115,.11,.10}){
   if(k<=maxWidth&&k*.5<=room-0.0005){a.rad=k/2;break;}
  }
 }
 map<double,double> lengths;
 map<int,double> drill;
 for(int i=first;i<obs2.size();i++){
  Shape &a=obs2[i];
  if(a.l>=0)continue;
  drill[i]=.2;
  if(a.n!=459&&a.n!=465&&a.n!=460&&a.n!=461&&a.n!=463&&a.n!=224&&a.n!=602&&a.n!=273&&a.n!=641&&a.n!=66&&a.n!=5)continue;
  if((a.x>147&&a.x<185&&a.y>84&&a.y<109)||(a.x>135&&a.x<186&&a.y>66&&a.y<81))continue;
  bool trunk=a.n==224||a.n==463||a.n!=5&&a.x<133||a.n==602&&a.y>109;
  double cap=trunk?.35:.25;
  double room=2,padgap=2;
  for(int j=0;j<obs2.size();j++){
    if(i==j)continue;
    auto &b=obs2[j];
    if(a.n!=b.n){room=min(room,a.dist(b)-.126);}
    else if(j<first){
     auto dummy=b;dummy.n=-1;
     padgap=min(padgap,a.dist(dummy));
    }else if(b.l<0)room=min(room,hypot(a.x-b.x,a.y-b.y)-b.rad-.025);
  }
  for(double hole:{.35,.3,.25}){
    double r=hole*.5+.15;
    if(hole<=cap&&room>=r&&padgap>=.075+hole/2){
     a.rad=r;drill[i]=hole;break;
    }
  }
 }
 for(int i=first;i<obs2.size();i++){
  Shape&a=obs2[i];out<<a.n<<" "<<a.l<<" "<<a.x<<" "<<a.y;
  if(a.l<0)out<<" "<<a.rad*2<<" "<<drill[i];
  if(a.l>=0){
   out<<" "<<a.r<<" "<<a.s<<" "<<a.rad*2;
   lengths[a.rad*2]+=hypot(a.x-a.r,a.y-a.s);
  }
  out<<"\n";
 }
 for(auto [w,d]:lengths)cout<<w<<" "<<d<<endl;
}
