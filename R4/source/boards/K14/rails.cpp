#include "common.h"
#include <random>
#include <cassert>
#include <iomanip>
#include <sstream>
using vi=vector<int>;
const int V=4*N;
struct Task{
 int n,a,b;double len;
 vi path,occ,ext,via;
 int conflict=0;
 bool redo=true;
};
vector<Task>tasks;
vi group[400];
struct Cell{
 short cnt,ext;
 int hist;
};
Cell cell[N*5];
int seen[N*5],seq;
int dirs[]={1,-1,W,-W,W+1,W-1,-W+1,-W-1};
vi stamps[2][2][9],vstamp[2][2][9];
vi circles[11];
void initMasks(){
 for(int x=-10;x<=10;x++)for(int y=-10;y<=10;y++){
 int dd=x*x+y*y;
 for(int i=0;i<=10;i++)if(dd<=i*i)circles[i].push_back(x+W*y);
 for(int v=0;v<2;v++)for(int s=0;s<2;s++){
 int mx=(v?(s?79:70):(s?49:42));
 int mt=(v?(s?49:42):(s?26:21));
 for(int d=0;d<9;d++){
 int dx[]={1,-1,0,0,1,-1,1,-1,50},dy[]={0,0,1,-1,1,1,-1,-1,50};
 int dd0=(x+dx[d])*(x+dx[d])+(y+dy[d])*(y+dy[d]);
 if(dd<=mt&&dd0>mt)stamps[v][s][d].push_back(x+W*y);
 if(dd<=mx&&dd0>mx)vstamp[v][s][d].push_back(x+W*y);
 }
 }
 }
}
void build(Task&t){
 t.via.clear();t.occ.clear();t.ext.clear();
 for(int s=rs(t.n);s<=1;s++){
 ++seq;
 auto&dst=s==1&&!rs(t.n)?t.ext:t.occ;
 auto put=[&](int j){if(seen[j]!=seq){dst.push_back(j);seen[j]=seq;}};
 int prev=-1;
 for(int i:t.path){
 int d=8;
 if(prev>=0){
 if(L(prev)!=L(i)){
 int j=i%N;
 if(s==1)t.via.push_back(j);
 for(int k:stamps[1][s][8])for(int l=0;l<4;l++)put(j+k+l*N);
 for(int k:vstamp[1][s][8])put(j+k+V);
 }else{
 d=0;while(d<8&&dirs[d]!=i-prev)d++;
 }
 }
 for(int k:stamps[0][s][d])put(i+k);
 for(int k:vstamp[0][s][d])put(i%N+V+k);
 prev=i;
 }
 }
}
void paint(Task&t,int a){
 for(int i:t.occ)cell[i].cnt+=a;
 for(int i:t.ext)cell[i].ext+=a;
}
void paintnet(int n,int a){for(int k:group[n])paint(tasks[k],a);}
inline bool occ(int i,bool rs){return cell[i].cnt>0||(rs&&cell[i].ext>0);}
int same[N*4],vowned[N],vban[N],stamp;
void own(Task&t){
 for(int i:t.path)same[i]=stamp;
 for(int i:t.via){
 for(int k:circles[7])vban[i+k]=stamp;
 vowned[i]=stamp;for(int j=i;j<V;j+=N)same[j]=stamp;
 }
}
struct Item{int f,g,i;bool operator<(const Item& b)const{return f>b.f||(f==b.f&&g<b.g);}};

