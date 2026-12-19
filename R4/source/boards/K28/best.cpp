#define INCLUDE_PLANES
#include "bridge.cpp"
int score(const Path&r){
 int c=0,prev=-1,d=0;
 for(int p:r){
 if(prev!=-1){
 if(z(p)!=z(prev)){c+=2400;d=0;}
 else{
 int l=z(p);int u=p-prev;
 c+=(abs(u)==1||abs(u)==W?10:14)+(l==3?15:l==2?8:0)+(d&&u!=d?65:0);d=u;
 }
 }
 prev=p;
 }
 return c;
}
int nv(const Path&r){
 int v=0;
 for(int k=1;k<r.size();k++)if(z(r[k])!=z(r[k-1]))++v;
 return v;
}
bool better(Edge&e,int i,int j,Settings s){
 auto&r=e.r;
 if(i>=j||i<0||j>=r.size())return false;
 int lo=(i==0?P[e.b].m:1<<z(r[i])),hi=(j==r.size()-1?P[e.a].m:1<<z(r[j]));
 Pad a={},b={};a.m=hi;b.m=lo;a.p=r[j]%B;b.p=r[i]%B;
 int l=P.size();P.push_back(a);P.push_back(b);
 Edge f={l,l+1,0,e.n};
 auto nr=route(f,s);P.resize(l);
 if(nr.empty())return false;
 Path t(r.begin(),r.begin()+i);
 t.insert(t.end(),nr.begin(),nr.end());t.insert(t.end(),r.begin()+j+1,r.end());
 if(nv(t)>nv(r)||score(t)>=score(r))return false;
 vector<int> vs;
 for(int k=1;k<t.size();k++)if(z(t[k])!=z(t[k-1])){
 for(int u:vs)if(dist(t[k],u)<74)return false;
 vs.push_back(t[k]);}
 r.swap(t);return true;
}
void sub(int rounds,string name){
 vector<int> ids;
 for(int i=first;i<E.size();i++)ids.push_back(i);
 for(int rnd=0;rnd<rounds;rnd++){
 shuffle(ids.begin(),ids.end(),rng);int improves=0,tries=0;
 for(int idx:ids){
 Edge&e=E[idx];auto&r=e.r;
 if(nv(r)==0)continue;
 own(e.n,1);
 auto flag=[&](int a){visit(e,[&](int p,bool v){
 if(v)for(int d:stencil.vv)T[p+d].flag+=a;else C[p].flag+=a;});};
 flag(-1);
 for(int it=0;it<2;it++){
 vector<int> vias;
 for(int i=1;i<r.size();i++)if(z(r[i])!=z(r[i-1]))vias.push_back(i);
 bool changed=false;
 for(int k=0;k<vias.size();k++){
 int margin=50+rng()%(rnd%2?140:65);
 int i=k?max(vias[k-1],vias[k]-margin):0;
 int j=(k+1==vias.size())?(int)r.size()-1:min(vias[k+1]-1,vias[k]+margin);
 if(k+1<vias.size()&&(z(r[i])==z(r[vias[k+1]])||rng()%3||k||i>0)){
 j=(k+2==vias.size())?(int)r.size()-1:min(vias[k+2]-1,vias[k+1]+margin);
 }
 if(j-i>600&&rnd==0)continue;
 if((i>0||P[e.b].m<15)&&(j+1<r.size()||P[e.a].m<15)&&z(r[i])!=z(r[j])&&j==vias[k]+margin)continue;
 Settings s={int(min(115000,10000+(j-i)*100)),15+rnd%4,44,2070,0,1,5,10,bool((idx+rnd+k)%2)};
 ++tries;
 if(better(e,i,j,s)){changed=true;improves++;break;}
 }
 if(!changed)break;
 }
 flag(1);
 // own() must put the modified path into the occupancy grid
 own(e.n,-1);
 }
 fprintf(stderr,"sub %d attempts %d better %d time %.1f\n",rnd,tries,improves,sec());save(name);
 }
}
#ifndef INCLUDE_REFINE
int main(int argc,char**argv){
 init();load(argv[1]);
 sub(atoi(argv[3]),argv[2]);
}
#endif

