#define LIB
#include "tunelocal.h"
int hits;

int partner[600];vector<int>resetlane;
bool fixid(int i){return i==514||i==685||i==1182||i==1264||i==1271||i==1276;}
void couples(){
 for(auto [i,j]:vector<pair<int,int>>{{12,13},{19,26},{20,27},{69,74},{82,83},{92,93},{103,104},{105,106},{107,108},{109,110},{129,130},{138,152},{176,177},{191,203},{198,212},{208,221},{238,246},{289,290},{295,296},{305,306},{318,319},{320,321},{322,323},{384,385},{386,387},{388,389},{390,391},{392,393},{394,395},{396,397},{471,472},{473,474}}){
  partner[i]=j;partner[j]=i;
 }}
double metric(const Path&p){
 int q=-1;double len=0;
 for(int u:p){if(q>=0){int d=abs(u-q);
 len+=d>=S?1.2:(d==1||d==W?1:1.41421356)*g;
 }q=u;}
 return len;}
double otherlen;
int nv(const Path&p){int c=0,q=-1;for(int u:p){if(q>=0&&abs(q-u)>=S)c++;q=u;}return c;}
void laneinit(int n){
 strongly=0;
 for(int a:resetlane)lane[a]=0;
 resetlane.clear();
 if(!partner[n])return;
 strongly=iter%2?20:13;otherlen=0;
 for(int j:jobs[partner[n]]){
 auto &p=T[j].p;otherlen+=metric(p);
 for(int u:p){
 for(int y=-11;y<=11;y++)for(int x=-11;x<=11;x++){
 int r=x*x+y*y,v=u+x+y*W;
 if(r>121||v<0||v>=N)continue;
 if(!lane[v])resetlane.push_back(v);
 int d= r<=25?16:r<=40?13:r<=64?8:4;
 lane[v]=max<int>(lane[v],d);
 }
 }
 }}
int objective(const Path&p){
 int c=edgecost(p);
 if(strongly&&otherlen>0)c+=min(6000,int(abs(metric(p)-otherlen)*270));
 return c;}
bool improve(Job&t,int l,int r){
 auto&p=t.p;int m=p.size();
 if(m<=1||r<=l||m<=r)return false;
 if(t.j<0&&(l||r!=m-1))return false;
 while(l>0&&abs(p[l]-p[l-1])>=S)l--;
 while(r+1<m&&abs(p[r+1]-p[r])>=S)r++;
 Path a=search(t,l==0?-1:p[l],r==m-1?-1:p[r]);
 if(a.empty())return false;
 Path b(p.begin(),p.begin()+l);
 b.insert(b.end(),a.begin(),a.end());b.insert(b.end(),p.begin()+r+1,p.end());
 if(safe(b)&&nv(b)<=nv(p)&&metric(b)<metric(p)+2.25*(nv(p)-nv(b))+.28&&objective(b)<objective(p)&&(!strongly||abs(metric(b)-otherlen)<=abs(metric(p)-otherlen)+0.03)){p=move(b);hits++;return true;}
 return false;
}
void estimate(){
 double tot=0;int vs=0,turns=0,free=0;
 for(auto&t:T){
 int pr=-1,dir=0;
 for(int u:t.p){
 if(pr>=0){
 int d=u-pr;
 if(abs(d)>=S)vs++;
 else tot+=g*(abs(d)==1||abs(d)==W?1:1.41421);
 turns+=dir!=d;dir=d;
 }
 pr=u;
 }
 }
 cerr<<" length "<<tot<<" vias "<<vs<<" seg "<<turns<<" time "<<clock()/1000.<<endl;
}
void fee(int u,int r,int w){
 int a=u%S;
 for(int y=-r;y<=r;y++)for(int x=-r;x<=r;x++){
 double d=hypot(x,y);if(d>r)continue;
 int p=a+x+y*W;if(p<0||p>=S)continue;
 int c=w*(1.-d/(r+1));
 for(int k=p;k<N+S;k+=S)occ[k].hist=max<int>(occ[k].hist,c);
 }}
int main(int argc,char**argv){
 setup();masks();string tag=argv[1];int iters=atoi(argv[2]);readall(argv[3],true);hard=true;
 for(auto&t:T){stamp(t,-1);clean(t);stamp(t,1);}
 estimate();

 couples();layerfee[1]=2;layerfee[4]=1;
 for(iter=0;iter<iters;iter++){
 shuffle(order.begin(),order.end(),rng);expd=0;hits=0;
 for(int n:order){
 if(partner[n]||n==2)continue;
 laneinit(n);
 viaCost=iter%3==0?1280:iter%3==1?650:480;turnCost=iter%3==0?13:iter%3==1?14:33;
 unnet(n);
 for(int i:jobs[n]){
 auto &t=T[i];if(fixid(i))continue;
 mine(t,-1);
 if(t.j>=0){
 mode=iter%2?1:2;cap=99000;hfactor=iter%3?11:15;
 improve(t,0,t.p.size()-1);
 if(iter%2==0||strongly){
 int r=t.p.size()-1;
 while(r>=15){
 int l=max(0,r-52-int(rng()%58));mode=1+rng()%2;cap=6800;hfactor=strongly?14:11;
 improve(t,l,r);
 if(l==0)break;
 r=min(int(t.p.size())-1,l+int(rng()%27));
 }}
 for(int r=int(t.p.size())-1;r>0;r--){
 if(abs(t.p[r]-t.p[r-1])<S)continue;
 int l=r-1;
 while(l&&abs(t.p[l]-t.p[l-1])<S)l--;
 if(l&&r-l<440&&t.p[r]/S==t.p[l-1]/S){
 int a=max(0,l-17-int(rng()%35)),b=min(int(t.p.size()-1),r+17+int(rng()%35));
 mode=1+rng()%2;cap=33000;hfactor=iter%2?12:16;
 if(improve(t,a,b)){r=min(r,int(t.p.size()));continue;}
 }}
 clean(t);
 }
 mine(t,1);
 }
 renet(n);
 }
 cerr<<iter<<" exp "<<expd<<" better "<<hits;
 score(tag,false);for(auto &t:T)t.drop=false;estimate();dump(tag);
 }
}
