#include <algorithm>
#include <fstream>
#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
using namespace std;
const int W=1450,H=1080,S=W*H,K=6,N=S*K;
int layers[]={0,11,2,4,6,9};
int xx(double x){return round((x-65)*10);}
int yy(double y){return round((y-108)*10);}
double X(int i){return i%W*.1+65;}
double Y(int i){return i%S/W*.1+108;}
short bl[N],vb[S];
int cost[N],prevv[N],vis[N],tick;
void mark(short &a,int n){if(a&&a!=n)a=-1;else a=n;}
void put(int n,int l,double x,double y,double a,double b,double r,double g,int pad,bool grid=false){
 double R=r+g+.24;
 for(int j=max(0,yy(y-b-R));j<=min(H-1,yy(y+b+R));j++)for(int i=max(0,xx(x-a-R));i<=min(W-1,xx(x+a+R));i++){
 int q=j*W+i;
 double dx=max(abs(X(q)-x)-a,0.),dy=max(abs(Y(q)-y)-b,0.),d=sqrt(dx*dx+dy*dy)-r;
 if(d<g+.225+(grid?.006:.003))mark(vb[q],pad&&d<.26?-1:n);
 if(d<g+.05+(grid?-.00001:.019))for(int z=0;z<K;z++)if(l==-1||layers[z]==l)mark(bl[q+z*S],n);
 }
}
struct Cell{int f,g,i;bool operator<(const Cell&b)const{return f>b.f||(f==b.f&&g<b.g);}};
ofstream out("paths");
int del[]={1,1+W,W,W-1,-1,-1-W,-W,1-W};
bool route(int n,double x,double y,int l,double u,double v,int o){
 int st=xx(x)+yy(y)*W+(l==11)*S,en=xx(u)+yy(v)*W+(o==11)*S;
 if(st==en||(bl[st]&&bl[st]!=n)||(bl[en]&&bl[en]!=n))return false;
 ++tick;
 priority_queue<Cell> q;
 auto push=[&](int i,int g,int p){
 if(vis[i]==tick&&cost[i]<=g)return;
 vis[i]=tick;cost[i]=g;prevv[i]=p;
 int dx=abs(i%W-en%W),dy=abs(i%S/W-en%S/W);
 q.push({g+13*max(dx,dy)+5*min(dx,dy)+(i/S!=en/S?240:0),g,i});
 };
 push(st,0,-1);
 for(int count=0;!q.empty()&&count<32000;count++){
 auto [f,g,i]=q.top();q.pop();
 if(cost[i]!=g)continue;
 if(i==en){
 vector<int> path;
 for(int j=i;j!=-1;j=prevv[j])path.push_back(j);
 vector<int> via;
 for(int j=1;j<path.size();j++)if(path[j]/S!=path[j-1]/S){
 for(int a:via)if(hypot(X(a)-X(path[j]),Y(a)-Y(path[j]))<.5)return false;
 via.push_back(path[j]);
 }
 for(int j=0;j<path.size();j++){
 int a=path[j];
 put(n,layers[a/S],X(a),Y(a),0,0,.05,.1,0,true);
 }
 for(int j=1;j<path.size();){
 int a=path[j-1],b=path[j++],d=b-a;
 while(j<path.size()&&path[j]-b==d)b=path[j++];
 int z=a/S==b/S?layers[a/S]:-1;
 if(z==-1)put(n,-1,X(a),Y(a),0,0,.225,.1,1);
 out<<n<<" "<<z<<" "<<X(a)<<" "<<Y(a)<<" "<<X(b)<<" "<<Y(b)<<" "<<(z==-1?.45:.1)<<"\n";
 }
 out<<"\n";return true;
 }
 for(int k=0;k<8;k++){
 int j=i+del[k];if(bl[j]&&bl[j]!=n)continue;
 push(j,g+10+(k%2)*4+(prevv[i]!=-1&&i-prevv[i]!=del[k]?18:0)+(i/S<2),i);
 }
 int w=i%S;
 if(!vb[w]||vb[w]==n)for(int z=0;z<K;z++)if(z!=i/S)push(w+z*S,g+300,i);
 }
 return false;
}
int main(){
 for(int q=0;q<S;q++){
 double x=X(q),y=Y(q);
 if(x<69.3||x>206.5||y<112||y>201.1||(x<82.6&&y<125))for(int z=0;z<K;z++)bl[q+z*S]=-1;
 if(x<74.3||x>206.3||y<112.1||y>201||(x<82.8&&y<125.1))vb[q]=-1;
 if(x<114.1&&y>=200.5) {bl[q]=bl[q+S]=bl[q+S*2]=vb[q]=-1;}
 }
 ifstream geo("geo"),todo("todo");
 int n,l,t;double x,y,a,b,r,g;
 while(geo>>n>>l>>x>>y>>a>>b>>r>>g>>t)put(n,l,x,y,a,b,r,g,t);
 int j=0;
 while(todo>>n>>x>>y>>l>>a>>b>>t)j+=route(n,x,y,l,a,b,t);
 cout<<j<<endl;
}
