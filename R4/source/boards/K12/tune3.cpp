#include "grid.h"
struct P{
 double x,y;
 P operator-(P p)const{return {x-p.x,y-p.y};}
 P operator+(P p)const{return {x+p.x,y+p.y};}
 P operator*(double k)const{return {x*k,y*k};}
 double dot(P p)const{return x*p.x+y*p.y;}
 double cross(P p)const{return x*p.y-y*p.x;}
 double len()const{return sqrt(dot(*this));}
};
struct L{
 P a,b;
 double d(P p)const{
  P v=b-a,r=p-a;
  return (r-v*clamp(r.dot(v)/max(1e-20,v.dot(v)),0.,1.)).len();
 }
 double d(L l)const{
  P v=b-a,w=l.b-l.a;
  if(v.cross(l.a-a)*v.cross(l.b-a)<0&&w.cross(a-l.a)*w.cross(b-l.a)<0)return 0;
  return min({d(l.a),d(l.b),l.d(a),l.d(b)});
 }
 double len()const{return (b-a).len();}
};
struct Wire{
 int n,z;L l;double w=.127;
};
struct Barrier{int n,z;L l;double limit;};
vector<Wire> tracks;
vector<Barrier> obs;
double clearance(L line,int n,int z){
 double r=.36;
 for(auto p:{line.a,line.b})r=min({r,p.x-94.605,187.575-p.x,p.y-61.925,111.715-p.y});
 double x0=min(line.a.x,line.b.x),x1=max(line.a.x,line.b.x),y0=min(line.a.y,line.b.y),y1=max(line.a.y,line.b.y);
 for(const auto &o:obs){
  if(o.n==n||!(o.z>>z&1))continue;
  double safe=r+o.limit;
  if(min(o.l.a.x,o.l.b.x)>x1+safe||max(o.l.a.x,o.l.b.x)<x0-safe||min(o.l.a.y,o.l.b.y)>y1+safe||max(o.l.a.y,o.l.b.y)<y0-safe)continue;
  r=min(r,line.d(o.l)-o.limit);
 }
 for(const auto&w:tracks){
  if(n==w.n||z!=w.z)continue;
  auto l=w.l;
  if(min(l.a.x,l.b.x)>x1+.9||max(l.a.x,l.b.x)<x0-.9||min(l.a.y,l.b.y)>y1+.9||max(l.a.y,l.b.y)<y0-.9)continue;
  r=min(r,line.d(l)-.129-w.w/2);
 }
 return max(.127,r*2);
}
double cap(int n){
 switch(n){
 case 151:case 152:case 153:case 154:case 155:case 164:case 165:return .6;
 case 2:case 3:case 4:case 5:case 38:case 251:return .45;
 case 1:case 13:case 250:case 258:case 262:case 169:case 304:return .30;
 default:return .127;
 }
}
int main(int argc,char**argv){
 init();
 for(auto &p:a){
  double x=p.x,y=p.y,u=p.w/2-p.r,v=p.h/2-p.r;
  P corners[]={{x-u,y-v},{x-u,y+v},{x+u,y+v},{x+u,y-v}};
  for(int i=0;i<4;i++)obs.push_back({p.n,p.l,{corners[i],corners[(i+1)%4]},p.r+p.c+.003});
 }
 auto mask=[&](double x,double y,double u,double v,double r,int z){
  obs.push_back({-1,z,{{x-u,y-v},{x+u,y+v}},r+.07});
 };
 mask(152.281,97.361,0,1,.6,8);mask(149.472,78.311,0,1,.6,8);mask(109.809,80.532,0,1,.6,8);
 mask(164.854,73.9,2,0,.6,8);mask(160.155,67.1,0,2,.6,8);mask(155.68,67.1,0,2,.6,8);
 mask(138.48,87.8,0,.2,.06,1);mask(138.48,87.8,.2,0,.06,1);
 ifstream f(string(argv[1])+".tr");
 ofstream out(string(argv[2])+".tr");out<<fixed<<setprecision(6);
 string line;
 while(getline(f,line)){
  Wire w;
  if(sscanf(line.c_str(),"%d%d%lf%lf%lf%lf",&w.n,&w.z,&w.l.a.x,&w.l.a.y,&w.l.b.x,&w.l.b.y)!=6)continue;
  if(w.z<0){obs.push_back({w.n,15,{w.l.a,w.l.a},.353});out<<line<<"\n";}
  else{
   double r;if(sscanf(line.c_str(),"%*d%*d%*f%*f%*f%*f%lf",&r)==1)w.w=r;
   tracks.push_back(w);
  }
 }

 auto len=[](int n){double d=0;for(auto &w:tracks)if(w.n==n)d+=w.l.len();return d;};
 auto usb1=[&](){return len(98)+len(139)-len(99)-len(138);};
 auto usb2=[&](){
  double pos=len(128)+len(148)-(.4*sqrt(2)+.933333*sqrt(2)+1.333333);
  double neg=len(147)+len(149)-(.4*sqrt(2)+.666667*sqrt(2)+.533333+.266667*sqrt(2)+2.666667+.133333*sqrt(2));
  return neg-pos;
 };
 auto gpdi=[&](int i){return len(232+i)+len(233+i)-len(240+i)-len(241+i);};
 auto tune=[&](int n,int alt,double target){
  double best=1e12;int index=-1;
  vector<Wire> result;
  for(int k=0;k<tracks.size();k++){
   Wire w=tracks[k];
   if((w.n!=n&&w.n!=alt)||w.l.len()<1.38||w.z==1||w.z==2)continue;
   if(n==128&&w.z!=0)continue;
   double m=w.l.len();
   auto t=(w.l.b-w.l.a)*(1./m);
   for(double ratio:{1.,.7,.5,.4,.3,.25,.215,.20,.18}){
    double r=target/(4*(sqrt(2.)-1))*ratio;
    double h=target*.5+(4-2*sqrt(2.))*r;
    if(r<.145)continue;
    for(double f:{.9,.7,.55,.44,.38,.32}){
     if(h>1.6&&(f+2*r)<.85)continue;
     for(double j=.23; j+4*r+f+.22<m; j+=.045)for(int side:{1,-1}){
      P d{-t.y*side,t.x*side};
      auto u=w.l.a+t*j;
      vector<P> pts{w.l.a,u,u+t*r+d*r,u+t*r+d*(h-r),u+t*(2*r)+d*h,u+t*(2*r+f)+d*h,u+t*(3*r+f)+d*(h-r),u+t*(3*r+f)+d*r,u+t*(4*r+f),w.l.b};
      double score=abs(m*.5-(j+2*r+f*.5))*.05+(ratio==1?0:1)+h*.4+.24/f;
      if(score>best)continue;
      vector<Wire> temp;
      for(int i=1;i<pts.size();i++){
       L l{pts[i-1],pts[i]};
       if(l.len()<.00001)continue;
       if(i>1&&i<pts.size()-1){
        double gap=clearance(l,w.n,w.z);
        if(gap<.133){score=1e12;break;}
        score+=max(0.,.22-gap)*.75;
        for(int a=0;a<tracks.size();a++){
         auto &q=tracks[a];if(a!=k&&q.n==w.n&&q.z==w.z&&q.l.d(l)<.237){score=1e12;break;}
        }
       }
       if(!temp.empty()&&abs((temp.back().l.b-temp.back().l.a).cross(l.b-l.a))<1.e-8)temp.back().l.b=l.b;else temp.push_back({w.n,w.z,l,w.w});
      }
      if(score<best){best=score;index=k;result=temp;}
     }
    }
   }
  }
  cerr<<"match "<<n<<" target "<<target<<" seg "<<index<<" score "<<best<<endl;
  if(index>=0){
   tracks.erase(tracks.begin()+index);tracks.insert(tracks.end(),result.begin(),result.end());
   for(auto w:result)cerr<<w.n<<" "<<w.z<<" "<<w.l.a.x<<" "<<w.l.a.y<<" -> "<<w.l.b.x<<" "<<w.l.b.y<<endl;
  }
 };
 tune(99,99,usb1());
 tune(128,128,usb2());
 tune(241,240,gpdi(0)); tune(242,242,1.20);
 tune(243,243,gpdi(2));
 tune(245,245,gpdi(4));
 tune(247,246,gpdi(6));
 cerr<<"skew "<<usb1()<<" "<<usb2()<<" gpdi "<<gpdi(0)<<" "<<gpdi(2)<<" "<<gpdi(4)<<" "<<gpdi(6)<<endl;
 for(auto&w:tracks)
  out<<w.n<<" "<<w.z<<" "<<w.l.a.x<<" "<<w.l.a.y<<" "<<w.l.b.x<<" "<<w.l.b.y<<" "<<w.w<<"\n";
}

