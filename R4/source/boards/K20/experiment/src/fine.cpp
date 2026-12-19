#include "align.h"
vector<int>risk(N);
struct Move{
 int a,b,m,run,type;
 double extra;
};
vector<Move> lists[2];
double rt=sqrt(2.);
void initm(){
 for(int d:{0,1})for(int m:{12,9,15,18,22,27,33,40,49,6,7,8}){
 for(int a=1;a<=26;a++){
 if(a*g*(d?1:rt)<2.2)lists[d].push_back({a,0,m,m+a*(d?1:2),1,g*a*(d?(2-rt):2*(rt-1))});
 if(a>=2&&a<=6)for(int b=3;b<32;b++){
 if(g*(d?(a+b)*rt:2*a+b)>2.35)continue;
 lists[d].push_back({a,b,m,m+(d?2:4)*a,2,g*(2*a*(d?2-rt:2*(rt-1))+2*b*(d?rt:1))});
 }
 }}
}
double len(int n){
 double tot=0;
 for(int i:jobs[n]){
 auto &p=T[i].p;
 for(int j=1;j<p.size();j++){
 int r=abs(p[j]-p[j-1]);
 if(r<S)tot+=r==1||r==W?g:g*rt;
 else tot+=.12*(r/S);
 }}
 return tot;
}
void tune(int n,double want){
 double best=want;Path newp;int besti=-1;
 laneinit(n);strongly=0;
 for(int i:jobs[n]){
 auto&t=T[i];auto&p=t.p;
 if((n==138&&i!=1453)||p.size()<15||fixid(i))continue;
 stamp(t,-1);
 for(int u:p)for(int a:oT)risk[u+a]++;
 int end;
 for(int j=0;j+1<p.size();j=end){
 int delta=p[j+1]-p[j];end=j+1;
 while(end+1<p.size()&&p[end+1]-p[end]==delta)end++;
 if(end-j<12)continue;
 int k=find(begin(mv),std::end(mv),delta)-begin(mv);if(k==8)continue;
 int d=k%2;
 vector<Move> tries;
 for(auto x:lists[d])if(x.extra>=.16&&x.extra<=want+.036&&x.run+4<=end-j)tries.push_back(x);
 sort(tries.begin(),tries.end(),[&](Move a,Move b){return abs(want-a.extra)+a.type*.035<abs(want-b.extra)+b.type*.035;});
 for(auto x:tries){
 double err=abs(want-x.extra)+.04*x.type;
 if(err>=best)break;
 if(x.type==2&&x.b<5)continue;
 for(int s=j+2;s+x.run<=end-2;s++){
 int e=s+x.run;
 double pref=err+abs(x.m-14)*.001;
 for(int z=s;z<=e;z++)pref+=lane[p[z]]*.00085;
 if(pref>=best)continue;
 for(int sign:{1,-1}){
 Path b;int v=p[s];
 auto line=[&](int diff,int m){
 int step=mv[(k+diff*sign+8)%8];
 for(int z=0;z<m;z++){
 v+=step;
 if(!valid(v,n)||occ[v].cnt)return false;
 b.push_back(v);
 }
 return true;};
 if(!line(1,x.a))continue;
 if(x.type==2&&(!line(2,x.b)||!line(1,x.a)))continue;
 if(!line(0,x.m)||!line(-1,x.a))continue;
 if(x.type==2&&(!line(-2,x.b)||!line(-1,x.a)))continue;
 if(v!=p[e])abort();
 bool ok=true;
 for(int z=s;z<=e;z++)for(int a:oT)risk[p[z]+a]--;
 double f=pref;
 for(int z=0;z<b.size();z++){
 v=b[z];
 if(z>=3&&z+4<b.size()&&risk[v]){ok=false;break;}
 for(int off:mv)if(occ[v+off].cnt||!valid(v+off,n))f+=.00035;
 }
 for(int z=s;z<=e;z++)for(int a:oT)risk[p[z]+a]++;
 if(!ok||f>=best)continue;
 best=f;besti=i;
 newp.assign(p.begin(),p.begin()+s+1);
 newp.insert(newp.end(),b.begin(),b.end());
 newp.insert(newp.end(),p.begin()+e+1,p.end());
 }
 }
 }
 }
 for(int u:p)for(int a:oT)risk[u+a]--;
 stamp(t,1);
 }
 if(besti>=0)put(besti,newp);
}
int main(int argc,char**argv){
 setup();masks();couples();readall(argv[3],true);initm();
 for(int i:{103,138,176,198,238}){
 int j=partner[i];
 double d=len(i)-len(j);
 if(abs(d)<.22)continue;
 for(int pass=0;pass<2;pass++){
 double r=abs(len(i)-len(j));
 if(r<.24||pass&&r<1.15)break;
 tune(d>0?j:i,r);
 }
 cerr<<i<<" "<<j<<" before "<<d<<" after "<<len(i)-len(j)<<endl;
 }
 dump(argv[1]);
}
