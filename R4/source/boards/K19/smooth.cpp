#include "score.h"
int cost(const Path&p){
 int length=0,bends=0,tiny=0,shared=0,k0=-1,d=0,steps=0;
 for(int k:p){
 if(k>=V||k0<0||k0>=V){k0=k;d=0;steps=0;continue;}
 if(cell[k].own)shared++;
 int delta=k-k0;
 if(delta!=d){
 if(d){
 int b=abs(nbr(d)-nbr(delta));b=min(b,8-b);
 bends+=b==1?1:b==2?8:60;
 tiny+=steps>=5?0:(5-steps);
 }
 d=delta;steps=0;
 }
 length+=nbr(d)&1?14:10;steps++;
 k0=k;
 }
 return length+bends*48+tiny*4-shared*10;
}
bool smooth(Edge&e,int pass){
 auto &p=e.path;
 int best=cost(p);Path improved;
 auto check=[&](int k){
 auto &c=cell[k];return !c.cnt&&(!c.obs||c.obs==e.net());
 };
 for(int a=0;a<p.size();a++){
 if(p[a]>=V)continue;
 bool start=!a||p[a-1]>=V;
 if(!start&&a+1<p.size()&&p[a]-p[a-1]==p[a+1]-p[a])continue;
 int bends=0;
 for(int b=a+1;b<p.size()&&bends<=6;b++){
 if(p[b]>=V)break;
 bool end=b+1==p.size()||p[b+1]>=V;
 if(!end&&p[b+1]-p[b]==p[b]-p[b-1])continue;
 if(++bends<2)continue;
 int dx=p[b]%W-p[a]%W,dy=p[b]/W-p[a]/W;
 int ux=dx<0?-1:1,uy=dy<0?-W:W;
 int nx=abs(dx),ny=abs(dy);
 int dg=ux+uy,straight=nx>ny?ux:uy,sl=abs(nx-ny),dl=min(nx,ny);
 if(dl+sl>900&&bends<3)continue;
 auto test=[&](int d1,int x1,int d2,int x2,int d3,int x3){
 int k=p[a];Path newp;
 for(auto [d,x]:{pair<int,int>{d1,x1},{d2,x2},{d3,x3}}){
 for(int j=0;j<x;j++){
 k+=d;if(!check(k))return;
 newp.push_back(k);
 }}
 if(k!=p[b])exit(3);
 Path t(p.begin(),p.begin()+a+1);t.insert(t.end(),newp.begin(),newp.end());t.insert(t.end(),p.begin()+b+1,p.end());
 int s=cost(t);
 if(s<best){best=s;improved=move(t);}
 };
 test(straight,sl,dg,dl,0,0);
 if(dl&&sl){
 test(dg,dl,straight,sl,0,0);
 if(pass&&bends>2){
 for(int j=1;j<sl;j+=max(1,sl/10))test(straight,j,dg,dl,straight,sl-j);
 for(int j=1;j<dl;j+=max(1,dl/10))test(dg,j,straight,sl,dg,dl-j);
 }}
 }}
 if(improved.empty())return false;
 p=move(improved);return true;
}
int main(int argc,char**argv){
 layers=3;setup();load(argv[1]);pci_setup();
 for(int pass=0;pass<2;pass++){
 int cnt=0;
 for(int i=0;i<edges.size();i++)if(!trunk(i)){
 Edge&e=edges[i];auto &v=same[e.net()];
 if(score(e.path).bend==0)continue;
 for(int j:v){occupy(edges[j].path,-1);if(j!=i)self(edges[j].path,1);}
 for(int j=0;j<18&&smooth(e,pass);j++)cnt++;
 for(int j:v){occupy(edges[j].path,1);if(j!=i)self(edges[j].path,-1);}
 }
 printf("%d changes\n",cnt);cleanup();measure(0);
 }
 repair(.20,false);
 save(argv[2],true);pci_output(argv[2]);return 0;
}
