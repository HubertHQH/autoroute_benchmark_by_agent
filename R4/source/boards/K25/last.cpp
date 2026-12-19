#define BRIDGE
#include "bridge.cpp"
void anchor(const Route &r,vector<int>&g){
 for(int p:r.line)g.push_back(p);
 for(int p:r.holes)for(int k=0;k<5;k++)g.push_back(p+k*S);
}
void undo(Route&r,Route old){
 paint(r,-1);r=old;paint(r,1);
}
bool hookup(int i,vector<int>src,vector<int>dst){
 auto &r=R[i];clearPath(r);
 vector<vector<int>> groups{src,dst};
 Route z(i,r.n,0,0,0);
 if(!bridge(r.n,groups,z))return false;
 r.line=z.line;r.holes=z.holes;paint(r,1);return true;
}
int main(){
 start();restore("t1");hscale=0;penalty=500000;layerCount=5;
 auto org=R;
 for(int trial=0;trial<150;trial++){
 vector<int> cut={1703,1774,1593,1916,1860};
 if(trial%3==1)cut.push_back(1919);
 if(trial%3==2)cut.push_back(1293);
 if(trial%4==2)cut.push_back(1652);
 for(int i:cut)clearPath(R[i]);
 vector<int> order={1593,1916,1860};
 for(int i:cut)if(i==1919||i==1293||i==1652)order.push_back(i);
 if(trial>2)shuffle(order.begin(),order.end(),rng);
 bool all=true;
 weight=115+rng()%60;
 cerr<<trial;
 for(int i:order){
 auto&r=R[i];
 bool rev=rng()%2;
 if(search(r,100000,rev)||search(r,150000,!rev)){
 cerr<<" "<<i;paint(r,1);
 }else{cerr<<" f"<<i;all=false;break;}
 }
 cerr<<endl;
 if(all){
 vector<int> dst,src;for(int i:{1652,1767})anchor(R[i],dst);
 for(int i:{1716,1279})anchor(R[i],src);
 if(hookup(1703,src,dst)){
 anchor(R[1703],dst);src.clear();
 for(int i:{1761,1785})anchor(R[i],src);
 if(hookup(1774,src,dst)){
 cerr<<"solved"<<endl;writefile("full1");return 0;
 }}}
 for(int i:cut)undo(R[i],org[i]);
 }
}
