#include "ch_local.h"
int tags[N],vt[S],iterId;
vector<int> blockers(int k){
 vector<int>v;
 ++iterId;
 visit(E[k],[&](int p){
 if(!T[p].occ)return;
 for(int d:st)tags[p+d]=iterId;
 for(int d:sv)vt[p%S+d]=iterId;
 },[&](int p){
 if(!V[p].occ)return;
 for(int d:sv)for(int l=0;l<4;l++)tags[p+d+l*S]=iterId;
 for(int d:vv)vt[p+d]=iterId;
 });
 for(int i=0;i<E.size();i++){
 auto&e=E[i];if(e.n==E[k].n)continue;
 int prev=-1;
 for(int p:e.P){
 if((p>=0&&tags[p]==iterId)||((p<0||prev>=0&&p/S!=prev/S)&&vt[prev%S]==iterId)){v.push_back(i);break;}
 prev=p;
 }
 }
 return v;
}
struct Change{int k;vector<int>prev;};
void flipLink(Link&e){
 reverse(e.P.begin(),e.P.end());swap(e.a,e.b);
}
bool changePath(int k,int hc,int radius){
 auto&e=E[k];
 bool rev=rng()%2;
 if(rev)flipLink(e);
 bool ok=smooth(e,330000,hc,radius);
 if(rev)flipLink(e);
 return ok;
}
int wins,tries,avoided,saved;
int phase;
int vc=460;
void protect(const Link&e,int sign){
 visit(e,[&](int p){
 for(int d:st)T[p+d].hist+=sign;
 for(int d:sv)V[p%S+d].hist+=sign;
 },[&](int p){
 for(int d:sv)for(int l=0;l<4;l++)T[p+d+l*S].hist+=sign;
 for(int d:vv)V[p+d].hist+=sign;
 });
}
int congestion(int k,int pc,int hc,int radius){
 vector<Change> changes;vector<int>next={k};int benefit=0;
 int cause=-1;
 for(int i=0;i<next.size();i++){
 int j=next[i];auto&e=E[j];
 if(i&& !hits(j,0))continue;
 if(changes.size()>=6||i&&benefit<8){cause=j;break;}
 bool ck=names[e.n].find("CLK")!=string::npos;
 mark(e,-1);removeOthers(j,1);
 viaCost=ck?vc*3/2:vc;
 int old=value(e);
 room=benefit;
 auto P=e.P;bool ok=false;
 if(i==0){
 soft=pc;ok=changePath(j,hc,radius);
 }else{
 soft=0;
 if(e.power()){ok=search(e,500,10,false);}
 else{
 ok=changePath(j,6,11);
 if(!ok&&benefit>120&&changes.size()<5){
 soft=max(52,pc*2);ok=changePath(j,7,14);
 }
 }
 }
 soft=0;
 if(ok){
 benefit+=old-value(e);
 if(conflict(e)){
 auto b=blockers(j);shuffle(b.begin(),b.end(),rng);
 if(i==0)tries++;
 for(int t:b){
 if(find(next.begin(),next.end(),t)==next.end())next.push_back(t);
 }
 }
 protect(e,1);changes.push_back({j,move(P)});
 }
 removeOthers(j,-1);mark(e,1);
 if(!ok){cause=j;break;}
 if(benefit<=0||next.size()>7){cause=j;break;}
 }
 for(auto&m:changes)protect(E[m.k],-1);
 if(cause<0&&changes.size()>1)for(auto&m:changes)if(hits(m.k,0)){cause=k;break;}
 if(cause>=0){
 for(auto&m:changes){auto&e=E[m.k];mark(e,-1);m.prev.swap(e.P);mark(e,1);}
 return cause;
 }
 wins++;avoided+=changes.size()>1;saved+=benefit;
 return -1;
}
void pick(int k,int pc,int hc,int radius){
 auto&e=E[k];if(e.power()||e.P.size()<8)return;
 vector<int>bad;
 for(int j=0;j<3;j++){
 int c=congestion(k,pc,hc,radius);
 if(c<0||c==k)break;
 protect(E[c],1);bad.push_back(c);
 pc=pc*13/10;
 }
 for(int c:bad)protect(E[c],-1);
}

int main(int argc,char**argv){
 init();masks();links();restore(argv[1]);for(auto&a:A)if(a.d&&a.n>2)plated[a.p]=a.n;
 vector<int>ord(E.size());iota(ord.begin(),ord.end(),0);
 for(int i=0;i<atoi(argv[3]);i++){
 shuffle(ord.begin(),ord.end(),rng);wins=tries=avoided=saved=0;
 vc=atoi(argv[4]);bend=atoi(argv[5]);lay[2]=atoi(argv[6]);lay[3]=atoi(argv[7]);
 for(int k:ord)pick(k,atoi(argv[8])*(80+rng()%45)/100,atoi(argv[9]),atoi(argv[10]));
 printf("pass %d wins %d moved %d/%d gain %d expand %lld ",i,wins,avoided,tries,saved,expanded);stats();
 auto v=problem(0);if(v.size()){printf("conflicts %d\n",int(v.size()));return 1;}
 dump(string(argv[2])+to_string(i));
 }dump(argv[2]);
}