struct Bucket{
 static const int M=32768;
 struct Entry{Item it;int next;};
 static int heads[M],low,high;
 static vector<Entry> data;
 Bucket(){data.clear();low=M;high=0;}
 ~Bucket(){for(auto&e:data)heads[min(e.it.f>>2,M-1)]=0;}
 bool empty(){return low>high;}
 void push(Item it){
 int k=min(it.f>>2,M-1);
 data.push_back({it,heads[k]});heads[k]=(int)data.size();
 low=min(low,k);high=max(high,k);
 }
 Item top(){return data[heads[low]-1].it;}
 void pop(){
 heads[low]=data[heads[low]-1].next;
 if(!heads[low]){if(low==high){low=M;high=0;}else while(!heads[++low]);}
 }
};
int Bucket::heads[M],Bucket::low,Bucket::high;
vector<Bucket::Entry>Bucket::data;
struct State{int g,par,t;};
State st[4*N];int it;
char fixedpin[5*N];int step=0,price=0,layer1=1000,layer2=2,viacost=295,bend=22;
int visits=0;
mt19937 rng(42);
inline int margin(int,int);
bool route(Task&t,bool flip,int wt,int limit,bool hard=false){
 int n=t.n;bool pl=t.a==t.b;auto A=P[t.a],B=P[t.b];
 if((min(A.w,A.h)>min(B.w,B.h))!=flip)swap(A,B);
 
 int a=A.i(),start=A.l,b=B.i(),mask=B.l;
 vi front,back;
 bool r=rs(n);
 if(!hard&&!pl&&t.path.size()>68&&limit<200000&&rng()%10!=0){
 auto &p=t.path;
 int lo=p.size(),hi=-1;
 for(int x=0;x<p.size();x++){
 int i=p[x];if(occ(i,r)||(x&&L(i)!=L(p[x-1])&&occ(i%N+V,r)))lo=min(lo,x),hi=x;
 }
 if(hi==-1)return true;
 int margin=21+rng()%44;
 lo=max(0,lo-margin);hi=min((int)p.size()-1,hi+margin);
 if(lo<24)lo=0;
 if(hi+24>=p.size())hi=p.size()-1;
 if(lo||hi+1<p.size()){
 front=vi(p.begin(),p.begin()+lo);back=vi(p.begin()+hi+1,p.end());
 if(p.front()%N==a)swap(a,b),swap(start,mask);
 if(lo)b=p[lo]%N,mask=1<<L(p[lo]);
 if(hi+1<p.size())a=p[hi]%N,start=1<<L(p[hi]);
 if(rng()%2){
 swap(a,b);swap(start,mask);swap(front,back);
 reverse(front.begin(),front.end());reverse(back.begin(),back.end());
 }
 }
 }
 int bx=X(b),by=Y(b);
 
 short *bl=r?special:blk,*vbl=r?vs:vb;
 Bucket pq;
 it++;
 ++stamp;
 for(int k:group[n])if(&t!=&tasks[k])own(tasks[k]);
 auto add=[&](int i,int g,int par){
 auto &c=st[i];
 if((bl[i]&&bl[i]!=n)||(c.t==it&&c.g<=g))return;
 
 if(occ(i,r)){
 if(hard)return;
 g+=price;
 }
 if(!hard)g+=cell[i].hist;
 if(c.t==it&&c.g<=g)return;
 int h=0;
 if(!pl){
 int x=abs(X(i)-bx),y=abs(Y(i)-by);
 h=(10*max(x,y)+4*min(x,y))*wt/100+((mask>>L(i)&1)?0:viacost);
 }
 c={g,par,it};pq.push({g+h,g,i});
 };
 for(int l=0;l<4;l++)if(start>>l&1) add(a+N*l,0,-1);
 int end=-1,best=1000000000;bool ev=false;
 int lim=pl?18000:limit;
 while(!pq.empty()&&lim-->0){
 auto [f,g,i]=pq.top();pq.pop();if(f>=best)break;
 auto &c=st[i];
 if(c.g!=g)continue;
 c.g=-1;
 int j=i%N,l=L(i),delta=i-c.par;
 if(!pl&&j==b&&(mask>>l&1)){end=i;break;}
 if(pl&&vowned[j]==stamp){end=i;ev=true;break;}
 if((vbl[j]==0||vbl[j]==n)&&(vban[j]!=stamp||vowned[j]==stamp)){
 bool taken=occ(j+V,r);
 if(!hard||!taken){
 int extra=(taken?price*6:0)+(hard?0:cell[j+V].hist);
 if(pl){
 if(g+extra<best){best=g+extra;end=i;ev=true;}
 }else if(c.par<0||L(c.par)==l){
 int cost=vowned[j]==stamp?1:viacost+extra;
 for(int z=0;z<4;z++)if(z!=l&&(z!=1||layer1<100))add(j+N*z,g+cost,i);
 }
 }
 }
 int ac=l==1?layer1:(l==2?layer2:0);
 for(int d=0;d<8;d++){
 int dd=dirs[d];int u=i+dd;
 int dc=(d<4?10:14)+ac;
 if(same[u]==stamp)dc=2;
 if(hard)dc+=margin(u,n);
 if(hard&&c.par>=0&&L(c.par)==l&&dd!=delta){
 int dx=X(i)-X(c.par),dy=Y(i)-Y(c.par);
 if(dx*(X(u)-X(i))+dy*(Y(u)-Y(i))<=0)dc+=86;
 }
 add(u,g+dc+(c.par>=0&&delta!=dd?(L(c.par)==l?bend:0):0),i);
 }
 }
 visits+=(pl?18000:limit)-lim;
 if(end<0)return false;
 t.path=front;
 if(ev)t.path.push_back(end%N+(n==191?1:2)*N);
 for(int i=end;i>=0;i=st[i].par)t.path.push_back(i);
 t.path.insert(t.path.end(),back.begin(),back.end());
 if(!front.empty()||!back.empty()){
 ++seq;
 int sz=0;
 for(int i:t.path){
 if(seen[i]==seq){while(t.path[sz-1]!=i)seen[t.path[--sz]]=0;}
 else t.path[sz++]=i,seen[i]=seq;
 }
 t.path.resize(sz);
 }
 build(t);
 return true;
}
void output(string file,bool partial=false){
 ofstream out(file);
 out<<fixed<<setprecision(4);
 for(auto &t:tasks){
 if(t.path.empty()||(partial&&t.conflict))continue;
 out<<t.n<<" "<<t.a<<" "<<t.b;
 auto &p=t.path;
 for(int j=0;j<p.size();j++){
 int i=p[j];
 if(j&&j+1<p.size()&&i-p[j-1]==p[j+1]-i)continue;
 out<<" "<<xx(i)<<" "<<yy(i)<<" "<<L(i);
 }
 out<<endl;
 }
}
string label;
int check(bool update){
 int count=0,weight=0,un=0,totalv=0;
 for(int n=1;n<376;n++)if(!group[n].empty()){
 paintnet(n,-1);
 for(int k:group[n]){
 auto&t=tasks[k];
 auto hit=[&](int i,int h){
 if(!occ(i,rs(n)))return;
 t.conflict+=h;
 if(update){
 int val=(h==1?36:160);
 cell[i].hist+=val;
 for(int z:circles[h==1?1:3])cell[i+z].hist+=h==1?5:20;
 }
 };
 t.conflict=0;
 for(int i:t.path)hit(i,1);
 for(int j:t.via)hit(j+V,9);
 totalv+=t.via.size();
 if(t.path.empty())t.conflict=1000,un++;
 t.redo=t.conflict;
 weight+=t.conflict;
 count+=t.redo;
 }
 paintnet(n,1);
 }
 cout<<step<<" p "<<price<<" clashes "<<count<<" cost "<<weight<<" un "<<un<<" via "<<totalv<<" pops "<<visits<<" ms "<<clock()<<endl;
 return count;
}
void negotiate(int rounds){
 vi order;for(int n=1;n<376;n++)if(group[n].size())order.push_back(n);
 int best=100000;
 for(step=0;step<rounds;step++){
 visits=0;
 price=min(320,85+step*3);
 shuffle(order.begin(),order.end(),rng);
 for(int n:order){
 bool need=false;
 for(int k:group[n])need|=tasks[k].redo;
 if(!need)continue;
 paintnet(n,-1);
 for(int k:group[n]){
 auto &t=tasks[k];
 if(!t.redo||t.a<0||plane(t.n))continue;
 bool flip=step&&rng()%2;
 if(!route(t,flip,step?118+rng()%18:125,155000)){
 if(!route(t,!flip,162,700000))cout<<"failed "<<n<<" "<<(t.a<0?to_string(t.a):P[t.a].ref)<<" "<<(t.b<0?to_string(t.b):P[t.b].ref)<<endl;
 }
 }
 paintnet(n,1);
 }
 int c=check(true);
 if(c<best){output(label+".txt");ofstream report(label+".bad");for(auto &t:tasks)if(t.conflict)report<<t.n<<" "<<t.conflict<<" "<<(t.a<0?to_string(t.a):P[t.a].ref)<<" "<<(t.b<0?to_string(t.b):P[t.b].ref)<<" "<<t.path.size()<<endl;output(label+"safe.txt",true);best=c;}
 if(!c)break;
 }
}
int extraId=0;
#include "iot.h"
#include "soft.h"
#include "polish.h"
#include "share.h"
#include "rails.h"
int main(int argc,char**argv){
 label=argv[1];
 if(argc>3)layer1=atoi(argv[3]);
 if(argc>4)rng.seed(atoi(argv[4]));
 #include "init.h"
 initMasks();
 for(int i=0;i<tasks.size();i++)group[tasks[i].n].push_back(i);
 if(argc>5)load(argv[5]);
 if(atoi(argv[2])==1||atoi(argv[2])==2)rail(atoi(argv[2]));
 else if(atoi(argv[2])>5)share(atoi(argv[2]));
 else if(atoi(argv[2])<=-3)optimize(-atoi(argv[2])-2);
 else if(atoi(argv[2])==-2){
 soft=true;bridge(191,1);bridge(2,2);output(label+"raw.txt");
 check(false);negotiate(150);
 }
 else if(atoi(argv[2])==-1)joinplanes();
 else if(atoi(argv[2]))check(false),negotiate(atoi(argv[2]));
 else clean();
}

