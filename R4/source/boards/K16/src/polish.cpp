#include "post.h"
int sharedVia[S],adj[N];
int direction(int a,int b){
 for(int i=0;i<8;i++)if(a+delta[i]==b)return i;
 return -1;
}
void paint(int n,int skip,bool on){
 for(int i:bynet[n])if(i!=skip){
 int p=-1;
 for(int u:T[i].path){
 if(p>=0){
 if(isvia(p,u))sharedVia[p%S]=on;
 else if(!on)adj[p]=adj[u]=0;
 else {adj[p]|=1<<direction(p,u);adj[u]|=1<<direction(u,p);}
 }
 p=u;
 }
 }
}
int bend=38,viaCost=850,inPlane=8,heur=11;
int increment(int par,int p,int v,int dir){
 int step=dir<4?10:14;
 if(adj[p]&(1<<dir))return 1;
 if((p>=2*S))step+=inPlane;
 if(par>=0&&p-par!=v-p&&abs(par-p)<S){
 int dx=X(p)-X(par),dy=Y(p)-Y(par);
 int dot=dx*(X(v)-X(p))+dy*(Y(v)-Y(p));
 step+=bend+(dot<=0?70:0);
 }
 return step;
}
int measure(const vector<int>& path){
 int d=0;
 for(int i=1;i<path.size();i++){
 int p=path[i-1],v=path[i];
 if(isvia(p,v))d+=sharedVia[p%S]?2:viaCost;
 else d+=increment(i>1?path[i-2]:-1,p,v,direction(p,v));
 }
 return d;
}
vector<int> hard(int A,int B,int limit,int maxpop=160000){
 Pad a=P[A],b=P[B];int n=a.n,t=b.pt();
 vector<int> touched,path;priority_queue<Node>q;
 auto add=[&](int p,int d,int parent){
 if(d>limit||(g[p]&&g[p]<=d))return;
 if(!g[p])touched.push_back(p);
 pa[p]=parent;g[p]=d;
 int dx=abs(X(t)-X(p)),dy=abs(Y(t)-Y(p));
 int h=heur*max(dx,dy)+(heur*4/10)*min(dx,dy)+((p/S!=t/S&&b.z!=3)?viaCost:0);
 q.push({d+h,d,p});
 };
 for(int z=0;z<3;z++)if(z==a.z||a.z==3)add(a.pt()%S+z*S,1,-1);
 while(q.size()&&touched.size()<maxpop){
 auto [f,d,p]=q.top();q.pop();if(g[p]!=d)continue;
 int u=p%S;
 if(p==t||(b.z==3&&u==t%S)){
 for(int i=p;i>=0;i=pa[i])path.push_back(i);
 break;
 }
 for(int i=0;i<8;i++){
 int v=p+delta[i];
 if(occ[v]||(tr[v]&&tr[v]!=n)||(g[v]&&g[v]<=d+1))continue;
 int cost=increment(pa[p],p,v,i);
 add(v,d+cost,p);
 }
 if((!via[u]||via[u]==n)&&(!ban[u]||sharedVia[u])&&!occ[N+u]){
 for(int z=0;z<3;z++)if(z!=p/S)add(u+S*z,d+(sharedVia[u]?2:viaCost),p);
 }
 }
 for(int p:touched)g[p]=0;
 return path;
}
int optimize(int k,int it){
 Task&t=T[k];int n=t.n;
 if(t.j<0||n==192)return 0;
 for(int j:bynet[n])apply(T[j],-1,j==k);
 paint(n,k,true);
 viaCost=(rf(n)||(n>=11&&n<=32))?3000:it==0?950:1250;
 bend=it==0?40:45;
 inPlane=it==0?11:10;
 heur=it==0?12:11;
 int old=measure(t.path),best=conflict(t)?1000000:old;
 if(best>125){
 int a=t.i,b=t.j;
 if(it%2)swap(a,b);
 auto newpath=hard(a,b,best,it==0?145000:260000);
 if(!newpath.empty()&&measure(newpath)<best){
 best=measure(newpath);t.path=move(newpath);
 }
 }
 paint(n,k,false);
 for(int j:bynet[n])apply(T[j],1,j==k);
 return best<old;
}
void test(){
 int c=0;
 for(auto&L:bynet){
 for(int i:L)apply(T[i],-1);
 for(int i:L)if(conflict(T[i]))cout<<"conflict "<<i<<" "<<T[i].n<<endl,c++;
 for(int i:L)apply(T[i],1);
 }
 cout<<"total residual conflicts "<<c<<endl;
}
void bridge(){
 Task t{218,-1,-1,0};
 int p=id(103.15,140.7)+S;for(int i=0;i<=4;i++){t.path.push_back(p);p+=W+1;}
 p=id(103.55,141.2)+S;while(p<=id(103.55,143)+S){t.path.push_back(p);p+=W;}
 bynet[218].push_back(T.size());T.push_back(t);apply(t,1);
}
int main(int argc,char** argv){
 loadpath(argv[3]);test();ground();test();mt19937 rng(79);vector<int> order;
 for(int i=0;i<T.size();i++)order.push_back(i);
 for(int it=0;it<atoi(argv[1]);it++){
 shuffle(order.begin(),order.end(),rng);
 int cnt=0;
 for(int i:order)cnt+=optimize(i,it);
 cout<<clock()<<" optimized "<<cnt<<endl;test();
 writeall(string(argv[2])+to_string(it));
 }
}
