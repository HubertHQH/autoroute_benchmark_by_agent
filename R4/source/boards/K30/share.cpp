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
