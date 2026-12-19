#include "legallib.h"
int strength=0;
double skew(int n){return (routes[n].tlen-routes[mate[n]].tlen)/100.;}
double score(Net&r){
 if(r.miss)return 1e12;
 int n=r.n;
 double val=r.tlen+660*r.numvia+36*r.bends;
 if(r.plane)val=r.tlen+140*r.numvia+26*r.bends;
 if(mate[n]&&strength){
 auto &s=routes[mate[n]];
 int dev=abs(r.tlen-s.tlen);
 val+=min(1.75,0.8+.3*strength)*dev+230*abs(s.numvia-r.numvia);
 for(auto&p:r.paths)for(int k:p)if(k<VL&&grid[k].pairpref)val-=2+strength;
 }
 return val;
}
bool better(Net& a,Net& b){
 if(a.miss)return false;
 if(a.numvia>b.numvia&&a.tlen+1400*(a.numvia-b.numvia)>b.tlen)return false;
 if(mate[a.n]&&strength&&a.tlen>b.tlen+200&&a.tlen>routes[mate[a.n]].tlen+200)return false;
 return score(a)<score(b);
}
void smooth(int pass){
 hard=true;usebi=false;viaCost=460+70*(pass%4);bendCost=22+5*(pass%3);
 weight=pass%3==0?119:pass%3==1?108:101;
 budget=pass%3==0?65000:pass%3==1?130000:230000;
 strength=pass>1?2:1;
 vector<int> order=ids;
 shuffle(order.begin(),order.end(),rng);popped=0;
 int change=0;
 for(int n:order){
 Net&r=routes[n];
 if(pass>1&&(r.plane||(r.numvia==0&&r.bends<4)))continue;
 Net old=r;
 stamp(r,-1);
 if(pass%2&&r.order.size()==2)swap(r.order[0],r.order[1]),r.anchor[1]=r.order[0];
 solve(r);pairfield(n,1);
 if(!better(r,old))r=move(old);else change++;
 pairfield(n,0);stamp(r,1);
 }
 cerr<<"improved "<<change<<" ";info();
}
int main(int argc,char**argv){
 init();string file=argv[1];restore(argv[2]);info();
 for(int k=0;k<N;k++)grid[k].hist=0;
 for(int pass=0;pass<atoi(argv[3]);pass++){smooth(pass);checkpoint(file+to_string(pass));}
 checkpoint(file);output(file);
 return 0;
}
