#include "align.h"
double costp(const Path&p,double target){
 int v=nv(p),k=0;
 for(int u:p)k+=16-lane[u];
 double l=metric(p);
 return k*g/16+l*.3+4*abs(l-target)+v*3;
}
int success=0;
bool adjust(int i){
 int n=T[i].n,dep=partner[n];
 if(!dep||!jobs[dep].size())return false;
 laneinit(n);
 auto &t=T[i];double target=otherlen;
 for(int j:jobs[n])if(i!=j)target-=metric(T[j].p);
 if(t.p.size()<24||target<1.)return false;
 strongly=iter%3==0?32:(iter%3==1?54:17);
 mode=iter%2?1:2;hfactor=12+(rng()%5);hard=iter%5==0;
 layerfee[1]=2;cap=430000;viaCost=395;turnCost=27;penalty=(iter/2)%2?155:73;
 unnet(n);mine(t,-1);
 Path p=search(t);
 mine(t,1);renet(n);
 strongly=0;
 if(!p.size()||!safe(p))return false;
 double before=costp(t.p,target),after=costp(p,target);
 if(after>before-.45||nv(p)>nv(t.p)+1||abs(metric(p)-target)>abs(metric(t.p)-target)+.4)return false;
 double len=metric(t.p),newlen=metric(p);
 if(newlen>1.21*len+1.2)return false;
 changes.clear();commitp(i,p);
 auto c=clashes(i);
 if(c.size()>13){rollback(0);return false;}
 for(int j:c)if(fixid(j)||partner[T[j].n]){rollback(0);return false;}
 lockjob[i]=1;stamp(t,600);steps=17;
 int a=0;bool ok=true;
 shuffle(c.begin(),c.end(),rng);
 vector<Path>old;for(int j:c){old.push_back(T[j].p);commitp(j,{});}
 for(int k=0;k<c.size();k++)if(!solve(c[k],old[k],iter%2?2:1,a,false)){ok=false;break;}
 stamp(t,-600);lockjob[i]=0;
 double extra=0;int vias=0;
 if(ok){
 for(auto&[j,q]:changes){
 extra+=metric(T[j].p)-metric(q);vias+=nv(T[j].p)-nv(q);
 }
 if(vias>3||extra>38)ok=false;
 }
 if(!ok){rollback(0);return false;}
 success++;
 cerr<<"adjust "<<n<<" from "<<len<<" to "<<newlen<<" pair "<<target<<" benefit "<<before-after<<" other "<<c.size()<<endl;
 return true;
}
int main(int argc,char**argv){
 setup();masks();couples();readall(argv[3],true);
 string tag=argv[1];vector<int>q;
 for(int n:order)if(partner[n])for(int i:jobs[n])q.push_back(i);
 for(iter=0;iter<atoi(argv[2]);iter++){
 shuffle(q.begin(),q.end(),rng);
 expd=0;
 for(int i:q)adjust(i);
 cerr<<iter<<" succ "<<success<<" exp "<<expd;
 score(tag,false);for(auto&t:T)t.drop=false;
 dump(tag);cerr<<" time "<<clock()/1000.<<endl;
 }
}
