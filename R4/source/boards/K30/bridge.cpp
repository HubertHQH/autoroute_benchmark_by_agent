#include "route.h"
int tag[N];
struct Group{vector<int> pts;};
void bridge(FILE*f){
 int n,m;fscanf(f,"%d%d",&n,&m);vector<Group>G(m+1);
 for(int i=1;i<=m;i++){
 int a,b;fscanf(f,"%d%d",&a,&b);
 auto&v=G[i].pts;
 while(a--){int k;fscanf(f,"%d",&k);if(A[k].kind){
 v.push_back(A[k].p);if(A[k].d)v.push_back(A[k].p+S);
 }}
 while(b--){int r;fscanf(f,"%d",&r);v.push_back(r);v.push_back(r+S);}
 }
 for(int j:bynet[n]){mark(E[j],-1);same(E[j],1);}
 vector<int> order;for(int i=1;i<=m;i++)order.push_back(i);
 stable_sort(order.begin(),order.end(),[&](int i,int j){return G[i].pts.size()<G[j].pts.size();});
 int ok=0;
 for(int i:order){
 if(G[i].pts.empty())continue;
 for(int j=1;j<=m;j++)for(int p:G[j].pts)tag[p]=j;
 ++stamp;Q.clear();
 auto addQ=[&](int q,int c,int p){
 auto&z=node[q];if(z.gen==-stamp||(z.gen==stamp&&z.c<=c))return;
 if(!pass(T[q],n)||T[q].occ)return;
 z={stamp,c,p};Q.push(c,q,c);
 };
 for(int p:G[i].pts)addQ(p,0,-1);
 int goal=-1,lim=120000;
 while(lim-->0){
 auto t=Q.pop();int p=t.p;if(p<0)break;
 auto&z=node[p];if(z.gen!=stamp||t.c!=z.c)continue;
 z.gen=-stamp;
 if(tag[p]&&tag[p]!=i){goal=p;break;}
 int r=p%S;
 if(!V[r].occ&&pass(V[r],n)&&V[r].own>=0&&abs(X(p))<=603&&abs(Y(p))<=860)
 addQ(p<S?p+S:r,z.c+(V[r].own?1:235),p);
 for(int d:inc){
 int q=p+d;
 if(abs(X(q))>604||abs(Y(q))>861)continue;
 addQ(q,z.c+((abs(d)==1||abs(d)==W)?10:14)+((z.pre<0||p-z.pre==d)?0:17),p);
 }
 }
 int target=goal>=0?tag[goal]:-1;
 for(int j=1;j<=m;j++)for(int p:G[j].pts)tag[p]=0;
 if(goal<0)continue;
 Link e={-1,-1,n,0};
 for(int p=goal;p>=0;p=node[p].pre)e.P.push_back(p);
 if(!legalvias(e.P))continue;
 auto&v=G[target].pts;
 v.insert(v.end(),G[i].pts.begin(),G[i].pts.end());G[i].pts.clear();
 v.insert(v.end(),e.P.begin(),e.P.end());
 same(e,1);bynet[n].push_back(E.size());E.push_back(e);ok++;
 }
 printf("n %d groups %d joined %d\n",n,m,ok);
 for(int j:bynet[n]){mark(E[j],1);same(E[j],-1);}
}
int main(int argc,char**argv){
 init();masks();links();restore(argv[1]);FILE*f=fopen(argv[2],"r");bridge(f);bridge(f);stats();dump(argv[3]);
}
