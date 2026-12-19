#define main initial
#include "first.cpp"
#undef main
#include <queue>
#include <ctime>
const int W=1540,H=910,N=W*H,L=6;
const int layers[]={1,2,8,64,256,1024};
static short block[N*L],via[N];
static int dista[N*L],prevv[N*L];
static unsigned short stamp[N*L];
int epoch;
Point pos(int z){return {107.+(z%W)*.1,46.+(z%N/W)*.1};}
int loc(Point p){return int(round((p.x-107)*10))+W*int(round((p.y-46)*10));}
void mark(short &x,int n){if(x==0)x=n;else if(x!=n)x=-1;}
void fillob(Ob o){
 double R=o.r+o.gap+.23;
 int x0=max(0,(int)((o.p.x-o.a-R-107)*10)),x1=min(W-1,int((o.p.x+o.a+R-107)*10));
 int y0=max(0,(int)((o.p.y-o.b-R-46)*10)),y1=min(H-1,int((o.p.y+o.b+R-46)*10));
 for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
 int i=x+y*W;
 Point p=pos(i);
 if(o.intersect(p,.225+o.gap))mark(via[i],o.kind==2?o.n:-1);
 if(o.intersect(p,.045+o.gap+.0044))for(int j=0;j<L;j++)if(o.l&layers[j])mark(block[i+N*j],o.n?o.n:-1);
 }
}
void draw(int n,int l,Point p,Point q,double w,bool output){
 if(output)out<<n<<" "<<l<<" "<<p.x<<" "<<p.y<<" "<<q.x<<" "<<q.y<<" "<<w<<"\n";
 if(!l){fillob({p,0,0,.225,n,4095,.101,1});return;}
 int k=max(1,int(ceil((q-p).len()/.045)));
 for(int j=0;j<=k;j++)fillob({p+(q-p)*(double(j)/k),0,0,w*.5,n,l,.102,2});
}
struct Q{
 int f,g,i;
 bool operator<(const Q& b)const{return f>b.f;}
};
int dirs[]={1,-1,W,-W,W+1,W-1,-W+1,-W-1};
long long pops;
bool route(Ob a,Ob b,int limit,double weight){
 int n=a.n,src=loc(a.p),dst=loc(b.p);
 epoch++;
 priority_queue<Q> heap;
 auto push=[&](int u,int i,int g){
 if(stamp[i]==epoch&&dista[i]<=g)return;
 if(block[i]&&block[i]!=n)return;
 stamp[i]=epoch;dista[i]=g;prevv[i]=u;
 int x=abs(i%W-dst%W),y=abs(i%N/W-dst/W);
 int h=int(weight*(10*max(x,y)+4*min(x,y)));
 if(!(layers[i/N]&b.l))h+=260;
 heap.push({g+h,g,i});
 };
 for(int j=0;j<L;j++)if(a.l&layers[j])push(-1,src+j*N,0);
 int count=0;
 while(!heap.empty()&&count<limit){
 auto [f,g,i]=heap.top();heap.pop();
 if(g!=dista[i])continue;
 count++;pops++;
 if(i%N==dst&&(b.l&layers[i/N])){
 vector<int> path;
 for(int u=i;u!=-1;u=prevv[u])path.push_back(u);
 vector<Point> holes;
 for(int j=1;j<path.size();j++)if(path[j]/N!=path[j-1]/N){
 Point q=pos(path[j]);for(auto t:holes)if((q-t).len()<.45)return false;
 holes.push_back(q);}
 for(int j=0;j+1<path.size();){
 int k=j+1,d=path[k]-path[j];
 if(abs(d)>=N)draw(n,0,pos(path[j]),pos(path[j]),.45,true);
 else{
 while(k+1<path.size()&&path[k+1]-path[k]==d)k++;
 draw(n,layers[path[j]/N],pos(path[j]),pos(path[k]),.09,true);}
 j=k;}
 return true;
 }
 int last=i-prevv[i];
 for(int k=0;k<8;k++)push(i,i+dirs[k],g+(k<4?10:14)+(last==dirs[k]||abs(last)>=N?0:21));
 if(!via[i%N]||via[i%N]==n)for(int k=0;k<L;k++)if(k!=i/N)push(i,i%N+k*N,g+285);
 }
 return false;
}
int main(int argc,char**argv){
 initial();out.close();out.open("next.txt");out.precision(10);
 for(int i=0;i<N;i++){
 Point p=pos(i);
 if(p.x<107.3||p.x>259.6||p.y<46.3||p.y>135.7)for(int j=0;j<L;j++)block[i+j*N]=-1;
 if(p.x<107.5||p.x>259.38||p.y<46.5||p.y>135.5)via[i]=-1;
 }
 for(auto a:pads)fillob(a);string line;ifstream masks("extract.log");while(getline(masks,line))if(line.find("mask ")==0){istringstream ss(line);string s;int l;double x,y,X,Y;ss>>s>>l>>x>>y>>X>>Y;fillob({{(x+X)/2,(y+Y)/2},(X-x)/2,(Y-y)/2,0,-1,l==1?1:2,.05,0});}
 ifstream is("first.txt");
 int n,l;Point p,q;double w;
 while(is>>n>>l>>p.x>>p.y>>q.x>>q.y>>w)draw(n,l,p,q,w,true);
 vector<tuple<double,int,int>> todo;
 for(auto &[net,v]:nets)if(!plane(net)){
 for(int i:v)for(int j:v)if(j<i&&root(i)!=root(j))todo.emplace_back((pads[i].p-pads[j].p).len(),i,j);
 }
 sort(todo.begin(),todo.end());
 int cnt=0,bad=0;
 for(auto [d,i,j]:todo){
 if(root(i)==root(j))continue;
 if(route(pads[i],pads[j],atoi(argv[1]),atof(argv[2]))||route(pads[j],pads[i],atoi(argv[1]),atof(argv[2]))){pa[root(i)]=root(j);cnt++;}
 else bad++;
 if((cnt+bad)%100==0)cerr<<cnt<<" "<<bad<<" "<<clock()<<" "<<pops<<" "<<d<<endl;
 }
 cerr<<cnt<<" "<<bad<<" "<<clock()<<" "<<pops<<endl;
}

