#define main initial
#include "base3.cpp"
#undef main
#include <queue>
#include <ctime>
const int W=1540,H=910,N=W*H,L=6;
const int layers[]={1,2,8,64,256,1024};
static short block[N*L],via[N],bv[N],vip[N];
static int dista[N*L],prevv[N*L];
static unsigned short stamp[N*L];
int epoch;
Point pos(int z){return {107.0355+(z%W)*.1,45.9605+(z%N/W)*.1};}
int loc(Point p){if(abs(p.y-108.95)<1e-5&&p.x>111.45&&p.x<113.04)p.x+=p.x<112?.09:-.09;return int(round((p.x-107.0355)*10))+W*int(round((p.y-45.9605)*10));}
void mark(short &x,int n){if(x==0)x=n;else if(x!=n)x=-1;}
void fillob(Ob o){
 double R=o.r+o.gap+.23;
 int x0=max(0,(int)((o.p.x-o.a-R-107.0355)*10)),x1=min(W-1,int((o.p.x+o.a+R-107.0355)*10));
 int y0=max(0,(int)((o.p.y-o.b-R-45.9605)*10)),y1=min(H-1,int((o.p.y+o.b+R-45.9605)*10));
 for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
 int i=x+y*W;
 Point p=pos(i);
 if(o.intersect(p,.225+o.gap)){
 bool center=o.kind==0&&o.n>0&&o.l==1&&abs(o.r-.25)<.001&&p.x>170&&p.x<197&&p.y>76&&p.y<104&&(o.p-p).len()<.002;
 if(center)vip[i]=1;
 mark(via[i],o.kind==2||center?o.n:-1);
 if(o.l&13)mark(bv[i],o.kind==2||center?o.n:-1);
 }
 if(o.intersect(p,.0375+o.gap+.0046))for(int j=0;j<L;j++)if(o.l&layers[j])mark(block[i+N*j],o.n?o.n:-1);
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
void setup(){
 initial();out.close();out.open("fixed4.txt");out.precision(10);
 for(int i=0;i<N;i++){
 Point p=pos(i);
 if(p.x<107.3||p.x>259.6||p.y<46.3||p.y>135.7)for(int j=0;j<L;j++)block[i+j*N]=-1;
 if(p.x<107.5||p.x>259.38||p.y<46.5||p.y>135.5)via[i]=-1;
 }
 for(auto a:pads)fillob(a);string line;ifstream masks("extract.log");while(getline(masks,line))if(line.find("mask ")==0){istringstream ss(line);string s;int l;double x,y,X,Y;ss>>s>>l>>x>>y>>X>>Y;fillob({{(x+X)/2,(y+Y)/2},(X-x)/2,(Y-y)/2,0,-1,l==1?1:2,.05,0});}
 ifstream is("base3.txt");
 int n,l;Point p,q;double w;
 while(is>>n>>l>>p.x>>p.y>>q.x>>q.y>>w)draw(n,l,p,q,w,true);
}
