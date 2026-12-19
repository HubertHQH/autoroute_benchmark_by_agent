#include "plane.h"
struct Join:Planes{
 int joins=0;
 bool routeTo(int from,int mode){
 int goal=-1,target=0,best=Hard;bool endvia=false;
 Q.clear();stamp++;
 auto push=[&](int p,int c,int par){
 if(c>=best)return;
 auto&z=node[p];
 if(z.gen==-stamp||(z.gen==stamp&&z.c<=c))return;
 if(!pass(T[p],n)||T[p].occ)return;
 z={stamp,c,par};Q.push(c,p,c);
 };
 for(int p:pts[from])if(p/S<2||mode&&p/S!=L)push(p,0,-1);
 int lim=5000000;
 while(lim-->0){
 auto t=Q.pop();int p=t.p;if(p<0||t.c>=best+4)break;
 auto&u=node[p];if(u.gen!=stamp||t.c!=u.c)continue;
 u.gen=-stamp;
 if(label[p]&&root(label[p])!=from&&u.c<best){
 goal=p;target=root(label[p]);best=u.c;endvia=false;
 }
 int r=p%S;int l=p/S;
 if(!V[r].occ&&pass(V[r],n)&&V[r].own>=0&&abs(X(p))<=603&&abs(Y(p))<=860){
 int cost=u.c+(V[r].own?2:285);
 if(cost<best){
 int a=reg[zgid(r)];
 if(a>0&&root(a)!=from&&!V[r].own){
 goal=p;target=root(a);best=cost;endvia=true;
 }
 for(int z=0;z<4;z++)if(z!=l&&z!=L&&(z<2||mode))push(r+S*z,cost,p);
 }
 }
 for(int d:inc){
 int q=p+d;
 if(abs(X(q))>604||abs(Y(q))>861)continue;
 push(q,u.c+((abs(d)==1||abs(d)==W)?10:14)+((u.pre<0||p-u.pre==d)?0:22)+(l>1?28:0),p);
 }
 }
 if(goal<0)return false;
 Link e={-1,-1,n,0};
 for(int p=goal;p>=0;p=node[p].pre)e.P.push_back(p);
 reverse(e.P.begin(),e.P.end());if(endvia)e.P.push_back(-1);
 if(!legalvias(e.P))return false;
 join(from,target);int k=root(from);
 visit(e,[&](int p){k=color(p,k);},[&](int p){k=contact(p,k);});
 bynet[n].push_back(E.size());E.push_back(e);same(e,1);joins++;return true;
 }
 void doIt(int net,int mode){
 plane(net);int cc=count();
 if(cc<2)return;
 for(int k:bynet[n]){mark(E[k],-1);same(E[k],1);}
 vector<int> order;
 for(int i=1;i<pts.size();i++)if(!pts[i].empty())order.push_back(i);
 stable_sort(order.begin(),order.end(),[&](int i,int j){return pts[i].size()<pts[j].size();});
 for(int i:order)if(!pts[i].empty()&&count()>1)routeTo(i,mode);
 for(int k:bynet[n]){mark(E[k],1);same(E[k],-1);}
 if(count()<=5&&count()>=2){for(int k=0;k<pts.size();k++)if(pts[k].size()&&pts[k].size()<10000){
 printf("orphan %d size %d at",n,int(pts[k].size()));
 for(int p:pts[k])if(p/S==0&&p==pts[k][0])printf(" %.1f,%.1f",X(p)*g,Y(p)*g);puts("");
 }}
 printf("net %d groups %d => %d %.3fs\n",n,cc,count(),secNow());
 }
};
void loadAll(string s){
 FILE*f=fopen((s+".paths").c_str(),"r");assert(f);
 E.clear();
 int n,a,b,d;
 while(fscanf(f,"%d%d%d%d",&n,&a,&b,&d)==4){
 Link e={a,b,n,0};e.P.resize(d);for(auto&p:e.P)fscanf(f,"%d",&p);mark(e,1);
 bynet[n].push_back(E.size());E.push_back(e);
 }fclose(f);
}
int main(int argc,char**argv){
 init();masks();loadAll(argv[1]);Join J;
 for(int i=0;i<5;i++){
 J.joins=0;J.doIt(2,i>=2);J.doIt(1,i>=2);
 if(i>=2&&!J.joins)break;
 }
 stats();dump(argv[2]);return 0;
}
