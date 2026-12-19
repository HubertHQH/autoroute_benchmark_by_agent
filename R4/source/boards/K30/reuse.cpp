#include "re_local.h"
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
void pick(int k,int penalty1,int hc,int radius){
 auto&e=E[k];
 if(e.power()||e.P.size()<6)return;
 bool ck=names[e.n].find("CLK")!=string::npos;
 viaCost=ck?vc*3/2:vc;
 mark(e,-1);removeOthers(k,1);
 int before=value(e);
 vector<Change>changes={{k,e.P}};
 soft=penalty1;room=0;
 bool ok=changePath(k,hc,radius);
 int benefit=before-value(e);
 vector<int>b;
 if(ok&&conflict(e))b=blockers(k);
 removeOthers(k,-1);mark(e,1);soft=0;
 if(!ok)return;
 if(b.size())tries++;
 shuffle(b.begin(),b.end(),rng);
 for(int j:b){
 if(benefit<5||b.size()>7){ok=false;break;}
 auto&u=E[j];
 changes.push_back({j,u.P});
 mark(u,-1);removeOthers(j,1);
 viaCost=names[u.n].find("CLK")!=string::npos?vc*3/2:vc;
 int orig=value(u);
 room=benefit;
 if(u.power()){ok=search(u,500,10,false);}
 else{
 ok=changePath(j,11,12);
 if(!ok&&benefit>235)ok=changePath(j,10,23);
 }
 if(ok)benefit+=orig-value(u);
 removeOthers(j,-1);mark(u,1);
 if(!ok)break;
 }
 if(!ok||benefit<=0){
 for(auto&m:changes){auto&u=E[m.k];mark(u,-1);m.prev.swap(u.P);mark(u,1);}
 }else{
 wins++;avoided+=!b.empty();saved+=benefit;
 }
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
