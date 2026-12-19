#define main geo_main
#include "geo.cpp"
#undef main
#include <map>
#include <sstream>
struct Route{int k,n,l;string a,b;vector<V>v;};
map<string,Pad>pads;
vector<Route>paths;
double margin=.365,earth=.56,hv=.60;
double sep(int n,int m){
 if(n==12||m==12)return hv;
 if(m==11)return earth;
 return margin;
}
V endpt(V p,V q,string key){
 auto it=pads.find(key);if(it==pads.end())return p;
 auto&pad=it->second;
 V d=(q-p).unit(),z=pad.drill-p;
 double r=pad.hole*.5-.07;
 return p+d*(z.dot(d)+sqrt(max(0.,r*r-pow(z.cross(d),2))));
}
vector<V> copper(const Route&r){
 auto v=r.v;
 v[0]=endpt(v[0],v[1],r.a);
 v.back()=endpt(v.back(),v[v.size()-2],r.b);
 return v;
}
double length(const vector<V>&v){
 double s=0;
 for(int j=1;j<v.size();j++)s+=(v[j]-v[j-1]).len();
 return s;
}
double violation(const vector<V>&v,int n,const vector<Obs>&local,bool report){
 double penalty=0;
 for(int j=1;j<v.size();j++){
 Seg s(v[j-1],v[j]);
 if(s.d.sq()<.52*.52)return INF;
 for(auto&o:local){
 double g=sep(n,o.n),w=width(n)*.5;
 if(!o.hit(s,g+w))continue;
 double low=.322,high=g;
 if(o.hit(s,low+w))return INF;
 for(int i=0;i<10;i++){
 double t=.5*(low+high);
 if(o.hit(s,t+w))high=t;else low=t;
 }
 if(report)cout<<"Close "<<n<<" to "<<o.n<<" at "<<o.core.a.x<<" "<<o.core.a.y<<" clearance "<<low<<endl;
 penalty+=500*(g-low)*(g-low);
 }
 if(j>1){
 V dir=(v[j-1]-v[j-2]).unit();double cosine=dir.dot(s.d.unit());
 if(cosine<.46)return INF;
 penalty+=130*pow(max(0.,.706-cosine),2);
 if(report&&cosine<.7)cout<<"Bend "<<acos(cosine)*180/pi<<" at "<<s.a.x<<" "<<s.a.y<<endl;
 }
 }
 return penalty;
}
double value(const Route&r,const vector<Obs>&local,bool report=false){
 auto v=copper(r);
 double cost=length(v)+.31*(v.size()-2)+violation(v,r.n,local,report);
 return cost;
}
vector<Obs>objects(const Route&r){
 vector<Obs>local;
 auto include=[&](Obs o){
 if(o.n==r.n)return;
 for(int j=1;j<r.v.size();j++)if(o.hit({r.v[j-1],r.v[j]},7.)){
 local.push_back(o);break;
 }
 };
 for(auto&o:obs)include(o);
 for(auto&other:paths)if(other.l==r.l&&r.k!=other.k){
 auto p=copper(other);
 for(int j=1;j<p.size();j++)include({other.n,other.l,{p[j-1],p[j]},width(other.n)/2,false});
 }
 return local;
}
void improve(Route&r,int pass){
 if(r.k>=85)return;
 auto local=objects(r);double best=value(r,local);
 auto check=[&](Route t){
 double v=value(t,local);
 if(v<best-1.e-7){best=v;r=t;return true;}return false;
 };
 if(r.v.size()==2&&best<length(copper(r))+.0001&&r.k!=26&&r.k!=44&&r.k!=57&&r.k!=33&&r.k!=76&&r.k!=17&&r.k!=24)return;
 auto aim=[&](Route t){
 for(int side:{0,1}){
 string key=side?t.b:t.a;
 if(!pads.count(key))continue;
 auto&p=pads[key];
 int i=side?(int)t.v.size()-1:0;
 V u=(t.v[i+(side?-1:1)]-p.drill).unit();V normal{u.y,-u.x};
 for(double d:{0.,.05,-.05,.10,-.10,.15,-.15,.18,-.18}){
 t.v[i]=p.drill+normal*d;
 check(t);
 }
 t.v[i]=r.v[side?r.v.size()-1:0];
 }
 };
 if(pass==0||r.v.size()>2){
 aim(r);
 for(int j=1;j+1<r.v.size();j++){
 Route t=r;t.v.erase(t.v.begin()+j);aim(t);
 }
 }
 if(r.v.size()==2)return;
 if(pass==0&&r.v.size()>3){
 for(int j=1;j+2<r.v.size();j++){
 V a=r.v[j],b=r.v[j+1];
 Route t=r;t.v.erase(t.v.begin()+j);
 auto dir=(b-a).unit();V normal{dir.y,-dir.x};
 for(double h:{0.,.12,-.12,.3,-.3,.55,-.55,1.,-1.})for(int k=-3;k<=13;k++){
 Route v=t;v.v[j]=a+(b-a)*(.1*k)+normal*h;check(v);
 }
 }
 }
 for(double h:{1.,.5,.25,.10,.04,.02,.01,.005}){
 if(h==.25||h==.04)aim(r);
 for(int tries=0;tries<6;tries++){
 double old=best;
 for(int j=1;j+1<r.v.size();j++){
 Route t=r;t.v.erase(t.v.begin()+j);if(check(t))continue;
 t=r;
 for(int k=0;k<24;k++){
 double ang=k*pi/12;
 Route s=t;
 s.v[j]=s.v[j]+V{cos(ang),sin(ang)}*h;
 check(s);
 }
 }
 if(best>=old-1.e-7)break;
 }
 }
}
void input(string folder,string file){
 ifstream log(folder+"/"+file+".log"),f(folder+"/"+file+".txt");
 string line;
 while(getline(log,line)){
 if(line.find("->")==string::npos)continue;
 istringstream st(line);
 Route r;int count;string dummy;
 st>>r.k>>r.n>>r.a>>r.b>>dummy>>dummy>>dummy>>count>>r.l;
 for(int j=0;j<count;j++){
 V p,q;f>>dummy>>dummy>>dummy>>p.x>>p.y>>q.x>>q.y;
 if(!j)r.v.push_back(p);r.v.push_back(q);
 }
 if(r.k==72)r.v={r.v.front(),{108.28,98.15},r.v.back()};
 if(r.k>=84){
 if(r.a=="H1")r.v.front().y=86.106;
 if(r.b=="H1")r.v.back().y=86.106;
 if(r.a=="H2")r.v.front().y=105.918;
 if(r.b=="H2")r.v.back().y=105.918;
 if(r.k==84)r.v.insert(r.v.begin()+1,{139.,84.8});
 }
 paths.push_back(r);
 }
}
int main(int argc,char**argv){
 init();for(auto&p:P)if(p.hole>0)pads[p.ref]=p;
 if(argc>2)hv=atof(argv[2]);
 if(argc>3)margin=atof(argv[3]);
 if(argc>4)earth=atof(argv[4]);
 input("search4",argv[1]);
 if(paths.size()!=89)return 1;
 for(int pass=0;pass<3;pass++)for(auto&r:paths)improve(r,pass);
 sort(paths.begin(),paths.end(),[](auto&a,auto&b){return a.k<b.k;});
 double total=0,score=0;int count=0;
 ofstream f("refine.txt");f<<fixed<<setprecision(6);
 for(auto&r:paths){
 auto v=copper(r);
 auto local=objects(r);double s=value(r,local,true);
 double l=length(v);total+=l;score+=s;
 count+=(int)v.size()-1;
 if(s>l+.32*(v.size()-2)+.01)cout<<"penalty "<<r.k<<" "<<s-l<<endl;
 for(int j=1;j<v.size();j++)f<<r.n<<" "<<width(r.n)<<" "<<r.l<<" "<<v[j-1].x<<" "<<v[j-1].y<<" "<<v[j].x<<" "<<v[j].y<<endl;
 }
 cout<<"RESULT "<<total<<" "<<count<<" "<<score<<endl;
}
