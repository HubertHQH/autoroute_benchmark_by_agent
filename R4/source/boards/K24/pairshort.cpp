#include "powerlib.h"
short who[N];
bool fix[1000];
void paint(int n,int s){
 Net &r=routes[n];stamp(r,s);
 for(auto&p:r.paths)for(int k:p)who[k]=s==1?n:0;
}
vector<int> obstacles(Net&r){
 set<int> setn;
 for(auto&p:r.paths)for(int k:p)if(grid[k].occ){
 if(k<VL){
 for(int d:tt)setn.insert(who[k+d]);
 for(int d:tv)setn.insert(who[VL+xy(k)+d]);
 }else{
 for(int d:vvlist)setn.insert(who[k+d]);
 for(int z=0;z<L;z++)for(int d:tv)setn.insert(who[xy(k)+z*S+d]);
 }
 }
 setn.erase(0);
 return vector<int>(setn.begin(),setn.end());
}
double cost(Net&r){
 if(r.miss)return 1e12;
 int n=r.n;
 double val=r.tlen+675*r.numvia+36*r.bends;
 if(mate[n]){
 auto&s=routes[mate[n]];
 double dev=abs(r.tlen-s.tlen);
 val+=2.3*dev+300*abs(s.numvia-r.numvia);
 pairfield(n,1);
 for(auto&p:r.paths)for(int k:p)if(k<VL&&grid[k].pairpref)val-=3.1;
 pairfield(n,0);
 }
 return val;
}
void flip(Net&r){
 if(r.order.size()==2)swap(r.order[0],r.order[1]),r.anchor[1]=r.order[0];
}
double benefit(Net&r,Net&old){
 if(r.miss)return -1e12;
 if(r.tlen>old.tlen+500&&r.numvia>=old.numvia)return -1e12;
 if(r.tlen>old.tlen+980)return -1e12;
 return cost(old)-cost(r);
}
int good=0,tries=0,moves=0;
bool improve(int n,int pass){
 Net&r=routes[n];Net old=r;
 if(fix[n]||!mate[n]||r.tlen-routes[mate[n]].tlen<550)return false;
 bool longer=mate[n]&&r.tlen-routes[mate[n]].tlen>260;
 bool hot=longer||r.numvia>=3||(r.numvia==2&&!mate[n]&&r.tlen<2100);
 if(pass>0&&!hot)return false;
 if(pass==0&&r.tlen<200&&!r.numvia)return false;
 paint(n,-1);bool changed=false;
 viaCost=pass%2?290:390;bendCost=pass%2?27:32;
 for(int trial=0;trial<2;trial++){
 if(pass==0&&trial&&!hot)continue;
 hard=pass==0||trial==1;
 budget=pass==0?1200000:460000;
 weight=pass==0?101:(trial?107:105);
 pen=pass%3==1?55:pass%3==2?115:180;
 usebi=false;
 if((pass+trial)%2)flip(r);
 solve(r);tries++;
 double score=benefit(r,old);
 bool accept=false;
 if(score>2){
 auto block=obstacles(r);
 if(block.empty())accept=(r.numvia<=old.numvia);
 else if(block.size()<=2&&score>240){
 bool ok=true;
 for(int m:block)if(fix[m]||mate[n]==m||routes[m].order.size()>4)ok=false;
 if(block.size()==2&&mate[block[0]]==block[1])ok=false;
 if(ok){
 vector<Net> backups;int dv=r.numvia-old.numvia;
 for(int m:block){backups.push_back(routes[m]);paint(m,-1);}
 paint(n,1);hard=true;
 int solved=0;
 for(int i=0;i<block.size();i++){
 int m=block[i];auto&v=routes[m];auto &save=backups[i];
 double best=-1e13;Net b;
 for(int t=0;t<3;t++){
 if(t==1)flip(v);
 usebi=(t==2);budget=125000;weight=t==0?117:t==1?106:139;
 solve(v);
 double gain=benefit(v,save);
 if(gain>best)best=gain,b=v;
 if(gain>=-55&&v.numvia<=save.numvia)break;
 }
 if(best<-1500||best+score<1){ok=false;break;}
 v=move(b);dv+=v.numvia-save.numvia;score+=best;paint(m,1);solved++;
 }
 paint(n,-1);
 if(!ok||score<150||dv>0){
 for(int i=0;i<solved;i++)paint(block[i],-1);
 for(int i=0;i<block.size();i++){routes[block[i]]=move(backups[i]);paint(block[i],1);}
 }else{accept=true;moves++;}
 }
 }
 }
 if(accept)old=r,changed=true;
 else r=old;
 }
 paint(n,1);
 if(changed){good++;cerr<<n<<" "<<names[n]<<" ->"<<r.tlen/100.<<" via"<<r.numvia<<endl;}
 return changed;
}
int main(int argc,char**argv){
 init();string file=argv[1];restore(argv[2]);info();
 for(int k=0;k<N;k++)grid[k].hist=0;
 for(int n:ids){fix[n]=routes[n].plane||n==6||n==15||n==23||n==51;for(auto&p:routes[n].paths)for(int k:p)who[k]=n;}
 vector<int> order=ids;
 for(int pass=0;pass<atoi(argv[3]);pass++){
 shuffle(order.begin(),order.end(),rng);popped=0;tries=0;good=0;moves=0;
 for(int n:order)improve(n,pass);
 cerr<<pass<<" improved "<<good<<" tries "<<tries<<" moves "<<moves<<" ";info();checkpoint(file+to_string(pass));
 }
 checkpoint(file);output(file);
 return 0;
}
