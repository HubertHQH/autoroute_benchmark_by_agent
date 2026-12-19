#include <cstdio>
#include <cmath>
#include <algorithm>
#include <fstream>
#include <string>
#include <queue>
#include <vector>
using namespace std;
const int S=10,W=62*S,H=66*S,N=W*H,L=4;
struct Pad{int n; double x,y,w,h,r,d;int l;double c;string id,name;double a;int pos(){return int(round((x-75)*S))+W*int(round((y-20)*S))+N*min(l,1);}};
vector<Pad> pads,net[500];
struct Cell{short t[2],v[2];} m[N*L];
int X(int i){return i%W;} int Y(int i){return i%N/W;}
double xx(int i){return 75.+X(i)/double(S);} double yy(int i){return 20.+Y(i)/double(S);}

struct Task{Pad a,b;double priority;vector<int> cover;string path;int rip=0;};
vector<Task> jobs(1);
struct Dyn{short id[12];int hist;};
Dyn dyn[N*L*4];int cur,pen,roundid,viaCost=400,maxnodes=200000,weight=14,turn=22;
int idx(short& a){return int(&a-(short*)m);}
void mark(short& a,int n){
 if(cur){
 int z=idx(a);auto& t=dyn[z];
 int id=n==-1?-cur:cur;
 for(short& q:t.id){if(q==id)return;if(!q){q=id;jobs[cur].cover.push_back(z);return;}}
 abort();
 }
a=(!a||a==n)?n:-1;}
void stamp(Pad p,int kind=0){
 int n=p.n?p.n:-1;double pad=p.c>.3?2.1:.45;
 for(int y=max(0,int((p.y-20-p.h*.5-pad)*S));y<=min(H-1,int((p.y-20+p.h*.5+pad)*S));y++)
 for(int x=max(0,int((p.x-75-p.w*.5-pad)*S));x<=min(W-1,int((p.x-75+p.w*.5+pad)*S));x++){
 int i=y*W+x;
 double dx=abs(xx(i)-p.x),dy=abs(yy(i)-p.y);
 double d=hypot(max(0.,dx-p.w/2+p.r),max(0.,dy-p.h/2+p.r))-p.r;
 for(int k=0;k<2;k++){
 double c=max(p.c,k?.2:.13);
 if(d<.225+c+(kind==1?.008:0)-1e-6)mark(m[i].v[k],(kind==0&&d<.25)||kind==2?-1:n);
 if(d<.065+c+.012-1e-6)
 for(int l=0;l<L;l++)if(p.d||p.l==l)mark(m[i+N*l].t[k],n);
 }
 }
}

vector<int> victims;
int hit(short& a,int n,bool rip=false){
 Dyn& d=dyn[idx(a)];
 int cost=d.hist;
 for(short q:d.id){
 if(!q)break;
 int j=abs(q);
 if(q>0&&jobs[j].a.n==n)continue;
 if(!rip)return cost+pen+min(150,jobs[j].rip*11);
 victims.push_back(j);
 if(roundid>0)d.hist+=min(70,6+roundid*2);
 }
 return cost;
}
void removeJob(int j){
 auto &t=jobs[j];
 for(int i:t.cover){
 auto &d=dyn[i];int e=0;while(e<12&&d.id[e])e++;
 for(int k=0;k<e;k++)if(abs(d.id[k])==j){d.id[k]=d.id[e-1];d.id[e-1]=0;break;}
 }
 t.cover.clear();t.path.clear();t.rip++;
}
int prevp[N*L],dist1[N*L],seen[N*L],it;
int D[]={1,1+W,W,W-1,-1,-1-W,-W,1-W};
struct Node{int i,c,f;bool operator<(const Node&o)const{return f>o.f;}};
#include <sstream>
#include <cstring>
ostringstream out,lg; Cell base[L*N];
bool plane(int n){return n==1||n==97||n==130;}
bool route(Pad p,Pad q){
 int n=p.n,k=p.c>.15,a=p.pos(),b=q.pos(); bool pl=plane(n);
 auto valid=[&](int i){int t=m[i].t[k];return !t||t==n;};
 auto via=[&](int i){int t=m[i%N].v[k];return !t||t==n;};
 if(!valid(a)||(!pl&&!valid(b)))return false;
 priority_queue<Node> Q;it++;
 auto push=[&](int i,int c,int prev){
 if(seen[i]==it&&c>=dist1[i])return;
 seen[i]=it;dist1[i]=c;prevp[i]=prev;
 int dx=abs(X(i)-X(b)),dy=abs(Y(i)-Y(b));
 int h=pl?0:(max(dx,dy)*weight+min(dx,dy)*(weight*41/100)+(i/N!=b/N&&q.l!=2?viaCost-20:0));
 Q.push({i,c,c+h});
 };
 push(a,0,-1);
 int count=0,goal=-1,mc=100000000;
 while(!Q.empty()){
 auto [i,c,f]=Q.top();Q.pop();if(dist1[i]!=c)continue;
 if(pl&&via(i)){
 int val=c+5*hit(m[i%N].v[k],n);
 if(val<mc)goal=i,mc=val;
 }
 if(++count>(pl?2500:maxnodes)&&goal<0)break;
 if(pl?(c>=mc||count>=2500):(i==b||(q.l==2&&i%N==b%N))){
 if(pl)i=goal;vector<int> path;
 for(int j=i;j!=-1;j=prevp[j])path.push_back(j);
 if(pl)path.insert(path.begin(),i+N);
 
 victims.clear();
 for(int u=0;u<path.size();u++){
 int j=path[u];
 if(u+1<path.size()&&abs(j-path[u+1])>=N)hit(m[j%N].v[k],n,true);
 else hit(m[j].t[k],n,true);
 }
 sort(victims.begin(),victims.end());victims.erase(unique(victims.begin(),victims.end()),victims.end());
 for(int j:victims)removeJob(j);
 for(int s=0;s+1<path.size();){
 int j=path[s],del=path[s+1]-j;
 bool v=abs(del)>=N;
 int e=s+1;while(e+1<path.size()&&path[e+1]-path[e]==del)e++;
 int h=path[e];
 out<<n<<" "<<(v?-1:j/N)<<" "<<xx(j)<<" "<<yy(j)<<" "<<xx(h)<<" "<<yy(h)<<"\n";
 for(int u=s;u<=e;u++){int z=path[u];double w=v?.45:.13;
 stamp(Pad{n,xx(z),yy(z),w,w,w/2,v?.3:0,z/N,p.c},v?2:1);if(v)break;}
 s=e;
 }
 return true;
 }
 for(int d:D){
 int j=i+d;if(!valid(j))continue;
 int cost=(abs(d)==1||abs(d)==W?10:14);
 if(prevp[i]!=-1&&i-prevp[i]!=d)cost+=turn;
 if(i/N==3)cost+=2;
 if(i/N==2)cost+=1;
 push(j,c+cost+hit(m[j].t[k],n),i);
 }
 if(!pl&&via(i))for(int l=0;l<L;l++)if(l!=i/N)push(i%N+l*N,c+viaCost+hit(m[i%N].v[k],n)*5,i);
 }
 return false;
}

