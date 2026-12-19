
#include "score.h"
#undef main
int stamp[4*L],sid=0;
struct Change{int i;Path before;};
vector<Change> history;
void note(const Path&p){
 sid++;
 for(int k:p)if(cell[k].cnt){
 if(k>=V){
 for(int d:st10)stamp[k+d]=sid;
 for(int z=0;z<layers;z++)for(int d:st7)stamp[k-V+z*L+d]=sid;
 }else{
 for(int d:st4)stamp[k+d]=sid;
 for(int d:st7)stamp[k%L+V+d]=sid;
 }}
}
void take(int i,bool on){
 auto &v=same[edges[i].net()];
 for(int j:v){
 occupy(edges[j].path,on?-1:1);if(j!=i)self(edges[j].path,on?1:-1);
 }
}
int nv,vl,be,integral;
int trials,soft,attempts,done;
bool improve(int i,int l,int r,int depth){
 Edge &e=edges[i];
 auto &old=e.path;
 int m=old.size();
 while(l>0&&(l<28||old[l]>=V||old[l-1]>=V))l--;
 while(r<m-1&&(m-r<28||old[r]>=V||old[r+1]>=V))r++;
 if(r-l<4)return false;
 Path left(old.begin(),old.begin()+l),right(old.begin()+r+1,old.end());
 take(i,true);self(left,1);self(right,1);
 int h=r-l>520?11:10;
 bool hard=depth>=1;
 Path p=solve(e,depth?44000:78000,rng()%2,h,hard,l?old[l]:-1,r<m-1?old[r]:-1);
 self(left,-1);self(right,-1);
 if(p.empty()){take(i,false);return false;}
 left.insert(left.end(),p.begin(),p.end());left.insert(left.end(),right.begin(),right.end());
 Path tmp=clean(left);Score a=score(old),b=score(tmp);
 int value=(b.len-a.len)+32*(b.bend-a.bend)+24*(b.inner-a.inner)-6*(b.shared-a.shared);
 integral+=value;nv+=b.via-a.via;vl+=b.len-a.len;be+=b.bend-a.bend;
 if(nv>0||(nv==0&&integral>-100)||vl>100-nv*440||integral+nv*790>=0||b.inner>a.inner+18||(depth==0&&tmp==old)){
 take(i,false);return false;}
 if(!depth)soft++;
 int conflicts=0;
 for(int k:tmp)if(cell[k].cnt)conflicts+=k>=V?10:1;
 if(conflicts>13||!depth&&nv>=0){take(i,false);return false;}
 if(conflicts)note(tmp);
 history.push_back({i,move(old)});
 old=move(tmp);
 take(i,false);
 if(!conflicts||!depth)return true;
 vector<pair<int,pair<int,int>>> targets;
 for(int j=0;j<edges.size();j++)if(edges[j].net()!=e.net()){
 auto &o=edges[j];int start=-1,end=-1;
 for(int u=0;u<o.path.size();u++)if(stamp[o.path[u]]==sid){
 if(start==-1)start=u;end=u;
 }
 if(start>=0){
 if(trunk(j)||o.j<0||end-start>490)return false;
 targets.push_back({j,{start,end}});
 if(targets.size()>4)return false;
 }
 }
 if(targets.empty())return false;
 for(auto t:targets){
 int j=t.first;
 int d=35+rng()%96;
 attempts++;
 if(!improve(j,max(0,t.second.first-d),min(int(edges[j].path.size())-1,t.second.second+d),depth+1))return false;
 }
 return true;
}
bool trial(int i,int l,int r){
 history.clear();nv=vl=integral=be=0;
 trials++;
 if(improve(i,l,r,0)){
 done++;return true;
 }
 for(auto &t:history){
 Edge &e=edges[t.i];occupy(e.path,-1);e.path=move(t.before);occupy(e.path,1);
 }
 return false;
}
int main(int argc,char**argv){
 layers=3;setup();load(argv[1]);pci_setup();dirCost=0;innerCost=36;
 rng.seed(argc>4?atoi(argv[4]):45);int times=atoi(argv[3]);
 vector<int> order;
 for(int i=0;i<edges.size();i++)if(edges[i].j>=0&&!trunk(i))order.push_back(i);
 for(iter=0;iter<times;iter++){
 shuffle(order.begin(),order.end(),rng);improves=0;
 pen=argc>5?atoi(argv[5]):90;
 viaCost=1450;turnCost=iter%2?27:38;
 for(int i:order){
 auto &e=edges[i];Score a=score(e.path);
 if(!a.via)continue;
 int m=e.path.size();
 if(m<350||iter%4==1){
 if(trial(i,0,m-1))continue;
 if(m<260)continue;
 }
 vector<int> vias;
 for(int k=0;k<m;k++)if(e.path[k]>=V)vias.push_back(k);
 if(!vias.size())continue;
 for(int j=0;j<vias.size();j++){
 int ext=45+rng()%105,lo=max(0,vias[j]-ext),hi=min(m-1,vias[min(j+1,int(vias.size())-1)]+ext);
 if(hi-lo>800)hi=min(m-1,vias[j]+250);
 if(trial(i,lo,hi))break;
 }
 }
 printf("trials %d soft %d attempts %d done %d ",trials,soft,attempts,done);measure(4);
 save(argv[2],true);pci_output(argv[2]);
 }

 for(iter=0;iter<240;iter++){
 pen=130+iter%63*6;viaCost=max(610,1380-iter*8);innerCost=36;turnCost=29;dirCost=1;
 if(iter%63==0&&iter){for(int i=0;i<4*L;i++)cell[i].hist/=3;}
 if(iter%12==0)cleanup();
 if(iter%16==15)repair(.25,true);
 int cnt=measure(5);
 if(!cnt){
 cleanup();if(!repair(.2,false)){save(argv[2],true);pci_output(argv[2]);return 0;}repair(.25,true);measure(5);
 }
 for(int i:same[203])if(iter==0)order.push_back(i);
 for(int i:same[119])if(iter==0)order.push_back(i);
 shuffle(order.begin(),order.end(),rng);
 for(int i:order){
 auto &e=edges[i];if(!e.bad||trunk(i))continue;
 partial(i,false,40+rng()%120,240000,11+rng()%3);
 }
 if(iter%20==0){save(argv[2],true);pci_output(argv[2]);}
 }
 save(argv[2],true);pci_output(argv[2]);return 0;
}

