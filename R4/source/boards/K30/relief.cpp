#include "rays.h"
#include "plane.h"
int who[S];
Planes J;
int maskAt(int p,int n){int r=reg[zgid(p)];return r>0?r:0;}
struct Spot{int score,p,d,len,k,other;bool operator<(Spot&b){return score>b.score;}};
vector<int>sizes;
int calc(int n){
 J.plane(n);sizes.assign(J.dsu.size(),0);
 for(int i=0;i<ZS;i++)if(reg[i]>0)sizes[reg[i]]++;
 return *max_element(sizes.begin(),sizes.end());
}
int viasIn(Link&e){
 int count=0;visit(e,[&](int p){},[&](int p){if(!V[p].own&&plated[p]!=e.n)count++;});return count;
}
bool do_one(int n,int epoch,int minarea,int allowance){
 int L=n+1;
 int base=calc(n),main=max_element(sizes.begin(),sizes.end())-sizes.begin();
 int max2=0;
 for(int i=1;i<sizes.size();i++)if(i!=main)max2=max(max2,sizes[i]);
 printf("%.2fs n %d main %d other %d ",secNow(),n,base/225,max2/225);
 if(max2<minarea*225){puts("enough");return false;}
 fill(who,who+S,0);
 for(int j=0;j<E.size();j++)if(E[j].n!=n){
 visit(E[j],[&](int p){
 if(p/S!=L)return;
 for(int d:st){
 int&v=who[p%S+d];v=(!v||v==j+1)?j+1:-1;
 }
 },[&](int p){
 for(int d:sv){int&v=who[p+d];v=(!v||v==j+1)?j+1:-1;}
 });
 }
 vector<Spot>opts;
 int direct[]={1,W,W+1,W-1,-1,-W,-W-1,1-W};
 for(int p=id(-605,-861);p<=id(605,861);p++){
 if(abs(X(p))>602||who[p]<=0)continue;
 int k=who[p]-1;if(E[k].power())continue;
 for(int d:direct){
 if(maskAt(p-d,n)!=main)continue;
 for(int i=0;i<=13;i++){
 int q=p+d*i;
 if(abs(X(q))>604||abs(Y(q))>861||!pass(T[q+L*S],n))break;
 int r=maskAt(q,n);
 if(r==main)break;
 if(r>0){
 if(sizes[r]>=minarea*225)opts.push_back({int(sizes[r]/225*50)-i*30-int(E[k].P.size()/10)-int(rng()%110),p-d,d,i+2,k,r});
 break;
 }
 if(who[q]&&who[q]!=k+1)break;
 }
 }
 }
 sort(opts.begin(),opts.end());int trials=0;
 vector<vector<int>>seen(E.size());
 printf("choices %d ",int(opts.size()));fflush(stdout);
 for(auto s:opts){
 if(trials>=110)break;
 auto&e=E[s.k];
 auto&f=seen[s.k];
 if(f.size()>=7||any_of(f.begin(),f.end(),[&](int p){return abs(X(p)-X(s.p))+abs(Y(p)-Y(s.p))<12;}))continue;
 f.push_back(s.p);trials++;
 Link reserve={-1,-1,n,0};
 for(int i=-1;i<=s.len;i++)reserve.P.push_back(s.p+i*s.d+L*S);
 mark(e,-1);removeOthers(s.k,1);mark(reserve,1);
 auto prev=e.P;
 int old=value(e),ov=viasIn(e);
 room=allowance;soft=0;
 bool ok=smooth(e,230000,0,14);
 if(ok&&(viasIn(e)>ov+(allowance>850)||int(e.P.size())>int(prev.size())+55))ok=false;
 mark(reserve,-1);removeOthers(s.k,-1);
 int diff=0;
 if(ok){
 int newarea=calc(n);diff=(newarea-base)/225;
 if(diff<minarea)ok=false;
 }
 if(!ok)e.P.swap(prev);
 mark(e,1);
 if(ok){
 printf("gain %d via link %d %s trial %d\n",diff,s.k,names[e.n].c_str(),trials);fflush(stdout);
 return true;
 }
 }
 printf("tried %d\n",trials);return false;
}
int main(int argc,char**argv){
 init();masks();links();restore(argv[1]);for(auto&a:A)if(a.d&&a.n>2)plated[a.p]=a.n;
 viaCost=840;lay[2]=6;lay[3]=3;bend=27;
 int iters=atoi(argv[3]);
 for(int round=0;round<iters;round++){
 bool a=do_one(1,round,atoi(argv[4]),atoi(argv[6]));
 bool b=do_one(2,round,atoi(argv[5]),atoi(argv[6]));
 if(!a&&!b)break;
 dump(string(argv[2])+"tmp");
 }
 auto v=problem(0);if(v.size())return 2;
 stats();dump(argv[2]);
}
