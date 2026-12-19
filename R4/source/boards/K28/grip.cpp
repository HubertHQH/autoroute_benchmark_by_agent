#define INCLUDE
#include "groutr.cpp"
mt19937 rng(8433);
int bad(){int k=0;for(auto&e:E)k+=e.r.empty();return k;}
void mark(const Edge&e,int sign){
 visit(e,[&](int p,bool via){
 if(via){
 for(int d:stencil.vv)T[p+d].flag+=sign;
 for(int d:stencil.vt)for(int j=0;j<4;j++)C[p+d+j*B].flag+=sign;
 }else{
 for(int d:stencil.tv)T[p%B+d].flag+=sign;
 for(int d:stencil.tt)C[p+d].flag+=sign;
 }
 });
}
vector<int> conflicts(Edge&e){
 mark(e,1);vector<int> ids;
 for(int i=first;i<E.size();i++){
 auto&b=E[i];if(b.n==e.n)continue;
 for(int k=0;k<b.r.size();k++){
 int p=b.r[k];
 if(C[p].flag||(k&&z(p)!=z(b.r[k-1])&&T[p%B].flag)){
 ids.push_back(i);break;}
 }
 }
 mark(e,-1);return ids;
}
void learn(Edge&e,int increment){
 visit(e,[&](int p,bool v){
 auto&c=v?T[p]:C[p];
 if(!c.cnt)return;
 if(v){for(int d:stencil.vv){auto&h=T[p+d].hist;h=min(2000,h+increment*3);}}
 else{for(int d:stencil.tt){auto&h=C[p+d].hist;h=min(500,h+increment);}}
 });
}
Path attempt(int i,Settings s){
 auto&e=E[i];own(e.n,1);
 auto r=route(e,s);
 own(e.n,-1);return r;
}
void fillin(int lim,int weight,bool rev){
 Settings s={lim,weight,35,720,0,6,6,100,rev};
 for(int i=first;i<E.size();i++){
 auto&e=E[i];if(!e.r.empty())continue;
 e.r=attempt(i,s);paint(e,1);
 }
 fprintf(stderr,"hard remaining %d %.2f\n",bad(),sec());
}
void rip(int iter,string dest){
 int best=bad();
 for(int step=0;step<iter&&bad();step++){
 vector<int> todo;
 for(int i=first;i<E.size();i++)if(E[i].r.empty())todo.push_back(i);
 shuffle(todo.begin(),todo.end(),rng);
 int kicks=0,stalls=0;
 for(int i:todo){
 auto&e=E[i];if(e.r.size())continue;
 e.trials++;
 bool rev=(e.trials%2)==0;
 Settings s={e.trials%3==1?120000:430000,24,30,630,0,5,6,step<6?100:step<12?29:18,rev};
 auto r=attempt(i,s);
 if(r.size()){e.r=move(r);paint(e,1);continue;}
 s.lim=500000;s.pen=24+rng()%45;s.weight=20+rng()%7;
 r=attempt(i,s);
 if(!r.size()){stalls++;continue;}
 e.r=move(r);auto ids=conflicts(e);
 if(ids.size()>min(12,3+e.trials/2)){e.r.clear();stalls++;continue;}
 learn(e,4+step/10);
 paint(e,1);
 for(int j:ids){
 auto&b=E[j];paint(b,-1);b.r.clear();kicks++;
 }
 for(int j:ids){
 auto&b=E[j];s.pen=0;s.lim=110000;s.weight=24;s.rev=rng()%2;
 b.r=attempt(j,s);paint(b,1);
 }
 }
 fprintf(stderr,"pass %d kick %d stalls %d left %d %.1f\n",step,kicks,stalls,bad(),sec());
 if(bad()<best){best=bad();save(dest);}
 }
 for(int i=0;i<E.size();i++)if(E[i].r.empty()){
 auto&e=E[i];
 fprintf(stderr,"miss %d net %d %s %s %.1f/%.1f %s %.1f/%.1f %d\n",i,e.n,P[e.a].name.c_str(),P[e.a].ref.c_str(),P[e.a].a,P[e.a].b,P[e.b].ref.c_str(),P[e.b].a,P[e.b].b,e.trials);
 }
}
#ifndef INCLUDE_RIP
int main(int argc,char**argv){
 init();load(argv[1]);
 fillin(500000,26,true);
 save(argv[2]);rip(atoi(argv[3]),argv[2]);
}
#endif

