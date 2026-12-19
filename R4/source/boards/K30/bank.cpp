#define main oldmain
#include "pj2.cpp"
#undef main
int target[S],refkind[5000];
int cap;
bool direct(Link&e,int lim){
 int n=e.n;auto&a=A[e.a];Q.clear();stamp++;
 auto push=[&](int p,int c,int par){
 auto&z=node[p];
 if(z.gen==-stamp||z.gen==stamp&&z.c<=c)return;
 if(!pass(T[p],n)||T[p].occ||c>lim)return;
 z={stamp,c,par};Q.push(c,p,c);
 };
 push(a.p,0,-1);
 while(1){
 auto t=Q.pop();int p=t.p;if(p<0)return false;
 auto&u=node[p];if(u.gen!=stamp||t.c!=u.c)continue;
 u.gen=-stamp;
 if(target[p]&&(!cap||target[p]<0)){
 vector<int>q;
 for(int p0=p;p0>=0;p0=node[p0].pre)q.push_back(p0);
 reverse(q.begin(),q.end());e.P.swap(q);
 return true;
 }
 for(int d:inc){
 int q=p+d;
 if(abs(X(q))>604||abs(Y(q))>861)continue;
 push(q,u.c+((abs(d)==1||abs(d)==W)?10:14)+((u.pre<0||p-u.pre==d)?0:6),p);
 }
 }
}
int keep[5000],taken[S];
struct Site{int cost;vector<int>path;};
map<int,Site> sites(Link&e,int lim){
 int n=e.n;auto&a=A[e.a];Q.clear();stamp++;
 map<int,Site> result;
 auto push=[&](int p,int c,int par){
 auto&z=node[p];
 if(z.gen==-stamp||z.gen==stamp&&z.c<=c)return;
 if(!pass(T[p],n)||T[p].occ||c>lim)return;
 z={stamp,c,par};Q.push(c,p,c);
 };
 push(a.p,0,-1);
 while(1){
 auto t=Q.pop();int p=t.p;if(p<0)return result;
 auto&u=node[p];if(u.gen!=stamp||t.c!=u.c)continue;
 u.gen=-stamp;
 if(pass(V[p],n)&&!V[p].occ&&!taken[p]&&abs(X(p))<=603&&abs(Y(p))<=860){
 vector<int>q;
 for(int p0=p;p0>=0;p0=node[p0].pre)q.push_back(p0);
 reverse(q.begin(),q.end());q.push_back(-1);result[p]={u.c,q};
 }
 for(int d:inc){
 int q=p+d;
 if(abs(X(q))>604||abs(Y(q))>861)continue;
 push(q,u.c+((abs(d)==1||abs(d)==W)?10:14)+((u.pre<0||p-u.pre==d)?0:11),p);
 }
 }
}
void reservevia(const Link&e,int d){
 for(int x:vv)taken[e.P[e.P.size()-2]+x]+=d;
}
void pairsites(int n){
 vector<tuple<double,int,int>> dist;
 for(int i:bynet[n]){
 auto&e=E[i];
 reservevia(e,1);
 if(refkind[e.a]==2)continue;
 for(int j:bynet[n])if(j>i&&refkind[E[j].a]!=2){
 auto&a=A[e.a];auto&b=A[E[j].a];double d=hypot(a.x-b.x,a.y-b.y);
 if(d<4.0)dist.emplace_back(d,i,j);
 }
 }
 if(n==2){
 vector<pair<double,int>> row;
 for(int i:bynet[n]){
 auto&a=A[E[i].a];
 if(refkind[E[i].a]==1&&a.x>116)row.emplace_back(a.y,i);
 }
 sort(row.begin(),row.end());
 for(int i=0;i<row.size();i++){
 for(int k=4;k>=3;k--){
 if(i+k>row.size()||row[i+k-1].first-row[i].first>2.56*(k-1))continue;
 vector<map<int,Site>>v(k);
 for(int j=0;j<k;j++)reservevia(E[row[i+j].second],-1);
 for(int j=0;j<k;j++)v[j]=sites(E[row[i+j].second],235);
 int best=999999,r=0;
 for(auto&[p,u]:v[0]){
 int cost=0,mx=0;bool ok=true;
 for(auto&z:v){
 if(!z.count(p)){ok=false;break;}
 cost+=z[p].cost;mx=max(mx,z[p].cost);
 }
 cost+=mx*2;
 if(ok&&cost<best)r=p,best=cost;
 }
 for(int j=0;j<k;j++){
 int idx=row[i+j].second;
 if(r){E[idx].P=v[j][r].path;keep[idx]=1;}
 reservevia(E[idx],1);
 }
 if(r){i+=k-1;break;}
 }
 }
 }
 sort(dist.begin(),dist.end());
 int ok=0;
 for(auto [d,i,j]:dist){
 if(keep[i]||keep[j])continue;
 auto&a=E[i];auto&b=E[j];
 reservevia(a,-1);reservevia(b,-1);
 int lim1=refkind[a.a]?157:120;
 int lim2=refkind[b.a]?157:120;
 auto x=sites(a,lim1);auto y=sites(b,lim2);
 int cost=770,r=0;
 for(auto&[p,s]:x)if(y.count(p)){
 int t=y[p].cost;int z=s.cost+t+2*max(s.cost,t);
 if(z<cost){cost=z;r=p;}
 }
 if(r){
 a.P=x[r].path;b.P=y[r].path;keep[i]=keep[j]=1;ok++;
 }
 reservevia(a,1);reservevia(b,1);
 }
 for(int i:bynet[n])reservevia(E[i],-1);
 printf("paired %d %d\n",n,ok);
}
void share(int n){
 fill(target,target+S,0);
 for(int a:grp[n])if(A[a].d)target[A[a].p]=-1;
 vector<int> order;
 vector<int> skip(E.size(),0);
 for(int j:bynet[n]){
 mark(E[j],-1);
 auto&e=E[j];
 if(e.P.back()<0&&refkind[e.a]!=2){
 int r=e.P[e.P.size()-2];target[r]=j+1;order.push_back(j);
 }else if(e.P.back()<0)order.push_back(j);
 }
 pairsites(n);
 for(int i:bynet[n])if(keep[i]){auto&e=E[i];skip[i]=1;}

 for(int r=0;r<S;r++)if(target[r]>0&&keep[target[r]-1])target[r]=0;
 stable_sort(order.begin(),order.end(),[](int j,int k){
 return E[j].P.size()>E[k].P.size();
 });
 int joins=0,th=0;
 for(int j:order){
 if(skip[j])continue;
 auto&e=E[j];int r=e.P[e.P.size()-2];
 cap=refkind[e.a]==2;
 int lim=cap?98:refkind[e.a]==1?203:145;
 int t=target[r];target[r]=0;
 if(direct(e,lim)){
 int k=target[e.P.back()]-1;
 joins++;
 if(k>=0){skip[k]=1;target[e.P.back()]=0;}
 else th++;
 }else target[r]=t;
 }
 for(int j:bynet[n])mark(E[j],1);
 printf("shared %d: %d direct PTH %d\n",n,joins,th);
}
int main(int argc,char**argv){
 init();masks();loadAll(argv[1]);Join J;
 FILE*f=fopen("parts.dat","r");for(int i=0;i<A.size();i++)fscanf(f,"%d",&refkind[i]);fclose(f);
 share(1);share(2);
 for(int i=0;i<5;i++){
 J.joins=0;J.doIt(2,i>=2);J.doIt(1,i>=2);
 if(i>=2&&!J.joins)break;
 }
 stats();dump(argv[2]);return 0;
}