int main(int argc,char**argv){if(argc>1)viaCost=atoi(argv[1]);if(argc>2)weight=atoi(argv[2]);if(argc>3)turn=atoi(argv[3]);if(argc>4)maxnodes=atoi(argv[4]);
 ifstream in("pads.txt");Pad p;
 while(in>>p.n>>p.x>>p.y>>p.w>>p.h>>p.r>>p.d>>p.l>>p.c>>p.id>>p.name>>p.a){
 if(!p.n&&p.id=="U702.")continue; if(!p.n&&p.d)p.c=p.id.find("Module")==0?1.7:.2;
 pads.push_back(p);stamp(p);if(p.n)net[p.n].push_back(p);
 }
 for(int i=0;i<N;i++){
 double x=xx(i),y=yy(i);
 for(double r:{.48,.62})if(x<78.38+r||x>132.89-r||y<23.94+r||y>81.06-r||(x<89.49+r&&y>28.23-r&&y<44.04+r)||(x>109.65-r&&x<124.1+r&&y>74.75-r&&y<80.6+r))
 for(int k=0;k<2;k++){m[i].v[k]=-1;if(r<.5)for(int l=0;l<L;l++)m[i+l*N].t[k]=-1;}
 }
 for(Pad p:pads){
 if(p.id.find("Module")==0&&p.d==0&&net[p.n].size()>1){
 Pad s=p;s.w=.87;s.h=.13;stamp(s);}
 }

 
 ifstream fix("fixed.txt");string record,pre;
 bool skip[500]={};
 while(getline(fix,record)){
 istringstream in(record);
 int n,k;double x,y,u,v,w;if(!(in>>n>>k>>x>>y>>u>>v>>w))continue;
 skip[n]=!plane(n);pre+=record+"\n";
 if(k==-1)stamp(Pad{n,x,y,.45,.45,.225,.3,0,.2},2);
 else{
 int steps=1+int(hypot(x-u,y-v)*18);
 for(int i=0;i<=steps;i++)stamp(Pad{n,x+(u-x)*i/steps,y+(v-y)*i/steps,w,w,w/2,0,k,.2},1);
 }
 }
 ifstream tied("tied.txt");vector<string> linked;while(tied>>record)linked.push_back(record);
 for(int n=1;n<500;n++){if(skip[n])continue;
 auto v=net[n]; if(v.size()<2)continue;
 if(plane(n)){for(auto a:v)if(find(linked.begin(),linked.end(),a.id)==linked.end()&&a.l!=2&&a.id!="H101.1")jobs.push_back({a,a,1.5});continue;}
 for(int j=1;j<v.size();j++){
 double best=1e5;int u=0,t=0;
 for(int r=0;r<j;r++)for(int s=j;s<v.size();s++){
 double d=hypot(v[r].x-v[s].x,v[r].y-v[s].y);
 if(d<best)best=d,u=r,t=s;}
 swap(v[t],v[j]);jobs.push_back({v[u],v[j],best*(v[u].c>.15?.6:1.)});
 }
 }


 stable_sort(jobs.begin()+1,jobs.end(),[](auto&a,auto&b){return a.priority<b.priority;});
 int best=0;
 for(int r=0;r<50;r++){
 roundid=r;pen=r==0?100000:35+r; if(r>=19)maxnodes=600000;
 for(cur=1;cur<jobs.size();cur++){
 auto &t=jobs[cur];if(!t.path.empty())continue;
 out.str("");
 if((r%2)?route(t.b,t.a):route(t.a,t.b)){t.path=out.str();if(t.path.empty())t.path=" ";}
 }
 int done=0;out.str("");lg.str("");
 for(int j=1;j<jobs.size();j++){
 auto&t=jobs[j];
 if(!t.path.empty()){done++;if(t.path!=" ")out<<t.path;}
 else lg<<t.a.n<<" "<<t.a.id<<" "<<t.b.id<<" "<<t.a.name<<endl;
 }
 printf("%d: %d/%zu\n",r,done,jobs.size()-1);fflush(stdout);
 if(done>best){best=done;ofstream("routes.txt")<<pre<<out.str();ofstream("route.log")<<lg.str();}
 if(done==jobs.size()-1)break;
 }
}
