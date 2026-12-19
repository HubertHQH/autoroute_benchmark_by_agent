#include "align.h"
int vcount(){
 set<int>s;
 for(auto&t:T){
 int q=-1;
 for(int u:t.p){if(q>=0&&abs(q-u)>=S)s.insert(u%S);q=u;}
 }
 return s.size();
}
double planeLen(const Path&p){
 double w=0;
 for(int u:p)if(u/S==1)w+=.081;
 return w;
}
int bars=0,cut=0;
bool saveway(int i,Path p){
 auto&t=T[i];auto&old=t.p;
 if(p.empty()||nv(p)>=nv(old)||!safe(p)||metric(p)>metric(old)+max(3.,.125*metric(old)))return false;
 int ov=vcount();
 changes.clear();commitp(i,p);
 auto v=clashes(i);
 if(v.size()>8){rollback(0);return false;}
 for(int j:v)if(fixid(j)||partner[T[j].n]||T[j].n==2){rollback(0);return false;}
 shuffle(v.begin(),v.end(),rng);
 vector<Path>b;for(int j:v){b.push_back(T[j].p);commitp(j,{});}
 viaCost=845;layerfee[1]=4;
 for(int k=0;k<v.size();k++){
 int j=v[k];auto q=solvepath(j,b[k],true,2);
 if(q.empty()||nv(q)>nv(b[k])||metric(q)>metric(b[k])+max(1.6,.09*metric(b[k]))){rollback(0);return false;}
 commitp(j,q);
 }
 int vs=ov-vcount();
 double dl=0,dg=0;
 vector<int>id;
 for(auto&[j,q]:changes)if(q.size()){
 auto&w=T[j].p;
 dl+=metric(w)-metric(q);
 dg+=planeLen(w)-planeLen(q);
 if(T[j].n>=190&&T[j].n<=262&&metric(w)>metric(q)+.8){rollback(0);return false;}
 }
 if(vs<1||dl>2.0*vs||dg>4){rollback(0);return false;}
 cerr<<"cut "<<i<<" "<<t.n<<" vias "<<vs<<" dist "<<dl<<" moved "<<v.size()<<endl;
 bars++;cut+=vs;return true;
}
bool trial(int i){
 auto&t=T[i];
 if(nv(t.p)<2||fixid(i)||partner[t.n]||t.n==2)return false;
 auto p=t.p;
 auto tryit=[&](int a,int b,int vc){
 unnet(t.n);mine(t,-1);viaCost=vc;
 hard=false;hfactor=11+rng()%4;penalty=iter%3==0?25:iter%3==1?42:87;turnCost=12;layerfee[1]=2;mode=1+rng()%2;
 cap=64000;
 auto v=search(t,a?p[a]:-1,b+1<p.size()?p[b]:-1);
 mine(t,1);renet(t.n);
 if(!v.size())return false;
 Path q(p.begin(),p.begin()+a);
 q.insert(q.end(),v.begin(),v.end());q.insert(q.end(),p.begin()+b+1,p.end());
 return saveway(i,move(q));
 };
 if(tryit(0,p.size()-1,2250))return true;
 vector<int>h;
 for(int j=1;j<p.size();j++)if(abs(p[j]-p[j-1])>=S)h.push_back(j);
 for(int k=0;k+1<h.size();k++){
 int lo=h[k]-1,hi=h[k+1];
 if(p[lo]/S!=p[hi]/S)continue;
 int l=max(k==0?0:h[k-1],lo-12-int(rng()%58)),r=min(k+2==h.size()?int(p.size()-1):h[k+2]-1,hi+12+int(rng()%58));
 if(tryit(l,r,5000))return true;
 }
 return false;
}
int main(int argc,char**argv){
 setup();masks();couples();rng.seed(113);readall(argv[3],true);string tag=argv[1];
 vector<int>q(T.size());iota(q.begin(),q.end(),0);
 for(iter=0;iter<atoi(argv[2]);iter++){
 shuffle(q.begin(),q.end(),rng);expd=0;
 for(int i:q)trial(i);
 cerr<<iter<<" savings "<<cut<<" count "<<vcount()<<" exp "<<expd;
 score(tag,false);for(auto&t:T)t.drop=false;
 dump(tag);cerr<<" time "<<clock()/1000.<<endl;
 }
}
