#include <cstdio>
#include <cmath>
#include <algorithm>
#include <fstream>
#include <string>
#include <queue>
#include <vector>
using namespace std;
const int S=20,W=62*S,H=66*S,N=W*H,L=4;
struct Pad{int n; double x,y,w,h,r,d;int l;double c;string id,name;double a;int pos(){return int(round((x-75)*S))+W*int(round((y-20)*S))+N*min(l,1);}};
vector<Pad> pads,net[500];
struct Cell{short t[2],v[2];} m[N*L];
int X(int i){return i%W;} int Y(int i){return i%N/W;}
double xx(int i){return 75.+X(i)/double(S);} double yy(int i){return 20.+Y(i)/double(S);}
void mark(short& a,int n){a=(!a||a==n)?n:-1;}
void stamp(Pad p,int kind=0){
 int n=p.n?p.n:-1;double pad=p.c>.3?2.1:.45;
 for(int y=max(0,int((p.y-20-p.h*.5-pad)*S));y<=min(H-1,int((p.y-20+p.h*.5+pad)*S));y++)
 for(int x=max(0,int((p.x-75-p.w*.5-pad)*S));x<=min(W-1,int((p.x-75+p.w*.5+pad)*S));x++){
 int i=y*W+x;
 double dx=abs(xx(i)-p.x),dy=abs(yy(i)-p.y);
 double d=hypot(max(0.,dx-p.w/2+p.r),max(0.,dy-p.h/2+p.r))-p.r;
 for(int k=0;k<2;k++){
 double c=max(p.c,k?.2:.13);
 if(d<.225+c+(kind==1?.002:0)-1e-6)mark(m[i].v[k],(kind==0&&d<.25)||kind==2?-1:n);
 if(d<.065+c+.0035-1e-6)
 for(int l=0;l<L;l++)if(p.d||p.l==l)mark(m[i+N*l].t[k],n);
 }
 }
}
int prevp[N*L],dist1[N*L],seen[N*L],it;
int D[]={1,1+W,W,W-1,-1,-1-W,-W,1-W};
struct Node{int i,c,f;bool operator<(const Node&o)const{return f>o.f;}};
#include <cstring>
struct Wire{int n,l;double x,y,u,v,w;};
using Group=vector<Wire>;
Group src[500]; Cell base[N*L];bool stopPt[N*L];
void stampWire(Wire t){
 int n=t.n,k=t.l;double c=net[n][0].c;
 if(k<0)stamp(Pad{n,t.x,t.y,.45,.45,.225,.3,0,c},2);
 else {
 int cnt=1+int(hypot(t.x-t.u,t.y-t.v)*S);
 for(int j=0;j<=cnt;j++)stamp(Pad{n,t.x+(t.u-t.x)*j/cnt,t.y+(t.v-t.y)*j/cnt,t.w,t.w,t.w/2,0,k,c},1);
 }
}
double cost(const Group& g,double vc=8.0){
 double val=0;
 for(auto&t:g)val+=t.l<0?vc:hypot(t.u-t.x,t.v-t.y)+.32;
 return val;
}
bool route(vector<Pad> v,Group& result,int vc,int bend){
 int n=v[0].n,k=v[0].c>.15;
 vector<int> tree;
 auto add=[&](int i){if(!stopPt[i])stopPt[i]=1,tree.push_back(i);};
 add(v.back().pos());v.pop_back();
 bool ok=true;
 while(!v.empty()){
 int idx=-1,best=99999;
 int x0=W,x1=0,y0=H,y1=0;bool layers[L]={};
 for(int i:tree){int x=X(i),y=Y(i);
 x0=min(x0,x);x1=max(x1,x);y0=min(y0,y);y1=max(y1,y);layers[i/N]=true;
 for(int j=0;j<v.size();j++){
 int z=v[j].pos();
 int dx=abs(x-X(z)),dy=abs(y-Y(z));
 int h=max(dx,dy)*10+min(dx,dy)*4+(i/N!=z/N?vc/2:0);
 if(h<best)best=h,idx=j;
 }}
 int a=v[idx].pos(); v.erase(v.begin()+idx);
 priority_queue<Node> Q;it++;
 auto push=[&](int i,int c,int prev){
 if(seen[i]==it&&c>=dist1[i])return;
 seen[i]=it;dist1[i]=c;prevp[i]=prev;
 int dx=max({0,x0-X(i),X(i)-x1}),dy=max({0,y0-Y(i),Y(i)-y1});
 int h=max(dx,dy)*10+min(dx,dy)*4+(!layers[i/N]?vc:0);
 Q.push({i,c,c+h});
 };
 push(a,0,-1);int count=0;bool found=false;
 while(!Q.empty()){
 auto [i,c,f]=Q.top();Q.pop();if(dist1[i]!=c)continue;
 if(++count>380000)break;
 if(stopPt[i]){
 found=true;vector<int> path;
 for(int j=i;j!=-1;j=prevp[j]){add(j);path.push_back(j);}
 for(int s=0;s+1<path.size();){
 int j=path[s],del=path[s+1]-j;bool via=abs(del)>=N;
 int e=s+1;while(e+1<path.size()&&path[e+1]-path[e]==del)e++;
 int h=path[e];
 result.push_back({n,via?-1:j/N,xx(j),yy(j),xx(h),yy(h),via?.45:.13});
 if(via){stampWire(result.back());for(int l=0;l<L;l++)add(j%N+l*N);}
 s=e;
 }
 break;
 }
 int prev=prevp[i]<0?0:i-prevp[i];
 for(int d:D){
 int j=i+d;int block=m[j].t[k];if(block&&block!=n)continue;
 int cost=(abs(d)==1||abs(d)==W?10:14);
 if(prev&&prev!=d&&abs(prev)<N){
 cost+=bend;
 int dot=(X(i)-X(prevp[i]))*(X(j)-X(i))+(Y(i)-Y(prevp[i]))*(Y(j)-Y(i));
 if(dot<=0)cost+=dot==0?80:350;
 }
 push(j,c+cost,i);
 }
 int block=m[i%N].v[k];
 if(!block||block==n)for(int l=0;l<L;l++)if(l!=i/N)push(i%N+l*N,c+vc,i);
 }
 if(!found){ok=false;break;}
 }
 for(int i:tree)stopPt[i]=false;
 return ok;
}
int main(int argc,char**argv){
 ifstream in("pads.txt");Pad p;
 while(in>>p.n>>p.x>>p.y>>p.w>>p.h>>p.r>>p.d>>p.l>>p.c>>p.id>>p.name>>p.a){
 if(!p.n&&p.id=="U702.")continue;if(!p.n&&p.d)p.c=p.id.find("Module")==0?1.7:.2;
 pads.push_back(p);stamp(p);if(p.n)net[p.n].push_back(p);
 }
 for(int i=0;i<N;i++){
 double x=xx(i),y=yy(i);
 for(double r:{.48,.62})if(x<78.38+r||x>132.89-r||y<23.94+r||y>81.06-r||(x<89.49+r&&y>28.23-r&&y<44.04+r)||(x>109.65-r&&x<124.1+r&&y>74.75-r&&y<80.6+r))
 for(int k=0;k<2;k++){m[i].v[k]=-1;if(r<.5)for(int l=0;l<L;l++)m[i+l*N].t[k]=-1;}
 }
 bool lock[500]={};Wire t;
 ifstream pre("fixed.txt");while(pre>>t.n>>t.l>>t.x>>t.y>>t.u>>t.v>>t.w)lock[t.n]=1;
 for(int n:{215,149,50,220,54,6,99})lock[n]=1;
 ifstream start(argv[1]);vector<int> todo;
 while(start>>t.n>>t.l>>t.x>>t.y>>t.u>>t.v>>t.w){
 if(lock[t.n])stampWire(t);
 else if(!src[t.n].size())todo.push_back(t.n);
 src[t.n].push_back(t);
 }
 memcpy(base,m,sizeof m);
 ofstream log("opt.log");
 for(int r=0;r<2;r++){
 int changed=0;
 for(int n:todo){
 if(src[n].size()<3)continue;
 memcpy(m,base,sizeof m);
 for(int j:todo)if(j!=n)for(auto&t:src[j])stampWire(t);
 Group g;
 auto v=net[n];if(r)reverse(v.begin(),v.end());
 if(route(v,g,r?1700:1200,r?60:75)&&cost(g)<cost(src[n])-.005){
 log<<n<<" "<<cost(src[n])<<" -> "<<cost(g)<<endl;src[n]=g;changed++;
 }
 }
 printf("Pass %d improved %d\n",r,changed);fflush(stdout);
 ofstream out(argv[2]);out.precision(10);
 for(auto&g:src)for(auto&t:g)out<<t.n<<" "<<t.l<<" "<<t.x<<" "<<t.y<<" "<<t.u<<" "<<t.v<<" "<<t.w<<"\n";
 }
}
