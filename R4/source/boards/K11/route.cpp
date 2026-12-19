#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <cmath>
#include <queue>
#include <vector>
#include <tuple>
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
short block[2*A],via[A],endpt[2*A];
bool bad(short k,int n){return k&&k!=n;}
void mark(short &q,int n){q=bad(q,n)||!n?-1:n;}
void add(double a,double b,int z,int n,double w,double h,double r,double c,double drill,bool pad){
 int i=id(a,b);
 int rx=ceil(S*(w+r+.75)),ry=ceil(S*(h+r+.75));
 for(int j=-ry;j<=ry;j++)for(int k=-rx;k<=rx;k++){
  int q=i+j*W+k;if(q<0||q>=A)continue;
  double dx=abs(x(q)-a),dy=abs(y(q)-b);
  double dist=sqrt(sq(max(0.,dx-w))+sq(max(0.,dy-h)))-r;
  if(dist<c+R+.003|| (drill&&sq(dx)+sq(dy)<sq(drill/2+.25+R+.003))){
   if(z!=1)mark(block[q],n);
   if(z!=0)mark(block[q+A],n);
  }
  if(dist<c+V+.008||(drill&&sq(dx)+sq(dy)<sq(drill/2+.25+V+.008)))mark(via[q],n);
  if((pad&&dist<.26)||(drill&&sq(dx)+sq(dy)<sq(drill/2+.42)))via[q]=-1;
 }
}
ofstream out("route.txt"),logg("route.log");
int g[2*A],pre[2*A];
int delta[]={1,1+W,W,W-1,-1,-W-1,-W,1-W};
bool plane(int n){return n==32||n==52||n==53;}
bool region(int i,int n){
 double a=x(i),b=y(i);
 if(n==32)return true;
 double bound=b<122?60:b<126?112+b-122:b<150?116:b<154?116+b-150:b<162?120:121;
 return n==52?b>=122.5&&a<bound-.45:b<=121.4||a>bound+.75;
}
struct Node{int f,g,q;bool operator<(const Node&o)const{return f>o.f;}};
bool route(int pa,int pb){
 Pad p=P[pa],t=pb==-1?p:P[pb];int n=p.n;bool po=pb==-1;
 priority_queue<Node> heap;
 vector<int> seen;
 if(!po&&t.z<2&&bad(block[t.i+t.z*A],n))return false; auto push=[&](int q,int v,int prev){
  if(g[q]&&g[q]<=v)return;
  if(!g[q])seen.push_back(q);
  g[q]=v;pre[q]=prev;
  int u=abs(X(q)-X(t.i)),w=abs(Y(q)-Y(t.i));
  int h=po?0:(max(u,w)*15+min(u,w)*6);
  heap.push({v+h,v,q});
 };
 for(int z=0;z<2;z++)if(p.z==z||p.z==2){
  int a=p.i+z*A;if(!bad(block[a],n))push(a,1,-1);
 }
 int finish=-1;bool place=false;
 while(!heap.empty()&&seen.size()<340000){
  auto e=heap.top();heap.pop();int q=e.q,z=q/A,u=q%A;
  if(g[q]!=e.g)continue;
  if(po){
   if(endpt[q]==n){finish=q;place=false;break;}
   if(e.g>1300)break;
   if(!bad(via[u],n)&&region(u,n)&&e.g<600){
    if(finish==-1){finish=q;place=true;}
    if(e.g>g[finish]+200)break;
   }
   if(place&&e.g>g[finish]+200)break;
  }else if(u==t.i&&(t.z==z||t.z==2)){finish=q;break;}
  for(int k=0;k<8;k++){
   int a=q+delta[k];
   if(bad(block[a],n))continue;
   push(a,e.g+(k%2?14:10)+(pre[q]!=-1&&q-pre[q]!=delta[k]&&abs(q-pre[q])!=A?48:0),q);
  }
  if(!po&&!bad(via[u],n))push(u+(1-z)*A,e.g+800,q);
 }
 for(int a:seen)g[a]=0;
 if(finish<0){logg<<"fail "<<n<<" "<<p.ref<<" "<<t.ref<<" "<<seen.size()<<endl;return false;}
 auto putvia=[&](int q){
  out<<n<<" "<<x(q)<<" "<<y(q)<<" 2 0 0 "<<2*V<<" "<<pa<<" "<<pb<<"\n";
  add(x(q),y(q),2,n,0,0,V,.1524,.3302,false);
  endpt[q%A]=endpt[q%A+A]=n;
 };
 if(place)putvia(finish);
 int start=finish;
 for(int q=finish;q!=-1;q=pre[q]){
  int a=pre[q];
  add(x(q),y(q),q/A,n,0,0,R,.1524,0,false);
  endpt[q]=n;
  if(a==-1)break;
  if(abs(q-a)==A){putvia(q);start=a;continue;}
  if(pre[a]==-1||q-a!=a-pre[a]){
   out<<n<<" "<<x(start)<<" "<<y(start)<<" "<<q/A<<" "<<x(a)<<" "<<y(a)<<" "<<2*R<<" "<<pa<<" "<<pb<<"\n";
   start=a;
  }
 }
 return true;
}
int main(){
 ifstream f("pads.txt");Pad p;
 while(f>>p.n>>p.a>>p.b>>p.z>>p.w>>p.h>>p.o>>p.d>>p.c>>p.ref){
  p.i=id(p.a,p.b);
  net[p.n].push_back(P.size());P.push_back(p);
  double r=p.o?min(p.w,p.h)/2:0;
  add(p.a,p.b,p.z,p.n,p.w/2-r,p.h/2-r,r,p.c,p.d,true);
  if(p.n&&p.n!=32&&(p.ref.substr(0,4)=="U15."||p.ref.substr(0,4)=="U17.")){
   bool m=p.ref[2]=='5';
   double d=m?2.4:.88;
   double dx=p.w>p.h?copysign(d,p.a-(m?145:108.65)):0;
   double dy=p.w<p.h?copysign(d,p.b-(m?152.4:141.9)):0;
   add(p.a+dx/2,p.b+dy/2,0,p.n,abs(dx)/2,abs(dy)/2,R,.1524,0,false);
  }
  if(p.z==2&&plane(p.n))endpt[p.i]=endpt[p.i+A]=p.n;
 }
 for(int i=0;i<A;i++){
  double a=x(i),b=y(i);
  if(a<60.85||a>179.15||b<100.85||b>174.15||(a<61.94&&b>153&&b<169)||(a>177.5&&b>120&&b<128)||sq(max(0.,abs(a-120)-56))+sq(max(0.,abs(b-137.5)-33.5))>sq(3.1))
   block[i]=block[i+A]=via[i]=-1;
 }
 vector<tuple<double,int,int>> jobs;
 for(int n=1;n<200;n++){
  auto v=net[n];if(v.empty())continue;
  if(plane(n)){
   for(int a:v)if(P[a].z!=2)jobs.emplace_back(n==32?4.:3.,a,-1);
   continue;
  }
  for(int j=1;j<v.size();j++){
   double best=1e6;int a,b;
   for(int k=0;k<j;k++)for(int l=j;l<v.size();l++){
    Pad u=P[v[k]],w=P[v[l]];
    double d=hypot(u.a-w.a,u.b-w.b);
    if(d<best){best=d;a=k;b=l;}
   }
   double ord=best;
   if(n==46||n==44||n==21||n==31)ord=min(best,n==21||n==46||n==44?2.5:6.);
   if(n==137||n==17)ord=min(ord,9.);if(n==3||n==26||n==51)ord=min(ord,32.);if(n==28&&P[v[a]].ref=="J1.0"&&P[v[b]].ref=="J1.0"&&(P[v[a]].i==id(178.85,123.0625)||P[v[b]].i==id(178.85,123.0625)||P[v[a]].i==id(178.85,124.9375)||P[v[b]].i==id(178.85,124.9375)))ord=-1;
   if(ord>=0)jobs.emplace_back(ord,v[a],v[b]);swap(v[j],v[b]);
  }
 }
 sort(jobs.begin(),jobs.end());
 int ok=0;
 out<<"28 177.45 121 0 177.45 127 0.28 -1 -1\n28 177.45 123.05 0 178.35 123.05 0.28 -1 -1\n28 177.45 124.95 0 178.35 124.95 0.28 -1 -1\n";
 for(auto [d,a,b]:jobs){
  if(b!=-1&&P[b].ref[0]=='U')swap(a,b);
  ok+=route(a,b)||(b!=-1&&route(b,a));
 }
 cout<<ok<<"/"<<jobs.size()<<"\n";
}
