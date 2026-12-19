#define FINE_LIB
#include "blind.cpp"
#include <iomanip>
#include <numeric>
#include <random>
using namespace std;
bool inactive[200000];
bool valid(int n,int l,Point a,Point b,double w,double margin=.101){
 double length=(a-b).len();
 int steps=max(1,(int)ceil(length/.045));
 for(int j=0;j<=steps;j++){
 Point p=a+(b-a)*(double(j)/steps);
 for(int id:bins[int(p.x)][int(p.y)]){
 auto &s=shapes[id];
 if(!(s.l&l)||s.n==n||inactive[id])continue;
 double gap=max(margin,s.space);
 if(s.near(p,w*.5+gap+.002))return false;
 }
 }
 return true;
}
struct Leg{Point p,q;int l;double w;int id;};
map<int,vector<Leg>> routes;
double length(Leg &e){return (e.q-e.p).len();}
int simplified=0,vremoved=0;
void reduce(int n){
 auto &path=routes[n];
 if(nets[n].size()!=2||plane(n)||power(n)||path.size()<3)return;
 for(int j=1;j<path.size();j++)if((path[j-1].q-path[j].p).len()>1e-5)return;
 for(int pass=0;pass<16;pass++){
 double best=.01;
 vector<Leg> newlegs;int i0=0,i1=0,nh=0;
 for(int i=0;i<path.size();i++){
 int l=path[i].l;
 if(l<=0)continue;
 Point p=path[i].p;
 double base=0;
 int holes=0;
 for(int j=i;j<path.size();j++){
 base+=length(path[j])+.17;
 if(path[j].l<=0){holes++;base+=3;continue;}
 if(j<=i||path[j].l!=l)continue;
 auto q=path[j].q,h=q-p;
 if(h.len()<.01)continue;
 double z=min(abs(h.x),abs(h.y));
 Point t={copysign(z,h.x),copysign(z,h.y)};
 double score=base-t.len()-(h-t).len()-.17*(min(t.len(),(h-t).len())<.00001?1:2);
 if(score<best+.001)continue;
 double w=.075;
 for(auto m:{p+t,q-t}){
 if(!valid(n,l,p,m,w)||!valid(n,l,m,q,w))continue;
 best=score;i0=i;i1=j;nh=holes;newlegs.clear();
 if((p-m).len()>1e-5)newlegs.push_back({p,m,l,w});
 if((m-q).len()>1e-5)newlegs.push_back({m,q,l,w});
 break;
 }
 }
 }
 if(newlegs.empty())break;
 for(int j=i0;j<=i1;j++)inactive[path[j].id]=true;
 for(auto &e:newlegs){
 e.id=int(shapes.size());track(n,e.l,e.p,e.q,e.w,false);
 }
 path.erase(path.begin()+i0,path.begin()+i1+1);
 path.insert(path.begin()+i0,newlegs.begin(),newlegs.end());
 simplified++;vremoved+=nh;
 }
}
bool rail(int n){return power(n)||n==73||n==571||n==535||n==604||n==862||n==863||n==808;}
double wish(int n,Leg &e){
 if(rail(n)){
 if(n==9||plane(n))return .25;
 if(n==1||n==3||n==8||n==50||n==52||n==73||n==571||n==103||n==626||n==864)return .4;
 return .28;
 }
 bool bga=e.p.x>170&&e.p.x<198&&e.p.y>76&&e.p.y<104&&e.q.x>170&&e.q.x<198&&e.q.y>76&&e.q.y<104;
 if(bga)return .1;
 if(n>=190&&n<=298)return e.l==64?.146:e.l==8||e.l==1024?.16:e.l==256?.196:.2;
 if(n>=314&&n<=355)return e.l==64?.127:e.l==8||e.l==1024?.143:e.l==256?.166:.1;
 if(n>=400&&n<=660)return e.l==8||e.l==1024?.13:e.l==64?.105:.11;
 return .12;
}
void sizeup(){
 vector<int> list;
 for(auto &[n,v]:routes)list.push_back(n);
 stable_sort(list.begin(),list.end(),[](int x,int y){return rail(x)>rail(y);});
 for(double top:{.1,.4})for(int n:list)for(auto &e:routes[n]){
 if(e.l<=0||e.w>=top||inactive[e.id])continue;
 double target=min(wish(n,e),top);
 if(target<=e.w)continue;
 for(double width:{target,.35,.3,.25,.2,.18,.16,.146,.127,.12,.11,.1,.09,.08}){
 if(width>target||width<=e.w)continue;
 if(valid(n,e.l,e.p,e.q,width,.098)){
 e.w=width;shapes[e.id].r=e.w/2;break;}
 }
 }
}
int main(int argc,char**argv){
 freopen("polish.log","w",stderr);out.open(argv[2]);out.precision(10);
 load(argv[1],false);
 for(auto &s:shapes){
 if(s.kind==0&&s.b.x+s.b.y>0&&s.r>0){
 if(s.pad>=0&&pads[s.pad].r==0){s.b.x+=s.r;s.b.y+=s.r;s.r=0;}
 }
 if(s.kind)routes[s.n].push_back({s.a,s.b,s.kind==1?(s.l==13?-2:0):s.l,s.r*2,s.id});
 }
 for(auto &[n,v]:routes)reduce(n);
 cerr<<"simplified "<<simplified<<" vias removed "<<vremoved<<" "<<clock()<<endl;
 sizeup();
 for(auto &[n,v]:routes)for(auto &e:v)out<<n<<" "<<e.l<<" "<<e.p.x<<" "<<e.p.y<<" "<<e.q.x<<" "<<e.q.y<<" "<<e.w<<"\n";
 cerr<<"done "<<clock()<<endl;
}
